#!/usr/bin/env python3
"""Step 5: one on-policy GRPO-style update with a human-gap reward, from scored best-of-8 samples.

The samples must come from the adapter being updated (the "old" policy), e.g. the training best-of-8
that DPO round 2 generates with the round 1 adapter. No new generation is needed: vLLM already
sampled 8 answers per problem at temperature 0.7, and the CPU scorer already checked them.

Reward per sample (correctness gates everything; runtime uses the verifier gate, upper bound <= 1.025)
  real win (verified, passes the human-agreement tests)   0.5 + 0.5 * min(gap closed, 1.5)
      gap closed = (seed - count) / (seed - best human real win), or (seed - count) / seed with no human win
  correct, lower count, but runtime gate not cleared      0.1
  correct, count raised                                   0
  correct, count unchanged or the seed copied             -0.1
  fails originals or human-agreement tests, no compile,
  truncated, no program                                   -0.1
Copies are never scored below broken programs, so escaping the copy penalty by breaking code does not pay.

Dynamic reward (--reward dynamic --pool-dir DIR), after arXiv 2508.20124, which also rewards CPU instruction counts:
  broken (truncated, invalid output, no program, does not compile)          -1
  compiles but fails any test (originals, human-agreement, large inputs)      0
  correct everywhere                     1 + min-max of C = -ln(executed instructions / seed's) at full scale over
                                         the group's correct samples, with the top capped at min(2, 1 + max C - min C)
DIR is a scaletest pool folder for this run (scaletest.py pool --pool-name ...): it holds, per problem, the
large-input measurements of every strong-correct program keyed by text sha256. Problems with no measured
large tests are skipped. No partial test credit (arXiv 2605.02944 finds it no better than pass/fail).

Speed-weighted reward (--reward speed --pool-dir DIR), anchored on the seed instead of the group, so correct-but-not-
leaner answers score below leaner ones even when the whole group is correct (r = instructions / seed's at full scale):
  broken -1 | fails any test 0 | correct, slower (r > 1.02) 0.25 | correct, same (0.98-1.02) 0.5
  correct and leaner (r < 0.98)          1 + min(1, log2(1/r)): a 2% cut is ~1.03, a 50% cut or more is 2

Advantage (--advantage): "mean" (default for human_gap) is reward minus the group mean; "rloo" is reward minus the
mean of the other samples; "grpo" divides by the group std. Before that change the default was "mean":
reward minus the group mean over the problem's 8 samples (no std scaling). Groups with equal
rewards carry no signal and are skipped.

Update: one pass over the samples, each a single-sequence pass (same memory as the SFT and DPO runs).
Sequence-level importance ratio rho = exp(mean token (log pi - log pi_old)), PPO clip at 1 +/- epsilon,
loss -A * rho * tokens / 1000 (token-sum weighting with a constant normaliser). log pi_old is computed
with the starting adapter before any update. The adapter keeps training in place (one rank-8 LoRA).
"""

import argparse
import json
import math
import random
import sys
import time
from collections import Counter
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import bestof  # noqa: E402
import dpo  # noqa: E402

LOWER_STATUSES = ("inconclusive_deadline_fallback", "rejected", "timing_recheck_failed")


def best_human(human):
    wins = [c["weighted_count"] for c in human["candidates"] if dpo.is_real_win(c)]
    return min(wins) if wins else None


def reward(row, seed, human_best):
    if not bestof.passes_strong(row):
        return -0.1, "incorrect"
    status = row["status"]
    if dpo.is_real_win(row):
        count = row["weighted_count"]
        denom = (seed - human_best) if human_best is not None and human_best < seed else seed
        closed = (seed - count) / denom
        return 0.5 + 0.5 * min(closed, 1.5), "win"
    if status in LOWER_STATUSES or status == "verified_improvement":
        return 0.1, "lower_but_slow"
    if status == "weighted_count_increased":
        return 0.0, "raised"
    if status in ("weighted_count_unchanged", "no_patch"):
        return -0.1, "unchanged"
    return -0.1, "other"


BROKEN_STATUSES = ("response_truncated", "invalid_output", "no_program")


def speed_value(ratio):
    """Speed reward for a correct program, anchored on the seed (ratio = its executed instructions / seed's)."""
    if ratio > 1.02:
        return 0.25
    if ratio >= 0.98:
        return 0.5
    return 1.0 + min(1.0, -math.log2(ratio))


