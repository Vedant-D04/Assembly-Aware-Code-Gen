#!/usr/bin/env python3
"""Mine verified seed-to-full-program rewrites on the audited training split."""

import argparse
import difflib
import os
import re
import subprocess
import tempfile
from collections import Counter
from pathlib import Path
from statistics import median

from ablate_sampled_endl import replace_endl
from groq_patch_generation import MODEL, SETTINGS, generate_patches
from grpo_reference_preflight import SCORER_SHA, inputs, load, safe_path, save, sha
from mine_local_optimization_patches import check_patch
from optimize_human_solutions import tested_build
from original_example_suite import load_suite, training_selection, verified_cases
from step1c_weighted_asm import score_assembly
from step2_qwen14b_baseline import extract_code


def build_seed(source, work, label, cases, suite_root, problem, weights):
    text = source.read_text()
    binary, score = tested_build(source, work, label, cases, suite_root, problem, weights)
    if binary is None:
        return None
    cleaned, edits = replace_endl(text)
    if edits:
        path = work / f"{label}-clean.cpp"
        path.write_text(cleaned)
        edited, edited_score = tested_build(path, work, f"{label}-clean", cases, suite_root, problem, weights)
        if edited is not None:
            return cleaned, edited_score["weighted_instruction_count"]
    return text, score["weighted_instruction_count"]


def rank_alternates(pid, human, shortlist, shortlist_root, ranked, work, cases, suite_root, problem, weights):
    options = dict(shortlist[pid])
    options.setdefault(human["submission_id"], human["source_hash"])
    alternates = []
    for sid, checksum in sorted(options.items()):
        if not re.fullmatch(r"s\d+", sid):
            raise ValueError(f"Invalid submission ID for {pid}")
        if sid == ranked["submission_id"]:
            continue
        if sid in shortlist[pid]:
            path = safe_path(shortlist_root, f"{pid}/{sid}.cpp")
        else:
            path = human["path"]
        if sha(path) != checksum:
            raise ValueError(f"Shortlisted human code changed: {pid}/{sid}")
        built = build_seed(path, work, sid, cases, suite_root, problem, weights)
        if built is None:
            continue
        text, count = built
        if count > ranked["seed_count"]:
            alternates.append((sid, text, count))
    return sorted(alternates, key=lambda alt: (-alt[2], alt[0]))


def verify_screen_seed(source, alternatives, fastest_count, work, cases, suite_root, problem, weights):
    checks = []
    for sid, text, preliminary_count in alternatives:
        source.write_text(text)
        binary, score = tested_build(source, work, "seed", cases, suite_root, problem, weights)
        count = score.get("weighted_instruction_count")
        if binary is not None and count > fastest_count:
            if count != preliminary_count:
                checks.append({"submission_id": sid, "status": "count_changed_on_rebuild",
                               "preliminary_count": preliminary_count, "saved_source_count": count})
            return (sid, text, count), checks
        failed_examples = [{"number": row["number"], "status": row["status"]}
                           for row in score.get("examples", []) if row["status"] != "sample_pass"]
        checks.append({"submission_id": sid, "status": score["status"] if binary is None else "count_no_longer_higher",
                       "preliminary_count": preliminary_count, "saved_source_count": count,
                       "failed_examples": failed_examples})
    source.unlink(missing_ok=True)
    return None, checks


def rewrite_prompt(statement, source, count, mnemonics):
    return (
        "Optimize this accepted C++17 program. Preserve its behavior on all valid inputs and keep its "
        "underlying algorithm. You may rewrite any part of the program, including coordinated changes "
        "across functions. Reduce weighted static assembly count under the same GCC -O3 settings. "
        "The evaluator weights multiplication by 3 and division by 10, and checks that runtime stays "
        "within 2.5% of the supplied program. Return only the complete runnable C++17 program.\n\n"
        f"Problem statement:\n{statement}\n\nStarting weighted assembly count: {count:g}\n"
        f"Most common assembly instructions (static): {mnemonics}\n\nHuman C++ seed:\n{source}"
    )


