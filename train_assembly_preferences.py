#!/usr/bin/env python3
"""Mine independently rechecked assembly preferences and train a statement-only 14B adapter."""

import argparse
import hashlib
import importlib.metadata
import os
import statistics
import subprocess
import tempfile
from collections import Counter
from pathlib import Path

import step1c_weighted_asm as scorer
from ablate_sampled_endl import replace_endl
from benchmark_grpo_runtime import benchmark_problem, human_runtime_gate, paired_wall_interval
from grpo_compiler_feedback import MODEL, REVISION
from grpo_diagnostic import compile_source
from grpo_reference_preflight import SCORER_SHA, inputs, load, safe_path, save, sha
from original_example_suite import load_suite, training_selection, verified_cases
from step2_qwen14b_baseline import PROMPT, extract_code


def eligible_candidates(request, reply):
    unique = {}
    for candidate, row in zip(request["candidates"], reply["results"]):
        if (row["status"], row.get("runtime_gate"), row.get("assembly_reward_basis")) != (
                "sample_pass", "clears", "cleanup_adjusted"):
            continue
        raw = extract_code(candidate["text"])
        if hashlib.sha256(raw.encode()).hexdigest() != row["source_sha256"]:
            raise ValueError("Saved rollout source hash did not reproduce")
        cleaned, _ = replace_endl(raw)
        count = row["reward_candidate_weighted_count"]
        if cleaned in unique and unique[cleaned] != count:
            raise ValueError("Identical cleaned programs have different saved counts")
        unique[cleaned] = count
    return unique


def shortlist(pid, candidate_counts, problem, human, root, cases, suite_root, weights, seed):
    with tempfile.TemporaryDirectory(prefix="preference-") as temp:
        work = Path(temp)
        reference = safe_path(root, f"Project_CodeNet/data/{pid}/C++/{human['submission_id']}.cpp")
        binary, score = compile_source(reference, work, "human", weights)
        if binary is None or score["weighted_instruction_count"] != float(human["weighted_instruction_count"]):
            raise ValueError(f"Human assembly reference changed: {pid}")
        binaries = {"human": binary}
        codes = {}
        for j, (text, count) in enumerate(candidate_counts.items()):
            label = f"candidate_{j}"
            source = work / f"{label}.cpp"
            source.write_text(text)
            binary, score = compile_source(source, work, label, weights)
            if binary is None or score["weighted_instruction_count"] != count:
                raise ValueError(f"Previously verified cleaned count did not reproduce: {pid}/{label}")
            binaries[label] = binary
            codes[label] = (text, count)
        _, failures, blocks, methods = benchmark_problem(
            binaries, cases, suite_root, work, problem, 3, 25, seed)
        if "human" in failures:
            return None, "human_timing_recheck_failed"
        eligible = {}
        for label, (text, count) in codes.items():
            if label in methods:
                ratio, ci = paired_wall_interval(blocks, "human", label, seed)
                if human_runtime_gate(ci) == "clears":
                    eligible[label] = {"text": text, "count": count, "wall_ratio_vs_human": ratio, "ci": ci}
        ordered = sorted(eligible.values(), key=lambda r: r["count"])
        if len(ordered) < 2 or ordered[0]["count"] == ordered[-1]["count"]:
            return None, "no_distinct_counts_after_recheck"
        return (ordered[0], ordered[-1]), "verified_pair"


