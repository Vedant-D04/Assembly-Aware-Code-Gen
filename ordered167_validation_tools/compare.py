"""Compare the two ordered SFT adapters on identical audited validation prompts."""

import argparse
import gc
from pathlib import Path
from types import SimpleNamespace

from grpo_reference_preflight import inputs, load, save, sha
from map_assembly import compile_candidates
from original_example_suite import load_suite
from pilot import CAP, MODEL, REVISION, check_compiler, evaluate, generate, prepare, validated_manifest

ARMS = {"lr_2e-5": 2e-5, "lr_1e-4": 1e-4}


def adapters_for(runs, validation_ids):
    adapters, hashes = {}, {}
    snapshots, orders = set(), set()
    for (arm, lr), run in zip(ARMS.items(), runs):
        training = run / "training"
        status = load(training / "sft_metadata.json")
        snapshot = run / "snapshot.json"
        snapshot_hash = sha(snapshot)
        ids = status["provenance"]["selected_training_ids"]
        coverage = status["coverage"]
        if (status["status"] != "completed" or not status["adapter_parameters_changed"]
                or not status["ordered_first_epoch"] or not coverage["complete"]
                or coverage["unique_problems"] != 167 or coverage["examples_collated"] != 501
                or status["epoch"] != 3.0 or status["config"]["learning_rate"] != lr
                or (status["model"], status["revision"]) != (MODEL, REVISION)
                or status["provenance"]["snapshot_sha256"] != snapshot_hash
                or set(ids).intersection(validation_ids)):
            raise ValueError(f"Expected the completed matched {arm} training run: {run}")
        snapshots.add(snapshot_hash)
        orders.add(sha(training / "training_order.json"))
        adapters[arm] = training / "adapter"
        hashes[arm] = sha(adapters[arm] / "adapter_model.safetensors")
    if len(snapshots) != 1 or len(orders) != 1:
        raise ValueError("The training snapshots and actual example orders must match")
    return adapters, hashes


def generate_pair(args, rows, digest, index, audit, adapters):
    import torch
    from transformers import AutoConfig, AutoTokenizer

    tokenizer = AutoTokenizer.from_pretrained(MODEL, revision=REVISION, use_fast=True, local_files_only=True)
    context = AutoConfig.from_pretrained(MODEL, revision=REVISION, local_files_only=True).max_position_embeddings
    lengths = {}
    for pid, row in rows.items():
        prompt = row["prompts"]["with_assembly"]
        chat = tokenizer.apply_chat_template([{"role": "user", "content": prompt}],
                                             tokenize=False, add_generation_prompt=True)
        lengths[pid] = len(tokenizer(chat)["input_ids"])
        if lengths[pid] + CAP > context:
            raise ValueError(f"{pid} cannot fit the prompt and a {CAP}-token answer")
    save(args.run / "input_lengths.json", lengths)
    contexts = {pid: {"retry_prompt": row["prompts"]["with_assembly"], "first_generated_tokens": 0}
                for pid, row in rows.items()}
    for arm, adapter in adapters.items():
        config = SimpleNamespace(method=arm, adapter=adapter, model=MODEL, revision=REVISION,
                                 max_new_tokens=CAP, compiler_feedback=False,
                                 revision_contexts_sha256=digest, revision_variant="ordered167_lr_comparison",
                                 revision_contexts=contexts)
        generate(config, index, list(rows), audit, args.run)
        gc.collect()
        torch.cuda.empty_cache()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("phase", choices=("prepare", "generate", "evaluate"))
    for name in ("work", "project", "run", "low-run", "high-run"):
        parser.add_argument("--" + name, required=True, type=Path)
    args = parser.parse_args()
    args.prepared = args.work / "sft/runs/human-rewrite-sft182-59249/prepared.json"
    args.suite = args.work / "grpo/original-examples-v2/manifest.json"
    args.seeds = args.work / "grpo/human-optimization-training/seeds-56067/validation"
    args.excerpt_mode = True
    index, _, _, metadata, audit = inputs(args.project / "grpo_inputs", 1, 42)
    suite = load_suite(args.suite, audit)
    prepared = load(args.prepared)
    selected = dict(sorted(prepared["validation"].items()))
    if (len(selected) != 20 or any(suite["problems"][pid]["split"] != "validation" for pid in selected)
            or prepared["example_suite_sha256"] != sha(args.suite)
            or prepared["split_manifest_sha256"] != sha(audit / "split_manifest.json")):
        raise ValueError("Expected the same audited 20-problem validation cohort")
    if args.phase != "generate":
        check_compiler(metadata)
    if args.phase == "prepare":
        prepare(args, selected, index, excerpt_builder=compile_candidates)
        return
    rows, digest = validated_manifest(args, selected)
    adapters, hashes = adapters_for((args.low_run, args.high_run), set(rows))
    if args.phase == "generate":
        generate_pair(args, rows, digest, index, audit, adapters)
        return
    for row in rows.values():
        shared = row["prompts"]["with_assembly"]
        row["prompts"] = dict.fromkeys(ARMS, shared)
    evaluate(args, rows, digest, index, suite, adapter_hashes=hashes)


if __name__ == "__main__":
    main()