def prepare(args, selected, index, humans, suite, suite_path, manifest, weights):
    shortlist = load(args.shortlist / "manifest.json") if args.arm == "higher-count" else {}
    rows, skipped, rebuild_checks = {}, {}, {}
    before = args.run / "before"
    before.mkdir(parents=True, exist_ok=True)
    for number, pid in enumerate(selected, 1):
        if args.phase == "screen" and number % 25 == 1 and number > 1:
            print(f"Screened {number - 1}/{len(selected)} seeds; eligible: {len(rows)}", flush=True)
        ranked = manifest["problems"][pid]
        fast = safe_path(args.seed_manifest.parent, f"{pid}.seed.cpp")
        if sha(fast) != ranked["seed_sha256"]:
            raise ValueError(f"Ranked human seed changed: {pid}")
        cases = verified_cases(suite_path.parent, suite["problems"][pid])
        with tempfile.TemporaryDirectory(prefix="groq-rewrite-seed-") as tmp:
            work = Path(tmp)
            source = before / f"{pid}.cpp"
            sid, text, count = ranked["submission_id"], fast.read_text(), ranked["seed_count"]
            if args.arm == "higher-count":
                human = dict(humans[pid])
                human["path"] = safe_path(args.dataset_root,
                                          f"Project_CodeNet/data/{pid}/C++/{human['submission_id']}.cpp")
                alternatives = rank_alternates(pid, human, shortlist, args.shortlist, ranked, work, cases,
                                              suite_path.parent, index[pid], weights)
                if not alternatives:
                    skipped[pid] = "no_passing_higher_count_seed_in_shortlist"
                    continue
                sid, text, count = alternatives[0]
            if args.phase == "screen":
                seed, checks = verify_screen_seed(source, alternatives, ranked["seed_count"], work, cases,
                                                  suite_path.parent, index[pid], weights)
                if checks:
                    rebuild_checks[pid] = checks
                    print(f"{pid} saved-source checks: {checks}", flush=True)
                if seed is None:
                    skipped[pid] = "no_higher_count_seed_passed_saved_source_check"
                    continue
                sid, text, count = seed
            else:
                source.write_text(text)
                binary, score = tested_build(source, work, "seed", cases, suite_path.parent, index[pid], weights)
                if binary is None or score["weighted_instruction_count"] != count:
                    raise ValueError(f"Selected seed did not reproduce: {pid}")
            _, _, counts = score_assembly((work / "seed.s").read_text(), weights)
        mnemonics = ", ".join(f"{op}={n}" for op, n in Counter(counts).most_common(12))
        rows[pid] = {"submission_id": sid, "seed_sha256": sha(source), "seed_count": count,
                     "fastest_seed_count": ranked["seed_count"],
                     "prompt": rewrite_prompt(index[pid]["problem_statement"], text, count, mnemonics)}
    return {"split": "training", "arm": args.arm, "selected_ids": selected, "skipped": skipped,
            "ranked_manifest_sha256": sha(args.seed_manifest), "suite_sha256": sha(suite_path), "problems": rows,
            "saved_source_rebuild_checks": rebuild_checks}