def dynamic_rewards(pid, rows, folders, pool_dir, mode="dynamic"):
    """Per-sample rewards from executed instructions on the large inputs, or None when unmeasured."""
    path = pool_dir / f"{pid}.json"
    if not path.exists():
        return None
    record = bestof.load(path)
    if record.get("status") != "scored":
        return None
    top = str(record["top_scale"])
    values, kinds, scores = [], [], []
    for (arm, draw, folder), row in zip(folders, rows):
        source = folder / "solution.cpp"
        compiled = row.get("passes_original_examples") or row.get("status") in ("original_example_fail", "cleanup_failed")
        if not source.exists() or row.get("status") in BROKEN_STATUSES or not compiled:
            values.append(-1.0)
            kinds.append("broken")
            continue
        if not bestof.passes_strong(row):
            values.append(0.0)
            kinds.append("fails_tests")
            continue
        program = record["programs"].get(dpo_sha(source.read_text()))
        if program is None:
            raise ValueError(f"Strong-correct sample missing from the pool: {pid} draw {draw}")
        ratio = (program.get("instruction_ratio") or {}).get(top)
        rows_ok = program.get("tests") and all(t["status"] == "ok" and t.get("correct") for t in program["tests"])
        if not rows_ok or ratio is None or ratio <= 0:
            values.append(0.0)
            kinds.append("fails_large_input")
            continue
        if mode == "speed":
            values.append(speed_value(ratio))
            kinds.append("leaner" if ratio < 0.98 else "slower" if ratio > 1.02 else "same_speed")
            continue
        values.append(None)
        kinds.append("correct")
        scores.append(-math.log(ratio))
    if scores:
        low, high = min(scores), max(scores)
        top_value = min(2.0, 1.0 + high - low)
        it = iter(scores)
        for i, v in enumerate(values):
            if v is None:
                c = next(it)
                values[i] = 1.0 if high == low else 1.0 + (c - low) * (top_value - 1.0) / (high - low)
    return values, kinds


def dpo_sha(text):
    import hashlib
    return hashlib.sha256(text.encode()).hexdigest()


def advantages(values, mode):
    n, mean = len(values), sum(values) / len(values)
    if mode == "rloo":
        return [(v - (sum(values) - v) / (n - 1)) for v in values]
    if mode == "grpo":
        std = (sum((v - mean) ** 2 for v in values) / n) ** 0.5
        return [(v - mean) / (std + 1e-4) for v in values]
    return [v - mean for v in values]


def build_groups(args):
    run = args.bestof_run
    prepared, plan = bestof.load(run / "prepared.json"), bestof.load(run / "plan.json")
    if prepared.get("split") != "training":
        raise ValueError("RL samples must come from the training split")
    groups, kinds, skipped = [], Counter(), Counter()
    for pid in sorted(plan["problems"]):
        score = bestof.load(run / "scores" / f"{pid}.json")
        if args.reward == "human_gap":
            human = bestof.load(args.humans_dir / f"{pid}.json")
            if human.get("seed_count", score["seed_count"]) != score["seed_count"]:
                raise ValueError(f"Human checks were made against a different seed: {pid}")
        prompt = plan["problems"][pid]["retry_prompt"]
        folders = bestof.candidate_folders(run, pid)[1:]  # samples only, not greedy
        rows = score["candidates"][1:]
        if args.reward in ("dynamic", "speed"):
            result = dynamic_rewards(pid, rows, folders, args.pool_dir, args.reward)
            if result is None:
                skipped["no_large_tests"] += 1
                continue
            pairs = list(zip(*result))
        else:
            hb = best_human(human)
            pairs = [reward(row, score["seed_count"], hb) for row in rows]
        members = []
        for (arm, draw, folder), (value, kind) in zip(folders, pairs):
            kinds[kind] += 1
            raw = folder / "raw_response.txt"
            members.append({"problem_id": pid, "draw": draw, "reward": value, "kind": kind,
                            "text": raw.read_text().strip() if raw.exists() else "", "prompt": prompt})
        values = [m["reward"] for m in members]
        if len(set(values)) <= 1:
            skipped["equal_rewards"] += 1
            continue
        for m, a in zip(members, advantages(values, args.advantage)):
            m["advantage"] = a
        groups.append(members)
    return groups, kinds, skipped


