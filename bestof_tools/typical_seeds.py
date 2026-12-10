"""Typical-code seeds: start each problem from a median-count accepted human program, not the fastest one.

The fastest-human seeds leave little headroom (only 53 of 97 validation problems have any cheaper correct
program). A median human is the everyday starting point a code assistant would see, so it measures whether
assembly-aware training helps on ordinary code. Results are reported beside the fastest-seed setting.

Phases
  pack      Mac. Samples up to --per-problem accepted C++ submissions per training and validation problem
            (never evaluation) from accepted_manifest.jsonl, deterministically, and zips their sources.
  build     NYU host CPU, array. Compiles every packed submission with the audited GCC, runs the original
            examples, scores the weighted count (endl normalized as for the fastest seeds), and writes
            checks/<pid>.json with the lower-median passing program as the seed.
  finalize  NYU host CPU. Writes <out>/<split>/manifest.json plus <pid>.seed.cpp in the layout bestof.py
            prepare reads (BESTOF_SEEDS=<out>).
"""

import argparse
import hashlib
import json
import random
import sys
import tempfile
import zipfile
from collections import Counter
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import bestof  # noqa: E402

ARCHIVE_ROOT = "typical_humans"


def median_choice(passing):
    """passing: {sid: count}. Lower median by (count, sid), so the choice is deterministic."""
    ranked = sorted(passing.items(), key=lambda item: (item[1], item[0]))
    return ranked[(len(ranked) - 1) // 2] if ranked else None


# ---------------------------------------------------------------------------
# pack (Mac)


def pack(args):
    splits = bestof.load(args.split_manifest)
    split_of = {pid: name for name in ("training", "validation") for pid in splits[name]["problems"]}
    reserved = set(splits["evaluation"]["problems"])
    if reserved & split_of.keys():
        raise ValueError("Evaluation problems overlap the training or validation lists")
    pools = {}
    with open(args.accepted) as handle:
        for line in handle:
            row = json.loads(line)
            if row["problem_id"] in split_of:
                pools.setdefault(row["problem_id"], []).append(row["submission_id"])
    output = Path(args.output)
    if output.exists():
        raise SystemExit(f"Refusing to overwrite {output}")
    manifest = {"source": "accepted_manifest.jsonl", "per_problem": args.per_problem, "sample_seed": 42,
                "evaluation_split_excluded": True, "problems": {}}
    with zipfile.ZipFile(output, "w", zipfile.ZIP_DEFLATED) as archive:
        for pid in sorted(pools):
            ids = sorted(set(pools[pid]))
            random.Random(f"typical-{pid}").shuffle(ids)
            picked, texts = {}, set()
            for sid in ids:
                if len(picked) == args.per_problem:
                    break
                path = Path(args.codenet_root) / f"Project_CodeNet/data/{pid}/C++/{sid}.cpp"
                if not path.is_file():
                    continue
                data = path.read_bytes()
                if data in texts:
                    continue
                texts.add(data)
                archive.writestr(f"{ARCHIVE_ROOT}/Project_CodeNet/data/{pid}/C++/{sid}.cpp", data)
                picked[sid] = hashlib.sha256(data).hexdigest()
            manifest["problems"][pid] = {"split": split_of[pid], "submissions": picked}
        archive.writestr(f"{ARCHIVE_ROOT}/manifest.json", json.dumps(manifest, indent=2, sort_keys=True) + "\n")
    sizes = Counter(len(r["submissions"]) for r in manifest["problems"].values())
    print(f"Packed {sum(k * v for k, v in sizes.items())} programs for "
          f"{len(manifest['problems'])} problems "
          f"{dict(Counter(r['split'] for r in manifest['problems'].values()))}; per-problem sizes {dict(sizes)}")
    print(f"SHA-256 {bestof.sha(output)}")


# ---------------------------------------------------------------------------
# build (NYU CPU)


def split_ids(suite):
    from original_example_suite import training_selection
    return {"training": training_selection(suite, 0, 42),
            "validation": sorted(pid for pid, row in suite["problems"].items()
                                 if row["split"] == "validation" and row["status"] == "ready")}


def build(args):
    import os
    from ablate_sampled_endl import replace_endl
    from optimize_human_solutions import tested_build
    from original_example_suite import verified_cases

    index, suite, metadata, _, _ = bestof.host_inputs(args)
    weights = metadata["assembly"]["weights"]
    humans = bestof.load(args.humans / "manifest.json")
    ids = split_ids(suite)
    todo = sorted(pid for split in ids.values() for pid in split if pid in humans["problems"])
    out = args.out / "checks"
    out.mkdir(parents=True, exist_ok=True)
    os.sched_setaffinity(0, {min(os.sched_getaffinity(0))})
    suite_root = args.example_suite.parent
    mine = todo[args.shard::args.shards]
    for number, pid in enumerate(mine, 1):
        target = out / f"{pid}.json"
        if target.exists():
            continue
        cases = verified_cases(suite_root, suite["problems"][pid])
        record = {"problem_id": pid, "split": next(s for s, members in ids.items() if pid in members),
                  "programs": {}}
        texts = {}
        with tempfile.TemporaryDirectory(prefix="typical-seed-") as tmp:
            work = Path(tmp)
            for sid, digest in sorted(humans["problems"][pid]["submissions"].items()):
                path = args.humans / f"Project_CodeNet/data/{pid}/C++/{sid}.cpp"
                if bestof.sha(path) != digest:
                    raise ValueError(f"Packed source changed: {path}")
                try:
                    binary, raw = tested_build(path, work, sid, cases, suite_root, index[pid], weights)
                except RuntimeError as exc:  # compile timeout
                    record["programs"][sid] = {"status": "compile_timeout", "error": str(exc)[:200]}
                    continue
                text = path.read_text(errors="replace")
                row = {"status": raw["status"]}
                if binary is not None:
                    normalized, edits = replace_endl(text)
                    if edits:
                        cleaned = work / f"{sid}-normalized.cpp"
                        cleaned.write_text(normalized)
                        edited_binary, edited = tested_build(cleaned, work, sid + "-normalized", cases,
                                                             suite_root, index[pid], weights)
                        if edited_binary is not None:
                            raw, text = edited, normalized
                            row["endl_normalized"] = True
                    row["weighted_count"] = raw["weighted_instruction_count"]
                    texts[sid] = text
                record["programs"][sid] = row
        passing = {sid: r["weighted_count"] for sid, r in record["programs"].items() if "weighted_count" in r}
        choice = median_choice(passing)
        if choice:
            sid, count = choice
            seed_path = out / f"{pid}.seed.cpp"
            seed_path.write_text(texts[sid])
            record.update(seed_submission_id=sid, seed_count=count, seed_sha256=bestof.sha(seed_path),
                          passing=len(passing), lowest_passing_count=min(passing.values()))
        bestof.save(target, record)
        print(f"[{number}/{len(mine)}] {pid}: {len(passing)}/{len(record['programs'])} pass; "
              f"seed {choice}", flush=True)


def finalize(args):
    _, suite, _, _, _ = bestof.host_inputs(args)
    ids = split_ids(suite)
    checks = args.out / "checks"
    suite_sha = bestof.sha(args.example_suite)
    report = {}
    for split, members in ids.items():
        folder = args.out / split
        folder.mkdir(parents=True, exist_ok=False)
        problems, missing = {}, []
        for pid in members:
            path = checks / f"{pid}.json"
            if not path.exists():
                missing.append(pid)
                continue
            record = bestof.load(path)
            if "seed_count" not in record:
                continue
            source = checks / f"{pid}.seed.cpp"
            if bestof.sha(source) != record["seed_sha256"]:
                raise ValueError(f"Seed changed after build: {pid}")
            (folder / f"{pid}.seed.cpp").write_bytes(source.read_bytes())
            problems[pid] = {"submission_id": record["seed_submission_id"], "seed_count": record["seed_count"],
                             "seed_sha256": record["seed_sha256"], "selection": "lower_median_weighted_count",
                             "passing_humans": record["passing"],
                             "lowest_passing_count": record["lowest_passing_count"]}
        if missing:
            raise ValueError(f"{len(missing)} {split} problems were not built, e.g. {missing[:5]}")
        bestof.save(folder / "manifest.json", {"split": split, "suite_sha256": suite_sha,
                                               "selection": "lower_median_weighted_count",
                                               "humans_manifest_sha256": bestof.sha(args.humans / "manifest.json"),
                                               "problems": problems})
        headroom = sorted(100 * (1 - r["lowest_passing_count"] / r["seed_count"])
                          for r in problems.values() if r["seed_count"] > 0)
        report[split] = {"problems": len(members), "seeded": len(problems),
                         "with_cheaper_sampled_human": sum(h > 0 for h in headroom),
                         "median_headroom_to_lowest_sampled_percent": headroom[len(headroom) // 2] if headroom else None}
    bestof.save(args.out / "report.json", report)
    print(json.dumps(report, indent=1), flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = parser.add_subparsers(dest="phase", required=True)
    p = sub.add_parser("pack")
    p.add_argument("--split-manifest", required=True, help="dataset_audit_nyu/split_manifest.json")
    p.add_argument("--accepted", required=True, help="data/accepted_manifest.jsonl")
    p.add_argument("--codenet-root", required=True, help="Folder holding Project_CodeNet/")
    p.add_argument("--per-problem", type=int, default=16)
    p.add_argument("--output", required=True)
    for phase in ("build", "finalize"):
        p = sub.add_parser(phase)
        for name in ("dataset-root", "example-suite", "humans", "out"):
            p.add_argument("--" + name, type=Path, required=True)
        p.add_argument("--shard", type=int, default=0)
        p.add_argument("--shards", type=int, default=1)
    args = parser.parse_args()
    {"pack": pack, "build": build, "finalize": finalize}[args.phase](args)


if __name__ == "__main__":
    main()
