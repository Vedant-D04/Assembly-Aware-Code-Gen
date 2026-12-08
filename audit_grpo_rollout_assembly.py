#!/usr/bin/env python3
"""Measure assembly-count differences in saved GRPO rollouts after endl cleanup."""

import argparse
import statistics
import subprocess
import tempfile
from collections import Counter
from pathlib import Path

import step1c_weighted_asm
from grpo_reference_preflight import SCORER_SHA, inputs, load, save, sha
from original_example_suite import load_suite, verified_cases
from recheck_original_examples import check_endl_cleanup
from step2_qwen14b_baseline import extract_code


def audit_arm(ipc, suite_path, suite, index, weights, work):
    ready = load(ipc / "ready.json")
    if ready["example_suite_sha256"] != sha(suite_path) or ready["scorer_sha256"] != SCORER_SHA:
        raise ValueError(f"Audit provenance differs from the recorded worker: {ipc}")
    if ready["weights"] != weights:
        raise ValueError(f"Assembly weights differ from the recorded worker: {ipc}")

    groups = []
    replies = sorted(ipc.glob("*.reply.json"))
    if len(replies) != len(ready["selected_training_ids"]):
        raise ValueError(f"Expected a completed one-epoch arm: {ipc}")
    for path in replies:
        reply = load(path)
        request = load(path.with_name(path.name.replace(".reply.json", ".request.json")))
        results, candidates = reply["results"], request["candidates"]
        pid = candidates[0]["problem_id"]
        if (reply["status"] != "ok" or reply["id"] != request["id"]
                or len(results) != 4 or len(candidates) != 4
                or any(row["problem_id"] != pid for row in results + candidates)):
            raise ValueError(f"Rollout request and reply differ: {path}")
        cases = verified_cases(suite_path.parent, suite["problems"][pid])
        passing = []
        for number, (result, candidate) in enumerate(zip(results, candidates)):
            if result["status"] != "sample_pass":
                continue
            source = work / "original.cpp"
            source.write_text(extract_code(candidate["text"]))
            if sha(source) != result["source_sha256"]:
                raise ValueError(f"Source hash mismatch for {pid}, rollout {number}")
            cleanup = check_endl_cleanup(source, result, cases, suite_path.parent,
                                         work, index[pid], weights)
            passing.append({"rollout": number, "raw_count": result["weighted_instruction_count"],
                            "cleaned_count": (cleanup["weighted_instruction_count"]
                                              if cleanup["status"] == "sample_pass" else None),
                            "cleanup_status": cleanup["status"], "edits": cleanup["edits"]})

        raw = sorted({row["raw_count"] for row in passing})
        cleaned = sorted({row["cleaned_count"] for row in passing if row["cleaned_count"] is not None})
        complete = all(row["cleaned_count"] is not None for row in passing)
        if not complete:
            outcome = "cleanup_failed"
        elif len(raw) > 1:
            outcome = "gap_survives" if len(cleaned) > 1 else "gap_disappears"
        else:
            outcome = "gap_appears" if len(cleaned) > 1 else "no_gap"
        groups.append({"problem_id": pid, "optimizer_step": request["optimizer_step"],
                       "raw_counts": raw, "cleaned_counts": cleaned, "outcome": outcome,
                       "cleaned_spread_percent": 100 * (cleaned[-1] - cleaned[0]) / cleaned[-1]
                       if complete and len(cleaned) > 1 else None, "passing_rollouts": passing})

    if sorted(row["problem_id"] for row in groups) != sorted(ready["selected_training_ids"]):
        raise ValueError(f"Recorded jobs differ from the expected training cohort: {ipc}")
    spreads = [g["cleaned_spread_percent"] for g in groups if g["cleaned_spread_percent"] is not None]
    return {"groups": len(groups), "raw_varied_groups": sum(len(g["raw_counts"]) > 1 for g in groups),
            "cleaned_varied_groups": len(spreads),
            "outcomes": dict(Counter(g["outcome"] for g in groups)),
            "median_cleaned_spread_percent": statistics.median(spreads) if spreads else None,
            "per_problem": sorted(groups, key=lambda g: g["optimizer_step"])}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ("run", "dataset-root", "example-suite", "output"):
        parser.add_argument("--" + name, type=Path, required=True)
    args = parser.parse_args()
    if args.output.exists():
        parser.error("--output already exists")
    index, _, _, metadata, audit = inputs(args.dataset_root.resolve(), 1, 42)
    suite_path = args.example_suite.resolve()
    suite = load_suite(suite_path, audit)
    compiler = subprocess.check_output(["g++", "--version"], text=True).splitlines()[0]
    target = subprocess.check_output(["g++", "-dumpmachine"], text=True).strip()
    if (compiler, target) != (metadata["compiler"]["version"], metadata["compiler"]["target"]):
        raise ValueError("Run on the NYU host with the audited compiler")
    if sha(Path(step1c_weighted_asm.__file__)) != SCORER_SHA:
        raise ValueError("Assembly scorer checksum mismatch")
    summary = {"run": str(args.run.resolve()), "example_suite_sha256": sha(suite_path),
               "compiler": compiler, "arms": {}}
    with tempfile.TemporaryDirectory(prefix="grpo-rollout-audit-") as scratch:
        for arm in ("correctness", "full_reward"):
            result = audit_arm(args.run / arm / "ipc", suite_path, suite, index,
                               metadata["assembly"]["weights"], Path(scratch))
            summary["arms"][arm] = result
            print(f"{arm}: {result['raw_varied_groups']}/{result['groups']} groups varied before cleanup; "
                  f"{result['cleaned_varied_groups']}/{result['groups']} after cleanup", flush=True)
            print(f"  Outcomes: {result['outcomes']}", flush=True)
            print(f"  Median spread among varied cleaned groups: {result['median_cleaned_spread_percent']}%", flush=True)
    args.output.parent.mkdir(parents=True, exist_ok=True)
    save(args.output, summary)
    print(f"Saved {args.output}")


if __name__ == "__main__":
    main()