def evaluate(args, data, index, suite, suite_path, weights, before_root=None):
    output = args.run / "verified"
    output.mkdir(exist_ok=True)
    if before_root is None:
        before_root = args.run / "before"
    results, positives = {}, {}
    for pid, row in data["problems"].items():
        source = before_root / f"{pid}.cpp"
        if sha(source) != row["seed_sha256"]:
            raise ValueError(f"Saved input changed: {pid}")
        text = source.read_text()
        cases = verified_cases(suite_path.parent, suite["problems"][pid])
        with tempfile.TemporaryDirectory(prefix="groq-rewrite-eval-") as tmp:
            work = Path(tmp)
            seed, score = tested_build(source, work, "seed", cases, suite_path.parent, index[pid], weights)
            if seed is None or score["weighted_instruction_count"] != row["seed_count"]:
                raise ValueError(f"Saved input no longer reproduces: {pid}")
            result, after = check_patch(args.run / "completions" / pid, text, seed, row["seed_count"],
                                        cases, suite_path.parent, work, index[pid], weights)
        results[pid] = {**result, "submission_id": row["submission_id"], "seed_count": row["seed_count"],
                        "fastest_seed_count": row["fastest_seed_count"]}
        if after is None:
            continue
        destination = output / f"{pid}.cpp"
        destination.write_text(after)
        diff_path = output / f"{pid}.diff"
        diff_path.write_text("".join(difflib.unified_diff(text.splitlines(keepends=True),
                                                        after.splitlines(keepends=True),
                                                        fromfile="human", tofile="teacher")))
        positives[pid] = {"problem_id": pid, "messages": [{"role": "user", "content": row["prompt"]},
                                                          {"role": "assistant", "content": after}],
                          "before_sha256": row["seed_sha256"], "after_sha256": sha(destination),
                          "diff_path": f"verified/{pid}.diff", **results[pid]}
    wins = [row["count_reduction_percent"] for row in positives.values()]
    report = {"arm": data["arm"], "selected": len(data["selected_ids"]), "attempts": len(results),
              "skipped": data["skipped"], "verified_wins": len(positives),
              "outcomes": dict(Counter(row["status"] for row in results.values())),
              "median_reduction_on_wins_percent": median(wins) if wins else None,
              "wins_at_or_below_fastest_seed_count": sum(row["weighted_count"] <= row["fastest_seed_count"]
                                                       for row in positives.values()),
              "input_tokens": sum(row["input_tokens"] for row in results.values()),
              "generated_tokens": sum(row["generated_tokens"] for row in results.values())}
    save(args.run / "verified_pairs.json", {"split": "training", "arm": data["arm"], "model": MODEL, "pairs": positives})
    save(args.run / "rewrite_summary.json", {**report, "per_problem": results})
    print(report, flush=True)