def prepare(args, root, suite_path, suite, index, humans, metadata, audit, selected):
    compiler = subprocess.check_output(["g++", "--version"], text=True).splitlines()[0]
    target = subprocess.check_output(["g++", "-dumpmachine"], text=True).strip()
    weights = metadata["assembly"]["weights"]
    ipc = args.source / "ipc"
    worker = load(ipc / "ready.json")
    training = load(args.source / "training/smoke_metadata.json")
    if (training["status"] != "completed" or training["optimizer_steps"] != 538
            or worker["selected_training_ids"] != selected or training["selected_training_ids"] != selected
            or worker["example_suite_sha256"] != sha(suite_path) or worker["weights"] != weights
            or worker["alpha"] != 0.5
            or worker["runtime_constraint"] != "human_1.025_paired_95_with_deadline_fallback"
            or not worker["assembly_cleanup"]
            or (compiler, target) != (worker["compiler"], worker["target"])
            or sha(Path(scorer.__file__)) != SCORER_SHA or worker["scorer_sha256"] != SCORER_SHA):
        raise ValueError("Saved rollouts must be from the completed audited 538-problem assembly run")
    os.sched_setaffinity(0, {min(os.sched_getaffinity(0))})
    args.run.mkdir(parents=True, exist_ok=False)
    pairs, diagnostics, seen = [], {}, set()
    for seed, file in enumerate(sorted(ipc.glob("*.reply.json")), 42):
        reply = load(file)
        request = load(file.with_name(file.name.replace(".reply.json", ".request.json")))
        pid = request["candidates"][0]["problem_id"]
        if (reply["status"] != "ok" or reply["id"] != request["id"] or pid not in selected or pid in seen
                or len(request["candidates"]) != 4 or len(reply["results"]) != 4
                or any(r["problem_id"] != pid for r in request["candidates"] + reply["results"])):
            raise ValueError(f"Unexpected saved group: {file}")
        seen.add(pid)
        if len(seen) % 20 == 0:
            print(f"Screened {len(seen)}/538 groups; verified pairs {len(pairs)}", flush=True)
        candidates = eligible_candidates(request, reply)
        if len(set(candidates.values())) < 2:
            diagnostics[pid] = "no_distinct_eligible_counts_in_saved_group"
            continue
        cases = verified_cases(suite_path.parent, suite["problems"][pid])
        pair, diagnostics[pid] = shortlist(pid, candidates, index[pid], humans[pid], root,
                                            cases, suite_path.parent, weights, seed)
        if pair:
            chosen, rejected = pair
            pairs.append({"problem_id": pid, "prompt": PROMPT.format(statement=index[pid]["problem_statement"]),
                          "chosen": chosen["text"], "rejected": rejected["text"],
                          "chosen_count": chosen["count"], "rejected_count": rejected["count"],
                          "chosen_runtime_interval": chosen["ci"], "rejected_runtime_interval": rejected["ci"]})
    if seen != set(selected):
        raise ValueError("Saved rollout coverage differs from the complete training cohort")
    data = args.run / "pairs.json"
    save(data, pairs)
    reductions = [100 * (1 - r["chosen_count"] / r["rejected_count"]) for r in pairs]
    save(args.run / "mining_summary.json", {"screened": len(seen), "pair_count": len(pairs),
         "median_pair_reduction_percent": statistics.median(reductions) if reductions else None,
         "statuses": dict(Counter(diagnostics.values())), "suite_sha256": sha(suite_path),
         "split_sha256": sha(audit / "split_manifest.json"), "pairs_sha256": sha(data),
         "source_run": str(args.source.resolve()), "per_problem": diagnostics})
    print(f"Screened {len(seen)}/538 groups; verified {len(pairs)} pairs", flush=True)
    if not pairs:
        raise ValueError("No verified preference pairs were available")