def train(args):
    import importlib.metadata
    from transformers import AutoTokenizer

    tokenizer = AutoTokenizer.from_pretrained(bestof.MODEL, revision=bestof.REVISION, use_fast=True,
                                              local_files_only=True)
    groups, kinds, skipped = build_groups(args)
    samples, dropped = [], Counter()
    for group in groups:
        for m in group:
            if not m["text"] or abs(m["advantage"]) < 1e-9:
                dropped["empty_or_zero_advantage"] += 1
                continue
            try:
                seq = dpo.sequence(tokenizer, m["problem_id"], m["prompt"], m["text"])
            except ValueError:
                dropped["chat_rendering"] += 1
                continue
            if len(seq["input_ids"]) > args.token_cap:
                dropped["over_token_cap"] += 1
                continue
            samples.append((m, seq))
    base = str(args.parent_adapter) == "none"  # a fresh rank-8 LoRA on the untrained model
    parent_meta = ({"status": "completed", "model": bestof.MODEL, "revision": bestof.REVISION,
                    "provenance": {"selected_training_ids": []}} if base else
                   bestof.load(args.parent_adapter.parent / "sft_metadata.json"))
    parent_sha = "base-model" if base else bestof.sha(args.parent_adapter / "adapter_model.safetensors")
    if parent_meta["status"] != "completed" or (parent_meta["model"], parent_meta["revision"]) != (
            bestof.MODEL, bestof.REVISION):
        raise ValueError("Expected a completed parent adapter")
    sampler = bestof.load(args.bestof_run / "prepared.json")
    if sampler["adapter_sha256"] != parent_sha:
        raise ValueError("The samples were not generated by the parent adapter; the update would be off-policy")
    report = {"groups_with_signal": len(groups), "groups_skipped": dict(skipped), "sample_kinds": dict(kinds),
              "dropped": dict(dropped), "training_samples": len(samples),
              "positive_advantage": sum(m["advantage"] > 0 for m, _ in samples)}
    print(json.dumps(report, indent=1), flush=True)
    out = args.out
    out.mkdir(parents=True, exist_ok=True)
    bestof.save(out / "groups.json", {**report, "samples": [
        {k: m[k] for k in ("problem_id", "draw", "reward", "kind", "advantage")} for m, _ in samples]})
    if args.dry_run:
        return
    if len(samples) < 100:
        raise ValueError(f"Only {len(samples)} samples with signal; not training")

    import torch
    from peft import PeftModel
    from transformers import AutoModelForCausalLM

    device = torch.device(getattr(args, "device", "cuda"))
    if device.type == "cuda" and (not torch.cuda.is_available() or not torch.cuda.is_bf16_supported()):
        raise ValueError("Need a BF16 GPU")
    random.seed(42)
    torch.manual_seed(42)
    model = AutoModelForCausalLM.from_pretrained(bestof.MODEL, revision=bestof.REVISION, torch_dtype=torch.bfloat16,
                                                 attn_implementation="sdpa", use_safetensors=True,
                                                 low_cpu_mem_usage=True, local_files_only=True).to(device)
    model.config.use_cache = False
    model.gradient_checkpointing_enable(gradient_checkpointing_kwargs={"use_reentrant": False})
    model.enable_input_require_grads()
    if base:
        from peft import LoraConfig, get_peft_model
        model = get_peft_model(model, LoraConfig(task_type="CAUSAL_LM", r=8, lora_alpha=16, lora_dropout=0.0,
                                                 target_modules=["q_proj", "k_proj", "v_proj", "o_proj",
                                                                 "gate_proj", "up_proj", "down_proj"]))
    else:
        model = PeftModel.from_pretrained(model, str(args.parent_adapter), is_trainable=True)
    model.train()
    params = [p for p in model.parameters() if p.requires_grad]
    before = {n: p.detach().cpu().clone() for n, p in model.named_parameters() if p.requires_grad}

    def peak():
        return torch.cuda.max_memory_allocated() / 1024 ** 3 if device.type == "cuda" else 0.0

    def mean_logp(seq):
        from torch.nn import functional as F
        ids = torch.tensor([seq["input_ids"]], device=device)
        labels = torch.tensor([seq["labels"]], device=device)
        start = seq["start"]
        logits = model(input_ids=ids, logits_to_keep=ids.shape[1] - start + 1).logits[:, :-1, :].float()
        targets = labels[:, start:]
        total = -F.cross_entropy(logits.reshape(-1, logits.shape[-1]), targets.reshape(-1), ignore_index=-100,
                                 reduction="sum")
        n = int((targets != -100).sum())
        return total / n, n

    started = time.time()
    old = []
    with torch.no_grad():
        for number, (_, seq) in enumerate(samples, 1):
            old.append(float(mean_logp(seq)[0]))
            if number % 100 == 0 or number == len(samples):
                print(f"old log-probs {number}/{len(samples)} ({time.time() - started:.0f}s)", flush=True)

    optimizer = torch.optim.AdamW(params, lr=args.learning_rate, weight_decay=0.0)
    order = list(range(len(samples)))
    random.Random(42).shuffle(order)
    total_steps = math.ceil(len(order) / args.accumulation)
    log = open(out / "train_log.jsonl", "a")
    step, window = 0, []
    optimizer.zero_grad(set_to_none=True)
    for position, index in enumerate(order, 1):
        m, seq = samples[index]
        a = m["advantage"]
        lp, n = mean_logp(seq)
        ratio = torch.exp(lp - old[index])
        r = float(ratio.detach())
        clipped = (a > 0 and r > 1 + args.epsilon) or (a < 0 and r < 1 - args.epsilon)
        if not clipped:
            loss = -a * ratio * n / 1000.0
            (loss / args.accumulation).backward()
        window.append({"ratio": r, "clipped": float(clipped), "advantage": a, "reward": m["reward"]})
        del lp, ratio
        if position % args.accumulation == 0 or position == len(order):
            step += 1
            norm = float(torch.nn.utils.clip_grad_norm_(params, 1.0))
            optimizer.step()
            optimizer.zero_grad(set_to_none=True)
            entry = {"step": step, "of": total_steps, "grad_norm": norm, "elapsed_s": round(time.time() - started),
                     "mean_ratio": sum(w["ratio"] for w in window) / len(window),
                     "clipped": sum(w["clipped"] for w in window) / len(window),
                     "mean_reward": sum(w["reward"] for w in window) / len(window)}
            log.write(json.dumps(entry) + "\n")
            log.flush()
            if step % 5 == 0 or step == total_steps:
                print(json.dumps(entry), flush=True)
            if args.save_every and step % args.save_every == 0 and step < total_steps:
                model.save_pretrained(str(out / "checkpoint"))  # partial progress if the job is killed
            window = []
    changed = any(not torch.equal(p.detach().cpu(), before[n]) for n, p in model.named_parameters() if n in before)
    if not changed:
        raise ValueError("The adapter did not change")
    model.save_pretrained(str(out / "adapter"))
    tokenizer.save_pretrained(str(out / "adapter"))
    provenance = {
        "bestof_run": str(args.bestof_run), "parent_adapter": str(args.parent_adapter),
        "parent_adapter_sha256": parent_sha,
        "humans_dir": str(args.humans_dir), **report,
        "selected_training_ids": sorted({*parent_meta["provenance"]["selected_training_ids"],
                                         *(m["problem_id"] for m, _ in samples)}),
    }
    packages = {k: importlib.metadata.version(k) for k in ("torch", "transformers", "peft")}
    bestof.save(out / "sft_metadata.json", {
        "status": "completed", "training_method": ({"dynamic": "grpo_step_dynamic_instruction_reward",
                                                     "speed": "grpo_step_speed_weighted_reward"}[args.reward]
                                                    if args.reward in ("dynamic", "speed")
                                                    else "grpo_single_step_human_gap_reward"),
        "model": bestof.MODEL, "revision": bestof.REVISION, "provenance": provenance,
        "config": {"learning_rate": args.learning_rate, "epsilon": args.epsilon, "accumulation": args.accumulation,
                   "token_cap": args.token_cap, "optimizer_steps": step,
                   "reward": args.reward, "pool_dir": str(args.pool_dir), "advantage": args.advantage, "runtime_bound": dpo.RUNTIME_BOUND},
        "adapter_parameters_changed": changed, "packages": packages, "elapsed_s": round(time.time() - started),
        "max_gpu_memory_allocated_gib": peak()})
    print(f"Saved {out / 'adapter'} after {step} steps, peak {peak():.1f} GiB", flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--bestof-run", type=Path, required=True, help="Scored training best-of-8 from the parent")
    parser.add_argument("--humans-dir", type=Path, help="Human checks on the same seeds (human_gap reward)")
    parser.add_argument("--reward", choices=("human_gap", "dynamic", "speed"), default="human_gap")
    parser.add_argument("--pool-dir", type=Path, help="dynamic reward: scaletest pool folder for this run")
    parser.add_argument("--advantage", choices=("mean", "rloo", "grpo"), default=None,
                        help="default: rloo for the dynamic reward, mean for human_gap")
    parser.add_argument("--save-every", type=int, default=25, help="optimizer steps between checkpoints")
    parser.add_argument("--parent-adapter", type=Path, required=True)
    parser.add_argument("--out", type=Path, required=True, help="Writes adapter/, sft_metadata.json, groups.json")
    parser.add_argument("--learning-rate", type=float, default=2e-6)
    parser.add_argument("--epsilon", type=float, default=0.2)
    parser.add_argument("--accumulation", type=int, default=16)
    parser.add_argument("--token-cap", type=int, default=4096)
    parser.add_argument("--dry-run", action="store_true", help="Only compute rewards and groups")
    args = parser.parse_args()
    if args.advantage is None:
        args.advantage = "mean" if args.reward == "human_gap" else "rloo"
    if args.reward != "human_gap" and not args.pool_dir:
        parser.error(f"--reward {args.reward} needs --pool-dir")
    if args.reward == "human_gap" and not args.humans_dir:
        parser.error("--reward human_gap needs --humans-dir")
    train(args)


if __name__ == "__main__":
    main()