def matched_ids(directory, selected, seed_hash, suite_hash, settings):
    reference = load(directory / "rewrite_manifest.json")
    summary = load(directory / "rewrite_summary.json")
    metadata = load(directory / "completions" / "run_meta.json")
    ids = sorted(reference["problems"])
    if (reference["arm"] != "higher-count" or reference["split"] != "training"
            or reference["selected_ids"] != selected or reference["ranked_manifest_sha256"] != seed_hash
            or reference["suite_sha256"] != suite_hash or not ids
            or not set(ids) <= set(selected) or set(summary["per_problem"]) != set(ids)
            or metadata["validation_ids"] != ids or metadata["provider_settings"] != settings):
        raise ValueError("Expected the completed higher-count arm with the same seeds and Groq settings")
    return ids


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("phase", choices=("screen", "generate", "evaluate"))
    for name in ("dataset-root", "example-suite", "seed-manifest", "shortlist", "run"):
        parser.add_argument("--" + name, type=Path, required=True)
    parser.add_argument("--arm", choices=("fastest", "higher-count"), required=True)
    parser.add_argument("--completion-cap", type=int, default=6144, choices=(4096, 5120, 6144))
    parser.add_argument("--reasoning-effort", choices=("low", "medium", "high"), default="high")
    parser.add_argument("--match-higher-count-run", type=Path)
    args = parser.parse_args()
    if args.phase == "screen" and args.arm != "higher-count":
        parser.error("screen requires the higher-count arm")
    if args.match_higher_count_run and args.arm != "fastest":
        parser.error("--match-higher-count-run requires the fastest arm")
    index, humans, _, metadata, audit = inputs(args.dataset_root.resolve(), 1, 42)
    suite_path = args.example_suite.resolve()
    suite = load_suite(suite_path, audit)
    manifest = load(args.seed_manifest)
    if (manifest["split"] != "training" or manifest["suite_sha256"] != sha(suite_path)
            or set(manifest["problems"]) != set(training_selection(suite, 0, 42))):
        raise ValueError("Use the ranked 538-problem training manifest")
    if args.arm == "higher-count" and sha(args.shortlist / "manifest.json") != manifest["shortlist_sha256"]:
        raise ValueError("Use the same shortlist that was used to rank the human seeds")
    compiler = subprocess.check_output(["g++", "--version"], text=True).splitlines()[0]
    target = subprocess.check_output(["g++", "-dumpmachine"], text=True).strip()
    if ((compiler, target) != (metadata["compiler"]["version"], metadata["compiler"]["target"])
            or sha(Path(__file__).with_name("step1c_weighted_asm.py")) != SCORER_SHA):
        raise ValueError("Use the audited NYU host compiler and assembly scorer")
    os.sched_setaffinity(0, {min(os.sched_getaffinity(0))})
    selected = training_selection(suite, 0 if args.phase == "screen" else 20, 42)
    weights = metadata["assembly"]["weights"]
    prepared = args.run / "rewrite_manifest.json"
    if args.phase == "screen":
        args.run.mkdir(parents=True, exist_ok=False)
        data = prepare(args, selected, index, humans, suite, suite_path, manifest, weights)
        save(prepared, data)
        gaps = [100 * (row["seed_count"] / row["fastest_seed_count"] - 1) for row in data["problems"].values()]
        report = {"screened": len(selected), "eligible_higher_count_seeds": len(data["problems"]),
                  "no_passing_higher_count_seed": len(data["skipped"]),
                  "skip_reasons": dict(Counter(data["skipped"].values())),
                  "seeds_with_rebuild_diagnostics": len(data["saved_source_rebuild_checks"]),
                  "median_starting_count_increase_percent": median(gaps) if gaps else None,
                  "manifest": str(prepared)}
        save(args.run / "screen_summary.json", report)
        print(f"Screened {len(selected)}/{len(selected)} seeds", flush=True)
        print(report, flush=True)
        return
    settings = {**SETTINGS, "max_completion_tokens": args.completion_cap,
                "reasoning_effort": args.reasoning_effort}
    reference_hash = None
    if args.match_higher_count_run:
        directory = args.match_higher_count_run
        selected = matched_ids(directory, selected, sha(args.seed_manifest), sha(suite_path), settings)
        reference_hash = sha(directory / "rewrite_manifest.json")
    if args.phase == "generate" and not prepared.exists():
        data = prepare(args, selected, index, humans, suite, suite_path, manifest, weights)
        data["higher_count_manifest_sha256"] = reference_hash
        save(prepared, data)
    data = load(prepared)
    if (data["arm"] != args.arm or data["selected_ids"] != selected
            or data["suite_sha256"] != sha(suite_path)
            or data["ranked_manifest_sha256"] != sha(args.seed_manifest)
            or data.get("higher_count_manifest_sha256") != reference_hash):
        raise ValueError("Saved rewrite manifest does not match the requested run")
    directory = args.run / "completions"
    variant = f"rewrite-{args.arm}:{sha(Path(__file__))}"
    if args.phase == "generate":
        prompts = {pid: row["prompt"] for pid, row in data["problems"].items()}
        generate_patches(prompts, lambda _, response: extract_code(response), directory, sha(prepared), variant, settings)
    else:
        generation = load(directory / "run_meta.json")
        if (generation["provider_settings"] != settings or generation["validation_ids"] != sorted(data["problems"])
                or generation["revision_variant"] != variant or generation["revision_contexts_sha256"] != sha(prepared)):
            raise ValueError("Generation metadata does not match the saved rewrite inputs")
        evaluate(args, data, index, suite, suite_path, weights)


if __name__ == "__main__":
    main()
