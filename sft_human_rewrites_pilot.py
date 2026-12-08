#!/usr/bin/env python3
"""Train a Qwen 14B LoRA on audited rewrites and verify paired validation outputs."""

import argparse
import gc
import hashlib
import json
import os
import random
import subprocess
import tempfile
from collections import Counter
from pathlib import Path
from statistics import median
from types import SimpleNamespace

from grpo_compiler_feedback import MODEL, REVISION
from grpo_pilot_validation import generate
from grpo_reference_preflight import SCORER_SHA, inputs, load, save, sha
from groq_rewrite_pilot import rewrite_prompt
from mine_local_optimization_patches import check_patch
from optimize_human_solutions import tested_build
from original_example_suite import load_suite, verified_cases
from sft_data import encode_reference
from sft_warmup import train
from step1c_weighted_asm import score_assembly


TRAIN_TOKENS = 3072
GEN_TOKENS = 4096
VALIDATION_PROBLEMS = 20


def prepare(args, index, metadata, audit, suite):
    dataset = args.dataset / "training.jsonl"
    record = load(args.dataset / "audit_summary.json")
    provenance = {
        "training_sha256": sha(dataset), "example_suite_sha256": sha(args.example_suite),
        "split_manifest_sha256": sha(audit / "split_manifest.json"),
    }
    if (any(record[key] != value for key, value in provenance.items())
            or record["training_pairs"] != 182 or record["held_out_overlap"] != 0):
        raise ValueError("Expected the unchanged audit export with 182 training pairs")
    rows = [json.loads(line) for line in dataset.read_text().splitlines()]
    ids = {row["problem_id"] for row in rows}
    if (len(ids) != len(rows) or len(rows) != 182
            or any(suite["problems"][pid]["split"] != "training" for pid in ids)):
        raise ValueError("Duplicate or non-training problem in the audit export")
    records = []
    for row in rows:
        pid = row["problem_id"]
        user, assistant = row["messages"]
        if (user["role"], assistant["role"]) != ("user", "assistant"):
            raise ValueError(f"Invalid chat target: {pid}")
        source = assistant["content"]
        cases = verified_cases(args.example_suite.parent, suite["problems"][pid])
        records.append({
            "problem_id": pid, "prompt": user["content"], "solution": source,
            "human_submission_id": None, "source_sha256": hashlib.sha256(source.encode()).hexdigest(),
            "statement_sha256": hashlib.sha256(index[pid]["problem_statement"].encode()).hexdigest(),
            "original_examples": len(cases),
        })
    rank_file = args.seeds / "manifest.json"
    ranked = load(rank_file)
    if ranked["split"] != "validation" or ranked["suite_sha256"] != provenance["example_suite_sha256"]:
        raise ValueError("Expected ranked validation seeds for the audited example suite")
    candidates = sorted(ranked["problems"])
    if any(suite["problems"][pid]["split"] != "validation" for pid in candidates):
        raise ValueError("Ranked validation seeds overlap another split")
    selected = sorted(random.Random(42).sample(candidates, VALIDATION_PROBLEMS))
    validation = {}
    for pid in selected:
        archived = ranked["problems"][pid]
        stem = args.seeds / f"{pid}.seed.cpp"
        if sha(stem) != archived["seed_sha256"]:
            raise ValueError(f"Validation seed changed: {pid}")
        cases = verified_cases(args.example_suite.parent, suite["problems"][pid])
        weights = metadata["assembly"]["weights"]
        with tempfile.TemporaryDirectory(prefix="rewrite-sft-prepare-") as tmp:
            work = Path(tmp)
            binary, score = tested_build(stem, work, "seed", cases, args.example_suite.parent, index[pid], weights)
            if binary is None:
                raise ValueError(f"Validation seed failed to reproduce: {pid}")
            _, _, counts = score_assembly((work / "seed.s").read_text(), weights)
        mnemonics = ", ".join(f"{op}={n}" for op, n in Counter(counts).most_common(12))
        count = score["weighted_instruction_count"]
        validation[pid] = {
            "retry_prompt": rewrite_prompt(index[pid]["problem_statement"], stem.read_text(), count, mnemonics),
            "first_generated_tokens": 0, "seed_count": count, "seed_sha256": archived["seed_sha256"],
            "submission_id": archived["submission_id"],
        }
    args.run.mkdir(parents=True, exist_ok=False)
    save(args.run / "prepared.json", {**provenance, "records": records, "validation": validation})
    print(f"Prepared {len(records)} audited targets and {len(validation)} verified validation seeds", flush=True)


def train_adapter(args, prepared):
    from transformers import AutoConfig, AutoTokenizer

    tokenizer = AutoTokenizer.from_pretrained(MODEL, revision=REVISION, use_fast=True)
    context = AutoConfig.from_pretrained(MODEL, revision=REVISION).max_position_embeddings
    kept, excluded = [], {}
    for row in prepared["records"]:
        length = len(encode_reference(tokenizer, row, context)["input_ids"])
        if length > TRAIN_TOKENS:
            excluded[row["problem_id"]] = length
        else:
            kept.append(row)
    if not kept:
        raise ValueError("No examples fit the pilot token budget")
    budget = {"max_sequence_tokens": TRAIN_TOKENS, "selected_training_ids": [row["problem_id"] for row in kept],
              "excluded_over_budget": excluded, "truncation": False, "dataset_sha256": prepared["training_sha256"]}
    save(args.run / "training_selection.json", budget)
    print(f"One-epoch LoRA pilot: {len(kept)}/182 examples fit; {len(excluded)} exceed {TRAIN_TOKENS} tokens",
          flush=True)
    del tokenizer
    training = args.run / "training"
    train(SimpleNamespace(output=training, model=MODEL, revision=REVISION, epochs=1), kept, budget)


