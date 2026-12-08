#!/usr/bin/env python3
"""Evaluate completed rewrite responses in a separate report directory."""

import argparse
import os
import subprocess
from pathlib import Path
from types import SimpleNamespace

from groq_patch_generation import MODEL, REVISION
from groq_rewrite_pilot import evaluate
from grpo_reference_preflight import SCORER_SHA, inputs, load, save, sha
from original_example_suite import load_suite, training_selection


def saved_ids(directory, problems):
    return sorted(pid for pid in problems if (directory / pid / "generation.json").is_file())


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ("dataset-root", "example-suite", "run", "output"):
        parser.add_argument("--" + name, type=Path, required=True)
    args = parser.parse_args()
    source_run = args.run.resolve()
    index, _, _, metadata, audit = inputs(args.dataset_root.resolve(), 1, 42)
    suite_path = args.example_suite.resolve()
    suite = load_suite(suite_path, audit)
    manifest = source_run / "rewrite_manifest.json"
    data = load(manifest)
    generation_dir = source_run / "completions"
    generation = load(generation_dir / "run_meta.json")
    problems = data["problems"]
    eligible = set(training_selection(suite, 0, 42))
    if (data["split"] != "training" or data["suite_sha256"] != sha(suite_path)
            or set(problems) != set(data["selected_ids"]) - data["skipped"].keys()
            or not set(data["selected_ids"]) <= eligible
            or (generation["model"], generation["revision"]) != (MODEL, REVISION)
            or generation["revision_contexts_sha256"] != sha(manifest)
            or generation["validation_ids"] != sorted(problems)):
        raise ValueError("Saved generations do not match the audited training inputs")
    completed = saved_ids(generation_dir, problems)
    if not completed:
        raise ValueError("No saved Groq responses were found")
    compiler = subprocess.check_output(["g++", "--version"], text=True).splitlines()[0]
    target = subprocess.check_output(["g++", "-dumpmachine"], text=True).strip()
    if ((compiler, target) != (metadata["compiler"]["version"], metadata["compiler"]["target"])
            or sha(Path(__file__).with_name("step1c_weighted_asm.py")) != SCORER_SHA):
        raise ValueError("Use the audited NYU host compiler and assembly scorer")
    os.sched_setaffinity(0, {min(os.sched_getaffinity(0))})
    args.output.mkdir(parents=True, exist_ok=False)
    for folder in ("before", "completions"):
        (args.output / folder).symlink_to(source_run / folder, target_is_directory=True)
    pending = sorted(set(problems) - set(completed))
    save(args.output / "coverage.json", {"source_run": str(source_run), "manifest_sha256": sha(manifest),
                                        "saved_ids": completed, "pending_ids": pending})
    print(f"Verifying {len(completed)}/{len(problems)} saved responses, {len(pending)} pending", flush=True)
    partial = {**data, "problems": {pid: problems[pid] for pid in completed}}
    evaluate(SimpleNamespace(run=args.output), partial, index, suite, suite_path, metadata["assembly"]["weights"])
    for pid, result in load(args.output / "rewrite_summary.json")["per_problem"].items():
        print(f"{pid}: {result['status']}  reduction={result.get('count_reduction_percent', 'n/a')}")

if __name__ == "__main__":
    main()
