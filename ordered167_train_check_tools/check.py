"""Measure first-attempt original-example passes on a fixed training subset."""

import argparse
import random
import subprocess
from collections import Counter
from pathlib import Path
from types import SimpleNamespace

import step1c_weighted_asm as scorer
from grpo_pilot_validation import generate
from grpo_reference_preflight import SCORER_SHA, inputs, load, save, sha
from original_example_suite import load_suite, verified_cases
from rewrite_assisted_tools.pilot import MODEL, OUTPUT_CAP, REVISION, check_candidate


def select(snapshot):
    full = snapshot["full_assembly_first_epoch_ids"]
    records = {row["problem_id"]: row for row in snapshot["records"]}
    if len(full) != 59 or len(records) != 167 or not set(full) <= records.keys():
        raise ValueError("Expected the ordered 167-pair training snapshot")
    rng = random.Random(42)
    excerpts = sorted(records.keys() - set(full))
    ids = sorted(rng.sample(sorted(full), 7) + rng.sample(excerpts, 13))
    return ids, records, set(full)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("phase", choices=("generate", "evaluate"))
    for name in ("project", "work", "run", "adapter", "output"):
        parser.add_argument("--" + name, type=Path, required=True)
    args = parser.parse_args()
    index, _, _, metadata, audit = inputs(args.project / "grpo_inputs", 1, 42)
    suite_path = args.work / "grpo/original-examples-v2/manifest.json"
    suite = load_suite(suite_path, audit)
    snapshot_path = args.run / "snapshot.json"
    snapshot_hash = sha(snapshot_path)
    snapshot = load(snapshot_path)
    training = load(args.run / "training/sft_metadata.json")
    ids, records, full = select(snapshot)
    checkpoint = load(args.adapter / "trainer_state.json")
    if (training["provenance"]["snapshot_sha256"] != snapshot_hash
            or (training["model"], training["revision"]) != (MODEL, REVISION)
            or snapshot["example_suite_sha256"] != sha(suite_path)
            or args.adapter.parent.resolve() != (args.run / "training").resolve()
            or any(suite["problems"][pid]["split"] != "training" for pid in ids)):
        raise ValueError("Checkpoint and subset must match the audited training run")
    expected = {
        "method": "trained", "model": MODEL, "revision": REVISION, "max_new_tokens": OUTPUT_CAP,
        "validation_ids": ids, "revision_contexts_sha256": snapshot_hash, "do_sample": False,
        "adapter_weights_sha256": sha(args.adapter / "adapter_model.safetensors"),
    }
    if args.phase == "generate":
        cfg = SimpleNamespace(method="trained", model=MODEL, revision=REVISION,
                              adapter=args.adapter, max_new_tokens=OUTPUT_CAP, compiler_feedback=False,
                              revision_contexts_sha256=snapshot_hash, revision_variant="ordered167_training_check",
                              revision_contexts={pid: {"retry_prompt": records[pid]["prompt"],
                                                       "first_generated_tokens": 0} for pid in ids})
        generate(cfg, index, ids, audit, args.output)
        return

    compiler = subprocess.check_output(["g++", "--version"], text=True).splitlines()[0]
    target = subprocess.check_output(["g++", "-dumpmachine"], text=True).strip()
    if ((compiler, target) != (metadata["compiler"]["version"], metadata["compiler"]["target"])
            or sha(Path(scorer.__file__)) != SCORER_SHA):
        raise ValueError("Use the audited NYU host compiler and scorer")
    folder = args.output / "trained"
    run_meta = load(folder / "run_meta.json")
    if any(run_meta.get(key) != value for key, value in expected.items()):
        raise ValueError("Generation metadata does not match the checkpoint check")
    results = {}
    for pid in ids:
        cases = verified_cases(suite_path.parent, suite["problems"][pid])
        results[pid] = check_candidate(folder / pid, pid, "trained", records[pid]["prompt"],
                                       cases, suite_path.parent, index[pid], metadata["assembly"]["weights"])
        group = "full_assembly" if pid in full else "excerpt"
        print(f"{pid}: {results[pid]['status']} ({group})", flush=True)
    counts = Counter(row["status"] for row in results.values())
    report = {"epoch": checkpoint["epoch"], "optimizer_step": checkpoint["global_step"],
              "checkpoint": str(args.adapter), "attempted": len(ids),
              "passed_all_original_examples": counts["sample_pass"], "statuses": dict(counts),
              "snapshot_sha256": snapshot_hash, "results": results}
    save(args.output / "training_check_summary.json", report)
    print(f"Epoch {report['epoch']:.2f}: {counts['sample_pass']}/{len(ids)} first attempts passed "
          "all original examples on the training subset.", flush=True)
    print(f"Saved {args.output / 'training_check_summary.json'}", flush=True)


if __name__ == "__main__":
    main()
