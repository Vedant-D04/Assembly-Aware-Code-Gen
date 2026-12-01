#!/usr/bin/env python3
"""Compare 14B generations with the saved base 1.5B sampling pilot."""
import argparse
from pathlib import Path

from grpo_diagnostic import config_for, generate
from grpo_reference_preflight import inputs, load, save, sha
from original_example_suite import load_suite, verified_cases
from sft_sampling_pilot import evaluate

MODEL = "Qwen/Qwen2.5-Coder-14B-Instruct"
REVISION = "aedcc2d42b622764e023cf882b6652e646b95671"


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("phase", choices=["generate", "evaluate"])
    for name in ("dataset-root", "example-suite", "baseline", "output"):
        parser.add_argument("--" + name, required=True, type=Path)
    args = parser.parse_args()
    previous = load(args.baseline)
    baseline = previous["configuration"]
    selected = baseline["validation_ids"]
    args.seed = baseline["seed"]
    args.candidates = baseline["candidates_per_problem"]
    args.max_new_tokens = baseline["max_new_tokens"]
    if len(set(selected)) != 20 or len(selected) != 20 or args.candidates != 4:
        raise ValueError("Expected the existing 20-problem, four-attempt pilot")
    index, _, _, meta, audit = inputs(args.dataset_root, 1, args.seed)
    config = config_for(args, selected, audit)
    del config["selected_training_ids"]
    config.update(validation_ids=selected, example_suite_sha256=sha(args.example_suite))
    for field in ("model", "revision", "precision", "seed", "temperature", "top_p", "top_k",
                  "do_sample", "max_new_tokens", "prompt", "audit_hashes", "example_suite_sha256"):
        if config[field] != baseline[field]:
            raise ValueError(f"Baseline differs on {field}")
    suite = load_suite(args.example_suite, audit)
    base = previous["results"]["base"]
    if set(base["problems"]) != set(selected) or any(len(rows) != 4 for rows in base["problems"].values()):
        raise ValueError("Incomplete baseline coverage")
    for pid in selected:
        entry = suite["problems"][pid]
        if entry["split"] != "validation":
            raise ValueError(f"Non-validation problem: {pid}")
        verified_cases(args.example_suite.parent, entry)
    config.update(model=MODEL, revision=REVISION, baseline_summary_sha256=sha(args.baseline))
    if args.phase == "evaluate":
        evaluate(args, index, selected, meta, suite, config, ("base", "qwen14b"), saved_base=base)
        return
    folder = args.output / "qwen14b"
    folder.mkdir(parents=True, exist_ok=True)
    record = folder / "pilot_config.json"
    method_config = {**config, "method": "qwen14b"}
    if record.exists() and load(record) != method_config:
        raise ValueError("Generation settings changed. Use a fresh output folder.")
    save(record, method_config)
    generate(args, args.dataset_root, folder, index, selected, config)


if __name__ == "__main__":
    main()
