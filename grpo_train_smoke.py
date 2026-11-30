#!/usr/bin/env python3
"""One actual GRPO optimizer step with LoRA, KL and host compiler rewards."""

import argparse
import importlib.metadata
import json
import math
import platform
import sys
import time
import uuid
from pathlib import Path

from grpo_reference_preflight import inputs, load, save, sha
from step2_qwen14b_baseline import PROMPT
from original_example_suite import load_suite, training_selection

MODEL = "Qwen/Qwen2.5-Coder-1.5B-Instruct"
REVISION = "2e1fd397ee46e1388853d2af2c993145b0f1098a"


def check_epoch_coverage(selected, seen, candidates, steps, epochs):
    if epochs is not None and epochs >= 1 and set(selected) - set(seen):
        return 'An epoch finished without scoring every selected problem'
    if epochs == 1 and (steps != len(selected) or candidates != 4 * len(selected)):
        return 'One-pass rollout/update counts differ from the expected four candidates and one update per problem'
    return None


def request_rewards(ipc, candidates, step, timeout=900):
    identity = uuid.uuid4().hex
    save(ipc / (identity + ".request.json"), {"id": identity, "optimizer_step": step, "candidates": candidates})
    reply = ipc / (identity + ".reply.json")
    deadline = time.monotonic() + timeout
    while not reply.exists():
        if time.monotonic() >= deadline:
            raise TimeoutError("Host reward worker did not respond; aborting instead of inventing rewards")
        time.sleep(0.1)
    result = load(reply)
    if result.get("status") != "ok" or result.get("id") != identity or len(result["results"]) != len(candidates):
        raise RuntimeError(f"Reward worker failed: {result}")
    rewards = [row["reward"] for row in result["results"]]
    if not all(isinstance(r, (int, float)) and math.isfinite(r) for r in rewards):
        raise ValueError("Nonfinite or invalid reward")
    return rewards


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--dataset-root", type=Path, required=True)
    parser.add_argument("--ipc", type=Path, required=True)
    parser.add_argument("--output", type=Path, required=True)
    duration = parser.add_mutually_exclusive_group()
    duration.add_argument("--max-steps", type=int)
    duration.add_argument("--epochs", type=float)
    parser.add_argument("--save-steps", type=int, default=1)
    parser.add_argument("--shuffle", action="store_true")
    parser.add_argument("--example-suite", type=Path, required=True)
    parser.add_argument("--training-count", type=int, default=16, help="0 selects every eligible training problem")
    args = parser.parse_args()
    if args.max_steps is None and args.epochs is None:
        args.max_steps = 1
    if (args.max_steps is not None and args.max_steps < 1) or args.save_steps < 1:
        parser.error("Step counts must be positive")
    if args.epochs is not None and (not math.isfinite(args.epochs) or args.epochs <= 0):
        parser.error('Epochs must be finite and positive')
    root, ipc, output = args.dataset_root.resolve(), args.ipc.resolve(), args.output.resolve()
    index, humans, selected, audit_meta, audit = inputs(root, 1, 42)
    suite_path = args.example_suite.resolve()
    suite = load_suite(suite_path, audit)
    selected = training_selection(suite, args.training_count, 42)
    worker = load(ipc / "ready.json")
    if worker.get('example_suite_sha256') != sha(suite_path) or worker.get('correctness_scope') != 'all_original_examples_v2':
        raise ValueError('Trainer requires a worker using the identical all-original-examples audit')
    hashes = {n: sha(audit / n) for n in ["split_manifest.json", "human_references.csv", "original_sample_index.jsonl", "audit_metadata.json"]}
    if worker["selected_training_ids"] != selected or worker["audit_hashes"] != hashes:
        raise ValueError("Trainer and host worker disagree on dataset/cohort")
    if worker["host"] != platform.node():
        raise ValueError("Reward worker is not on the training host")
    print("Importing GRPO libraries...", flush=True)
    import torch
    from datasets import Dataset
    from peft import LoraConfig
    from transformers import AutoModelForCausalLM, AutoTokenizer, set_seed
    from trl import GRPOConfig, GRPOTrainer
    if not torch.cuda.is_available() or not torch.cuda.is_bf16_supported():
        raise ValueError("Need a BF16 GPU allocation")
    output.mkdir(parents=True, exist_ok=False)
    set_seed(42)
    tokenizer = AutoTokenizer.from_pretrained(MODEL, revision=REVISION)
    tokenizer.padding_side = "left"
    if tokenizer.pad_token_id is None:
        tokenizer.pad_token = tokenizer.eos_token
    dataset_rows = [{"problem_id": pid, "prompt": [{"role": "user", "content": PROMPT.format(statement=index[pid]["problem_statement"])}]} for pid in selected]
    prompt_lengths = {row["problem_id"]: len(tokenizer.apply_chat_template(row["prompt"], tokenize=True, add_generation_prompt=True)) for row in dataset_rows}
    longest = max(prompt_lengths.values())
    model = AutoModelForCausalLM.from_pretrained(MODEL, revision=REVISION, torch_dtype=torch.bfloat16,
                                               attn_implementation="sdpa", use_safetensors=True)
    if longest + 4096 > model.config.max_position_embeddings:
        raise ValueError("Prompt exceeds model context; refuse silent truncation")
    # Preserve the pilot reward/optimizer settings while broadening data coverage.
    config = GRPOConfig(output_dir=str(output), max_steps=args.max_steps if args.max_steps is not None else -1,
                        num_train_epochs=args.epochs if args.epochs is not None else 1.0,
                        per_device_train_batch_size=1, gradient_accumulation_steps=4,
                        steps_per_generation=4,
                        num_generations=4, max_completion_length=4096, max_prompt_length=None,
                        learning_rate=1e-5, beta=0.02, num_iterations=1,
                        temperature=0.8, top_p=0.95, top_k=None,
                        bf16=True, fp16=False, gradient_checkpointing=True,
                        gradient_checkpointing_kwargs={"use_reentrant": False},
                        disable_dropout=True, use_vllm=False, loss_type="dapo", scale_rewards="group",
                        mask_truncated_completions=False, shuffle_dataset=args.shuffle,
                        optim="adamw_torch", max_grad_norm=1.0, lr_scheduler_type="constant",
                        warmup_steps=0, logging_steps=1, save_strategy="steps", save_steps=args.save_steps,
                        save_total_limit=8, report_to="none", seed=42, data_seed=42,
                        dataloader_num_workers=0, remove_unused_columns=False)
    adapter = LoraConfig(task_type="CAUSAL_LM", r=8, lora_alpha=16, lora_dropout=0.0,
                         target_modules=["q_proj", "k_proj", "v_proj", "o_proj", "gate_proj", "up_proj", "down_proj"])
    callback_state = {"trainer": None}
    seen_problems = set()
    candidate_count = 0

    def compiler_reward(completions, problem_id, **kwargs):
        nonlocal candidate_count
        if len(completions) != len(problem_id):
            raise ValueError("Completion/problem IDs misaligned")
        candidates = []
        for i, (pid, completion) in enumerate(zip(problem_id, completions)):
            text = "".join(message["content"] for message in completion) if isinstance(completion, list) else completion
            generated_tokens = len(kwargs["completion_ids"][i]) if "completion_ids" in kwargs else None
            candidates.append({"problem_id": pid, "text": text, "input_tokens": prompt_lengths[pid],
                               "generated_tokens": generated_tokens,
                               "hit_token_limit": generated_tokens is not None and generated_tokens >= 4096})
        trainer = callback_state["trainer"]
        rewards = request_rewards(ipc, candidates, trainer.state.global_step if trainer else 0)
        seen_problems.update(problem_id)
        candidate_count += len(candidates)
        save(output / 'coverage.json', {'selected_count': len(selected), 'seen_count': len(seen_problems),
             'seen_ids': sorted(seen_problems), 'missing_ids': sorted(set(selected) - seen_problems),
             'candidates_scored': candidate_count})
        return rewards

    trainer = GRPOTrainer(model=model, args=config, reward_funcs=compiler_reward,
                          train_dataset=Dataset.from_list(dataset_rows), processing_class=tokenizer,
                          peft_config=adapter)
    callback_state["trainer"] = trainer
    if trainer.accelerator.num_processes != 1:
        raise ValueError('This experiment is configured for exactly one GPU process')
    loader_batches = len(trainer.get_train_dataloader())
    expected_epoch_steps = math.ceil(loader_batches / config.gradient_accumulation_steps)
    if args.epochs == 1 and expected_epoch_steps != len(selected):
        raise ValueError(f'Unexpected GRPO epoch size: {expected_epoch_steps} steps for {len(selected)} problems; inspect sampler before training')
    trainable = {name: p.detach().cpu().clone() for name, p in trainer.model.named_parameters() if p.requires_grad}
    metadata = {"status": "running", "scope": "full_eligible_training_split" if args.training_count == 0 else "training_subset_experiment",
                "model": MODEL, "revision": REVISION, "selected_training_ids": selected,
                "host_worker": worker, "gpu": torch.cuda.get_device_name(0), "python": sys.version,
                "packages": {p: importlib.metadata.version(p) for p in ["torch", "transformers", "accelerate", "trl", "peft", "datasets"]},
                "config": config.to_dict(), "lora": adapter.to_dict(), "script_sha256": sha(Path(__file__)),
                "trainable_parameters": sum(p.numel() for p in trainable.values()),
                "longest_prompt_tokens": longest, "explicit_token_penalty": 0,
                "correctness_scope": "all_original_examples_v2", "epoch_dataloader_batches": loader_batches,
                "expected_optimizer_steps_per_epoch": expected_epoch_steps}
    # PEFT configs contain sets; serialise through its JSON-compatible form.
    metadata["lora"] = json.loads(json.dumps(metadata["lora"], default=lambda v: sorted(v) if isinstance(v, set) else str(v)))
    save(output / "smoke_metadata.json", metadata)
    print(f"Training problems: {len(selected)}; duration: {str(args.epochs) + ' epochs' if args.epochs is not None else str(args.max_steps) + ' steps'}; expected steps/epoch: {expected_epoch_steps}", flush=True)
    result = trainer.train()
    trainer.save_model(str(output / "adapter"))
    tokenizer.save_pretrained(str(output / "adapter"))
    changed = any(not torch.equal(p.detach().cpu(), trainable[name]) for name, p in trainer.model.named_parameters() if name in trainable)
    metadata.update(status="completed", optimizer_steps=trainer.state.global_step,
                    adapter_parameters_changed=changed, trainer_metrics=result.metrics,
                    max_gpu_memory_allocated_gib=torch.cuda.max_memory_allocated() / 1024**3,
                    warning=None if changed else "No adapter change: inspect rollout reward diversity and gradient logs; this is not evidence of learning")
    metadata.update(seen_training_problems=len(seen_problems), candidates_scored=candidate_count,
                    missing_training_ids=sorted(set(selected) - seen_problems))
    coverage_warning = check_epoch_coverage(selected, seen_problems, candidate_count, trainer.state.global_step, args.epochs)
    if coverage_warning:
        metadata.update(status='incomplete_coverage', warning=coverage_warning)
    save(output / "smoke_metadata.json", metadata)
    if metadata['status'] != 'completed':
        raise RuntimeError(metadata['warning'])
    print(json.dumps({k: metadata[k] for k in ["status", "optimizer_steps", "adapter_parameters_changed", "max_gpu_memory_allocated_gib", "warning"]}, indent=2), flush=True)
    print(f"Saved adapter and logs: {output}", flush=True)


if __name__ == "__main__":
    main()
