#!/usr/bin/env python3
"""Mine full C++ rewrite pairs in resumable batches from the CPU screen."""

import argparse
import os
import random
import subprocess
from pathlib import Path

from groq_patch_generation import MODEL, REVISION, SETTINGS, generate_patches
from groq_rewrite_pilot import evaluate
from grpo_reference_preflight import SCORER_SHA, inputs, load, save, sha
from original_example_suite import load_suite, training_selection
from step2_qwen14b_baseline import extract_code

BATCH_SIZE = 50
PROVIDER = {**SETTINGS, "max_completion_tokens": 6144, "reasoning_effort": "medium"}


def choose_batch(data, pilot_data, pilot_summary, pilot_metadata, batch):
    problems = data["problems"]
    previous = pilot_data["problems"]
    if (pilot_data["split"] != "training" or pilot_data["arm"] != data["arm"]
            or pilot_data["ranked_manifest_sha256"] != data["ranked_manifest_sha256"]
            or pilot_data["suite_sha256"] != data["suite_sha256"]
            or set(pilot_summary["per_problem"]) != set(previous)
            or pilot_metadata["validation_ids"] != sorted(previous)
            or pilot_metadata["provider_settings"] != PROVIDER):
        raise ValueError("Pilot does not match the screened higher-count arm and Groq settings")
    reused = sorted(
        pid for pid in previous.keys() & problems.keys()
        if all(previous[pid][key] == problems[pid][key]
               for key in ("submission_id", "seed_sha256", "seed_count", "prompt"))
    )
    pending = sorted(problems.keys() - set(reused))
    random.Random(42).shuffle(pending)
    total_batches = (len(pending) + BATCH_SIZE - 1) // BATCH_SIZE
    if not 1 <= batch <= total_batches:
        raise ValueError(f"Batch must be in 1..{total_batches}")
    start = (batch - 1) * BATCH_SIZE
    return sorted(pending[start:start + BATCH_SIZE]), reused, total_batches


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("phase", choices=("generate", "evaluate"))
    for name in ("dataset-root", "example-suite", "screen", "pilot", "run"):
        parser.add_argument("--" + name, type=Path, required=True)
    parser.add_argument("--batch", type=int, required=True)
    args = parser.parse_args()
    index, _, _, metadata, audit = inputs(args.dataset_root.resolve(), 1, 42)
    suite_path = args.example_suite.resolve()
    suite = load_suite(suite_path, audit)
    manifest = args.screen / "rewrite_manifest.json"
    data = load(manifest)
    if (data["split"] != "training" or data["arm"] != "higher-count"
            or data["selected_ids"] != training_selection(suite, 0, 42)
            or data["suite_sha256"] != sha(suite_path)
            or set(data["problems"]) != set(data["selected_ids"]) - data["skipped"].keys()):
        raise ValueError("Use the completed CPU screen of all eligible training problems")
    reference = args.pilot / "rewrite_manifest.json"
    pilot_metadata = load(args.pilot / "completions" / "run_meta.json")
    if ((pilot_metadata["model"], pilot_metadata["revision"]) != (MODEL, REVISION)
            or pilot_metadata["revision_contexts_sha256"] != sha(reference)):
        raise ValueError("Pilot generations do not match the saved manifest")
    ids, reused, total_batches = choose_batch(data, load(reference), load(args.pilot / "rewrite_summary.json"),
                                              pilot_metadata, args.batch)
    before = args.screen / "before"
    problems = {pid: data["problems"][pid] for pid in ids}
    for pid, row in problems.items():
        if sha(before / f"{pid}.cpp") != row["seed_sha256"]:
            raise ValueError(f"Screened source changed: {pid}")
    args.run.mkdir(parents=True, exist_ok=True)
    plan = {"batch": args.batch, "total_batches": total_batches,
            "screen_sha256": sha(manifest), "pilot_sha256": sha(reference),
            "completed_pilot_ids": reused, "selected_ids": ids}
    plan_path = args.run / "batch_manifest.json"
    if plan_path.exists() and load(plan_path) != plan:
        raise ValueError("Batch inputs or ordering changed")
    save(plan_path, plan)
    directory = args.run / "completions"
    variant = f"higher-count-batch:{sha(Path(__file__))}"
    print(f"Batch {args.batch}/{total_batches}: {len(ids)} seeds, {len(reused)} matching pilot attempts excluded", flush=True)
    if args.phase == "generate":
        prompts = {pid: row["prompt"] for pid, row in problems.items()}
        generate_patches(prompts, lambda _, response: extract_code(response), directory, sha(plan_path), variant, PROVIDER)
        return
    completed = [pid for pid in ids if (directory / pid / "generation.json").is_file()]
    pending = sorted(set(ids) - set(completed))
    save(args.run / "coverage.json", {"completed": completed, "pending": pending})
    print(f"Verifying {len(completed)}/{len(ids)} saved responses; pending: {len(pending)}", flush=True)
    if not completed:
        return
    generation = load(directory / "run_meta.json")
    if ((generation["model"], generation["revision"]) != (MODEL, REVISION)
            or generation["provider_settings"] != PROVIDER or generation["validation_ids"] != ids
            or generation["revision_variant"] != variant or generation["revision_contexts_sha256"] != sha(plan_path)):
        raise ValueError("Saved generations do not match this batch")
    compiler = subprocess.check_output(["g++", "--version"], text=True).splitlines()[0]
    target = subprocess.check_output(["g++", "-dumpmachine"], text=True).strip()
    if ((compiler, target) != (metadata["compiler"]["version"], metadata["compiler"]["target"])
            or sha(Path(__file__).with_name("step1c_weighted_asm.py")) != SCORER_SHA):
        raise ValueError("Use the audited NYU host compiler and assembly scorer")
    os.sched_setaffinity(0, {min(os.sched_getaffinity(0))})
    batch_data = {**data, "selected_ids": ids, "skipped": {}, "problems": {pid: problems[pid] for pid in completed}}
    evaluate(args, batch_data, index, suite, suite_path, metadata["assembly"]["weights"], before_root=before)


if __name__ == "__main__":
    main()
