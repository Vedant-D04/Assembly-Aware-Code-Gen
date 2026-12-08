#!/usr/bin/env python3
"""Run the matched all-182 SFT arm and generate its validation candidates."""

import argparse
import gc
from pathlib import Path
from types import SimpleNamespace

from best_of_four_human_rewrite import DRAWS, validate_generation
from grpo_pilot_validation import generate
from grpo_reference_preflight import inputs, load, save, sha
from original_example_suite import load_suite
from sampled_rewrite_generation import generate_samples
from sft_human_rewrites_pilot import GEN_TOKENS, MODEL, REVISION, VALIDATION_PROBLEMS
from sft_warmup import train


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("phase", choices=("train", "generate"))
    for name in ("dataset-root", "example-suite", "dataset", "pilot", "best4", "run"):
        parser.add_argument("--" + name, type=Path, required=True)
    args = parser.parse_args()
    index, _, _, _, audit = inputs(args.dataset_root, 1, 42)
    suite = load_suite(args.example_suite, audit)
    pilot_prepared = args.pilot / "prepared.json"
    prepared = load(pilot_prepared)
    dataset = args.dataset / "training.jsonl"
    dataset_audit = load(args.dataset / "audit_summary.json")
    ids = sorted(prepared["validation"])
    train_ids = [row["problem_id"] for row in prepared["records"]]
    if (prepared["training_sha256"] != sha(dataset)
            or prepared["training_sha256"] != dataset_audit["training_sha256"]
            or prepared["example_suite_sha256"] != sha(args.example_suite)
            or prepared["split_manifest_sha256"] != sha(audit / "split_manifest.json")
            or len(set(train_ids)) != len(train_ids) or len(train_ids) != 182
            or len(ids) != VALIDATION_PROBLEMS or set(ids).intersection(train_ids)
            or any(suite["problems"][pid]["split"] != "validation" for pid in ids)
            or any(suite["problems"][pid]["split"] != "training" for pid in train_ids)):
        raise ValueError("Expected all 182 audited pairs and the original disjoint 20 validation problems")
    prepared_sha = sha(pilot_prepared)
    validate_generation(args.pilot / "base", "base", None, prepared_sha, ids, False)
    validate_generation(args.best4 / "base", "base", None, prepared_sha, ids, True)

    if args.phase == "train":
        args.run.mkdir(parents=True, exist_ok=False)
        (args.run / "prepared.json").symlink_to(pilot_prepared.resolve())
        (args.run / "base").symlink_to((args.pilot / "base").resolve(), target_is_directory=True)
        sampled = args.run / "sampled"
        sampled.mkdir()
        (sampled / "base").symlink_to((args.best4 / "base").resolve(), target_is_directory=True)
        provenance = {"selected_training_ids": train_ids, "excluded_over_budget": {}, "truncation": False,
                      "dataset_sha256": sha(dataset), "prepared_sha256": prepared_sha}
        save(args.run / "training_selection.json", provenance)
        print(f"Training on all {len(train_ids)} pairs for one epoch, with no truncation", flush=True)
        train(SimpleNamespace(output=args.run / "training", model=MODEL, revision=REVISION, epochs=1, sharded=True),
              prepared["records"], provenance)
        return

    status = load(args.run / "training/sft_metadata.json")
    if (status["status"] != "completed" or not status["coverage"]["complete"]
            or status["coverage"]["unique_problems"] != 182
            or status["provenance"]["prepared_sha256"] != prepared_sha
            or not status["adapter_parameters_changed"]):
        raise ValueError("The all-182 adapter did not complete the coverage checks")
    import torch

    cfg = SimpleNamespace(method="trained", adapter=args.run / "training/adapter", model=MODEL,
                          revision=REVISION, max_new_tokens=GEN_TOKENS, draws=DRAWS, compiler_feedback=False,
                          revision_contexts=prepared["validation"], revision_contexts_sha256=prepared_sha)
    generate(cfg, index, ids, audit, args.run)
    gc.collect()
    torch.cuda.empty_cache()
    generate_samples(cfg, ids, audit, args.run / "sampled")


if __name__ == "__main__":
    main()