def generate_comparison(args, prepared, index, audit):
    import torch

    contexts = prepared["validation"]
    for method, adapter in (("base", None), ("trained", args.run / "training" / "adapter")):
        config = SimpleNamespace(method=method, adapter=adapter, model=MODEL, revision=REVISION,
                                 max_new_tokens=GEN_TOKENS, revision_contexts=contexts, compiler_feedback=False,
                                 revision_contexts_sha256=sha(args.run / "prepared.json"))
        generate(config, index, sorted(contexts), audit, args.run)
        gc.collect()
        torch.cuda.empty_cache()


def check_results(args, prepared, index, meta, suite):
    selection = load(args.run / "training_selection.json")
    trained = load(args.run / "training/sft_metadata.json")
    if (trained["status"] != "completed" or not trained["adapter_parameters_changed"]
            or not trained["coverage"]["complete"] or trained["provenance"] != selection):
        raise ValueError("The adapter did not complete its audited training run")
    contexts = prepared["validation"]
    arms = ("base", "trained")
    gen_metadata = {arm: load(args.run / arm / "run_meta.json") for arm in arms}
    adapter = args.run / "training" / "adapter"
    for arm, provenance in gen_metadata.items():
        weights_sha = sha(adapter / "adapter_model.safetensors") if arm == "trained" else None
        if (provenance["method"] != arm or provenance["validation_ids"] != sorted(contexts)
                or provenance["revision_contexts_sha256"] != sha(args.run / "prepared.json")
                or (provenance["model"], provenance["revision"]) != (MODEL, REVISION)
                or provenance["do_sample"] or provenance["max_new_tokens"] != GEN_TOKENS
                or provenance["adapter_weights_sha256"] != weights_sha):
            raise ValueError(f"Unexpected validation generation provenance: {arm}")
    rows = {}
    for pid, seed in contexts.items():
        source = args.seeds / f"{pid}.seed.cpp"
        if sha(source) != seed["seed_sha256"]:
            raise ValueError(f"Validation seed changed: {pid}")
        cases = verified_cases(args.example_suite.parent, suite["problems"][pid])
        rows[pid] = {}
        for arm in arms:
            folder = args.run / arm / pid
            generation = load(folder / "generation.json")
            if generation.get("hit_token_limit"):
                rows[pid][arm] = {**generation, "status": "response_truncated"}
                continue
            with tempfile.TemporaryDirectory(prefix="rewrite-sft-eval-") as tmp:
                work = Path(tmp)
                weights = meta["assembly"]["weights"]
                binary, score = tested_build(source, work, "seed", cases, args.example_suite.parent, index[pid], weights)
                if binary is None or score["weighted_instruction_count"] != seed["seed_count"]:
                    raise ValueError(f"Validation seed changed on rebuild: {pid}")
                result, _ = check_patch(folder, source.read_text(), binary, seed["seed_count"], cases,
                                        args.example_suite.parent, work, index[pid], weights)
                if generation["status"] == "generated" and result["status"] in ("no_patch", "cleanup_failed"):
                    result["passes_original_examples"] = True
                rows[pid][arm] = result
    summaries = {}
    for arm in arms:
        outcomes = [row[arm] for row in rows.values()]
        wins = [row["count_reduction_percent"] for row in outcomes if row["status"] == "verified_improvement"]
        summaries[arm] = {
            "attempts": len(outcomes), "all_original_examples_pass": sum(row.get("passes_original_examples", False) for row in outcomes),
            "verified_improvements": len(wins), "median_reduction_on_wins_percent": median(wins) if wins else None,
            "statuses": dict(Counter(row["status"] for row in outcomes)),
        }
    save(args.run / "validation_summary.json", {"training_selection": selection, "models": summaries, "problems": rows})
    print(json.dumps(summaries, indent=2), flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("phase", choices=("prepare", "train", "generate", "evaluate"))
    for name in ("dataset-root", "example-suite", "dataset", "run", "seeds"):
        parser.add_argument("--" + name, type=Path, required=True)
    args = parser.parse_args()
    index, _, _, meta, audit = inputs(args.dataset_root, 1, 42)
    suite = load_suite(args.example_suite, audit)
    if args.phase in ("prepare", "evaluate"):
        compiler = subprocess.check_output(["g++", "--version"], text=True).splitlines()[0]
        target = subprocess.check_output(["g++", "-dumpmachine"], text=True).strip()
        if ((compiler, target) != (meta["compiler"]["version"], meta["compiler"]["target"])
                or sha(Path(__file__).with_name("step1c_weighted_asm.py")) != SCORER_SHA):
            raise ValueError("Use the audited NYU host compiler and assembly scorer")
        os.sched_setaffinity(0, {min(os.sched_getaffinity(0))})
    if args.phase == "prepare":
        prepare(args, index, meta, audit, suite)
    else:
        prepared = load(args.run / "prepared.json")
        if (prepared["training_sha256"] != sha(args.dataset / "training.jsonl")
                or prepared["example_suite_sha256"] != sha(args.example_suite)
                or prepared["split_manifest_sha256"] != sha(audit / "split_manifest.json")
                or len(prepared["validation"]) != VALIDATION_PROBLEMS
                or any(suite["problems"][pid]["split"] != "validation" for pid in prepared["validation"])):
            raise ValueError("Prepared training inputs or validation split changed")
        if args.phase == "train":
            train_adapter(args, prepared)
        elif args.phase == "generate":
            generate_comparison(args, prepared, index, audit)
        else:
            check_results(args, prepared, index, meta, suite)


if __name__ == "__main__":
    main()
