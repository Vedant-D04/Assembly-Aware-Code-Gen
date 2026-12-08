#!/usr/bin/env python3
"""Freeze the nine verified higher-count rewrite runs for SFT."""

import argparse
import json
import math
import tempfile
from collections import Counter
from pathlib import Path

from groq_patch_generation import MODEL
from groq_rewrite_batch import choose_batch
from grpo_reference_preflight import inputs, load, save, sha
from original_example_suite import load_suite, training_selection, verified_cases


# Batch, backend, recorded attempts, final verified wins.
BATCHES = (
    (1, "groq", 50, 22), (2, "groq", 50, 25), (3, "groq", 50, 17),
    (4, "nyu_vllm", 50, 25), (5, "groq", 50, 20), (6, "nyu_vllm", 50, 19),
    (7, "groq", 50, 25), (8, "nyu_vllm", 46, 21),
)


def audit_pair(pid, pair, result, seed, before, run):
    if (pair["problem_id"] != pid
            or any(pair.get(key) != value for key, value in result.items())
            or pair["submission_id"] != seed["submission_id"]
            or pair["before_sha256"] != seed["seed_sha256"]):
        raise ValueError(f"Pair provenance mismatch: {pid}")
    low, high = pair["paired_interval_95"]
    cost = pair["weighted_count"]
    if (pair["status"] != "verified_improvement"
            or pair["passes_original_examples"] is not True
            or pair["seed_count"] != seed["seed_count"]
            or pair["runtime_gate"] != "clears"
            or not 0 < cost < seed["seed_count"]
            or not math.isfinite(low) or not 0 < low <= high <= 1.025):
        raise ValueError(f"Pair fails the acceptance criteria: {pid}")
    after = run / "verified" / f"{pid}.cpp"
    if sha(before) != seed["seed_sha256"] or sha(after) != pair["after_sha256"]:
        raise ValueError(f"Before/after source hash mismatch: {pid}")
    messages = [
        {"role": "user", "content": seed["prompt"]},
        {"role": "assistant", "content": after.read_text()},
    ]
    if pair["messages"] != messages or not seed["prompt"].endswith("Human C++ seed:\n" + before.read_text()):
        raise ValueError(f"Training messages differ from verified source or prompt: {pid}")
    return {"problem_id": pid, "messages": messages}