def train(args, pairs):
    import torch
    from datasets import Dataset
    from peft import LoraConfig
    from transformers import AutoModelForCausalLM, AutoTokenizer, set_seed
    from trl import DPOConfig, DPOTrainer

    if importlib.metadata.version("trl") != "0.23.1":
        raise ValueError("Expected TRL 0.23.1 in the NYU GRPO overlay")
    if not torch.cuda.is_available() or not torch.cuda.is_bf16_supported():
        raise ValueError("Need a BF16 GPU")
    set_seed(42)
    tokenizer = AutoTokenizer.from_pretrained(MODEL, revision=REVISION)
    if tokenizer.pad_token_id is None:
        tokenizer.pad_token = tokenizer.eos_token
    model = AutoModelForCausalLM.from_pretrained(MODEL, revision=REVISION, torch_dtype=torch.bfloat16,
                                               attn_implementation="sdpa", use_safetensors=True, low_cpu_mem_usage=True)
    model.config.use_cache = False
    examples = [{"prompt": [{"role": "user", "content": row["prompt"]}],
                 "chosen": [{"role": "assistant", "content": row["chosen"]}],
                 "rejected": [{"role": "assistant", "content": row["rejected"]}]}
                for row in pairs]
    output = args.run / "training"
    config = DPOConfig(output_dir=str(output), num_train_epochs=2, per_device_train_batch_size=1,
                       gradient_accumulation_steps=4, learning_rate=1e-5, beta=0.1, bf16=True,
                       gradient_checkpointing=True, gradient_checkpointing_kwargs={"use_reentrant": False},
                       max_prompt_length=None, max_completion_length=None, max_length=None, use_logits_to_keep=True,
                       precompute_ref_log_probs=True, save_strategy="epoch", save_total_limit=2,
                       logging_steps=1, report_to="none", seed=42, data_seed=42)
    lora = LoraConfig(task_type="CAUSAL_LM", r=8, lora_alpha=16, lora_dropout=0,
                      target_modules=["q_proj", "k_proj", "v_proj", "o_proj", "gate_proj", "up_proj", "down_proj"])
    trainer = DPOTrainer(model=model, args=config, train_dataset=Dataset.from_list(examples),
                         processing_class=tokenizer, peft_config=lora)
    if len(trainer.train_dataset) != len(pairs):
        raise ValueError("Trainer did not retain all verified pairs")
    longest = max(len(row["prompt_input_ids"]) + max(len(row["chosen_input_ids"]), len(row["rejected_input_ids"]))
                  for row in trainer.train_dataset)
    if longest > model.config.max_position_embeddings:
        raise ValueError("A preference pair exceeds the full model context")
    before = {n: p.detach().cpu().clone() for n, p in trainer.model.named_parameters() if p.requires_grad}
    print(f"Starting statement-only DPO on all {len(pairs)} verified pairs, two epochs", flush=True)
    trainer.train()
    changed = any(not torch.equal(p.detach().cpu(), before[n])
                  for n, p in trainer.model.named_parameters() if n in before)
    if not changed or trainer.state.epoch < 2 - 1e-6:
        raise ValueError("DPO did not finish both epochs with an adapter update")
    trainer.save_model(str(output / "adapter"))
    tokenizer.save_pretrained(str(output / "adapter"))
    save(output / "dpo_summary.json", {"status": "completed", "pairs": len(pairs), "epoch": trainer.state.epoch,
         "optimizer_steps": trainer.state.global_step, "adapter_parameters_changed": changed,
         "peak_gpu_gib": torch.cuda.max_memory_allocated() / 1024**3, "beta": config.beta,
         "longest_sequence_tokens": longest, "pairs_sha256": sha(args.run / "pairs.json")})


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("phase", choices=("prepare", "train"))
    for name in ("dataset-root", "example-suite", "source", "run"):
        parser.add_argument("--" + name, type=Path, required=True)
    args = parser.parse_args()
    root, suite_path = args.dataset_root.resolve(), args.example_suite.resolve()
    index, humans, _, metadata, audit = inputs(root, 1, 42)
    suite = load_suite(suite_path, audit)
    selected = training_selection(suite, 0, 42)
    if len(selected) != 538:
        raise ValueError("Expected exactly 538 training problems")
    if args.phase == "prepare":
        prepare(args, root, suite_path, suite, index, humans, metadata, audit, selected)
        return
    report = load(args.run / "mining_summary.json")
    path = args.run / "pairs.json"
    pairs = load(path)
    ids = {r["problem_id"] for r in pairs}
    if (not pairs or len(ids) != len(pairs) or not ids <= set(selected)
            or report["pairs_sha256"] != sha(path) or report["suite_sha256"] != sha(suite_path)
            or report["split_sha256"] != sha(audit / "split_manifest.json")
            or any(r["chosen_count"] >= r["rejected_count"] for r in pairs)):
        raise ValueError("Invalid preference training data")
    train(args, pairs)


if __name__ == "__main__":
    main()