def audit_run(run, ids, expected_wins, seeds, before, suite_path, suite):
    pair_path = run / "verified_pairs.json"
    summary_path = run / "rewrite_summary.json"
    records = load(pair_path)
    summary = load(summary_path)
    pairs, results = records["pairs"], summary["per_problem"]
    wins = {pid for pid, row in results.items() if row["status"] == "verified_improvement"}
    if (records["split"] != "training" or records["arm"] != "higher-count"
            or records["model"] != MODEL or set(results) != set(ids)
            or summary["attempts"] != len(ids) or set(pairs) != wins
            or summary["verified_wins"] != expected_wins or len(wins) != expected_wins):
        raise ValueError(f"Incomplete or different final verification report: {run}")
    rows = []
    for pid in sorted(wins):
        verified_cases(suite_path.parent, suite["problems"][pid])
        row = audit_pair(pid, pairs[pid], results[pid], seeds[pid], before / f"{pid}.cpp", run)
        rows.append(row)
    return rows, {"verified_pairs_sha256": sha(pair_path), "rewrite_summary_sha256": sha(summary_path)}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ("dataset-root", "example-suite", "work", "output"):
        parser.add_argument("--" + name, type=Path, required=True)
    args = parser.parse_args()
    _, _, _, _, audit = inputs(args.dataset_root.resolve(), 1, 42)
    suite_path = args.example_suite.resolve()
    suite = load_suite(suite_path, audit)
    eligible = training_selection(suite, 0, 42)
    parent = args.work / "grpo/human-optimization-training"
    screen = parent / "higher-count-screen-57462"
    pilot = parent / "groq-rewrites-higher-count-57382"
    screen_file = screen / "rewrite_manifest.json"
    pilot_file = pilot / "rewrite_manifest.json"
    screened = load(screen_file)
    pilot_manifest = load(pilot_file)
    pilot_summary = load(pilot / "rewrite_summary.json")
    pilot_meta = load(pilot / "completions/run_meta.json")
    screen_ids = set(screened["problems"])
    remaining = sorted(set(eligible) - screen_ids)
    if (screened["split"] != "training" or screened["arm"] != "higher-count"
            or screened["suite_sha256"] != sha(suite_path)
            or screened["selected_ids"] != eligible or len(eligible) != 538
            or len(screen_ids) != 411 or set(remaining) != screened["skipped"].keys()
            or pilot_meta["revision_contexts_sha256"] != sha(pilot_file)):
        raise ValueError("Unexpected training screen, pilot, or example suite")

    cohort = []
    attempted = set()
    training = []
    provenance = {}
    for number, backend, expected_attempts, expected_wins in BATCHES:
        ids, reused, total = choose_batch(screened, pilot_manifest, pilot_summary, pilot_meta, number)
        if total != len(BATCHES) or len(reused) != 15 or len(ids) != expected_attempts:
            raise ValueError(f"Unexpected coverage of Batch {number}")
        if number == 1:
            cohort.append(("pilot-57382", "groq", pilot, reused, 8, pilot_manifest["problems"], pilot / "before"))
        batch = f"batch-{number}"
        run = screen / batch if backend == "groq" else args.work / "gptoss120b/screen-57462" / batch
        plan = load(run / ("batch_manifest.json" if backend == "groq" else "pilot_manifest.json"))
        if (plan["batch"] != number or plan["selected_ids"] != ids
                or plan["screen_sha256"] != sha(screen_file)):
            raise ValueError(f"Batch plan mismatch: {run}")
        cohort.append((batch, backend, run, ids, expected_wins, screened["problems"], screen / "before"))

    for label, backend, run, ids, expected_wins, seeds, before in cohort:
        if attempted.intersection(ids) or not set(ids) <= screen_ids:
            raise ValueError(f"Duplicate or unexpected attempted problem in {label}")
        attempted.update(ids)
        rows, hashes = audit_run(run, ids, expected_wins, seeds, before, suite_path, suite)
        for row in rows:
            provenance[row["problem_id"]] = {"run": label, "backend": backend}
        training.extend(rows)
        print(f"{label}: {len(rows)} verified pairs across {len(ids)} recorded attempts", flush=True)
        hashes.update(run=str(run), attempts=len(ids), verified_pairs=len(rows), backend=backend)
        provenance[label] = hashes
    if attempted != screen_ids or len(training) != 182:
        raise ValueError("Final coverage does not match the 411-program screen and 182 verified pairs")

    output = args.output.resolve()
    output.parent.mkdir(parents=True, exist_ok=True)
    if output.exists():
        raise FileExistsError(output)
    with tempfile.TemporaryDirectory(prefix=".sft-audit-", dir=output.parent) as tmp:
        staging = Path(tmp)
        dataset = staging / "training.jsonl"
        with dataset.open("w") as stream:
            for row in sorted(training, key=lambda row: row["problem_id"]):
                stream.write(json.dumps(row, ensure_ascii=False) + "\n")
        (staging / "remaining_127_ids.txt").write_text("\n".join(remaining) + "\n")
        save(staging / "audit_summary.json", {
            "training_pairs": len(training), "attempted_problems": len(attempted),
            "remaining_fastest_seed_problems": len(remaining), "held_out_overlap": 0,
            "pairs_by_backend": dict(Counter(provenance[row["problem_id"]]["backend"] for row in training)),
            "training_sha256": sha(dataset), "screen_sha256": sha(screen_file),
            "example_suite_sha256": sha(suite_path),
            "split_manifest_sha256": sha(audit / "split_manifest.json"), "provenance": provenance,
        })
        staging.rename(output)
    print(f"Audit passed. Saved {len(training)} training pairs to {output}", flush=True)


if __name__ == "__main__":
    main()
