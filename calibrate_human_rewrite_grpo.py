#!/usr/bin/env python3
"""Measure correctness-first reward diversity on training prompts before GRPO."""

import argparse
import os
import random
import subprocess
import tempfile
from collections import Counter
from pathlib import Path
from types import SimpleNamespace

from best_of_four_human_rewrite import verify_candidate
from grpo_reference_preflight import SCORER_SHA, inputs, load, save, sha
from optimize_human_solutions import tested_build
from original_example_suite import load_suite, verified_cases
from sampled_rewrite_generation import generate_samples
from sft_human_rewrites_pilot import MODEL, REVISION

PROBLEMS = 16
DRAWS = 4
PROMPT_LIMIT = 3072
COMPLETION_LIMIT = 4096


def reward(row, seed_count):
    if not row.get("passes_original_examples", False):
        return -1.0
    if row["status"] != "verified_improvement":
        return 1.0
    count = row["weighted_count"]
    if not (0 < count < seed_count and row["runtime_gate"] == "clears"
            and 0 < row["paired_interval_95"][0] <= row["paired_interval_95"][1] <= 1.025):
        raise ValueError("Inconsistent verified-improvement score")
    return 1 + (seed_count - count) / seed_count


def prepare(screened, trained_ids, tokenizer):
    candidates = sorted(set(screened) - trained_ids)
    random.Random(42).shuffle(candidates)
    selected, over_budget = {}, []
    for pid in candidates:
        if len(selected) == PROBLEMS:
            break
        seed = screened[pid]
        prompt = [{"role": "user", "content": seed["prompt"]}]
        length = len(tokenizer.apply_chat_template(prompt, tokenize=True, add_generation_prompt=True))
        if length > PROMPT_LIMIT:
            over_budget.append(pid)
            continue
        selected[pid] = {**seed, "retry_prompt": seed["prompt"], "input_tokens": length}
    if len(selected) != PROBLEMS:
        raise ValueError("Insufficient unseen training prompts within the calibration budget")
    return selected, over_budget


def summarize(rows):
    candidates = [row for group in rows.values() for row in group]
    diverse = sorted(pid for pid, group in rows.items() if len({row["reward"] for row in group}) > 1)
    gate = Counter(row.get("runtime_gate", "not_timed") for row in candidates)
    return {"problems": len(rows), "attempts": len(candidates), "groups_with_distinct_rewards": len(diverse),
            "distinct_reward_problem_ids": diverse, "correct_candidates": sum(row["reward"] >= 1 for row in candidates),
            "verified_improvements": sum(row["reward"] > 1 for row in candidates), "runtime_gate_counts": dict(gate),
            "statuses": dict(Counter(row["status"] for row in candidates))}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("phase", choices=("generate", "evaluate"))
    for name in ("dataset-root", "example-suite", "screen", "sft", "run"):
        parser.add_argument("--" + name, type=Path, required=True)
    args = parser.parse_args()
    index, _, _, metadata, audit = inputs(args.dataset_root, 1, 42)
    suite = load_suite(args.example_suite, audit)
    screen_file = args.screen / "rewrite_manifest.json"
    screen = load(screen_file)
    if (screen["split"] != "training" or screen["arm"] != "higher-count"
            or screen["suite_sha256"] != sha(args.example_suite)
            or any(suite["problems"][pid]["split"] != "training" for pid in screen["problems"])):
        raise ValueError("Expected the audited higher-count training screen")
    trained = load(args.sft / "training/sft_metadata.json")
    trained_ids = set(trained["provenance"]["selected_training_ids"])
    if (trained["status"] != "completed" or not trained["coverage"]["complete"]
            or not trained["adapter_parameters_changed"] or (trained["model"], trained["revision"]) != (MODEL, REVISION)
            or len(trained_ids) != 182 or not trained_ids <= set(screen["problems"])):
        raise ValueError("Expected the completed all-182 SFT checkpoint")
    adapter = args.sft / "training/adapter"
    plan_path = args.run / "calibration_plan.json"
    fingerprints = {"screen_sha256": sha(screen_file), "example_suite_sha256": sha(args.example_suite),
                    "adapter_sha256": sha(adapter / "adapter_model.safetensors")}
    if args.phase == "generate":
        from transformers import AutoTokenizer

        tokenizer = AutoTokenizer.from_pretrained(MODEL, revision=REVISION)
        seeds, excluded = prepare(screen["problems"], trained_ids, tokenizer)
        args.run.mkdir(parents=True, exist_ok=True)
        plan = {**fingerprints, "seeds": seeds, "over_budget": excluded, "seed": 42, "draws": DRAWS}
        if plan_path.exists() and load(plan_path) != plan:
            raise ValueError("Calibration configuration changed")
        save(plan_path, plan)
        cfg = SimpleNamespace(method="trained", model=MODEL, revision=REVISION, adapter=adapter, draws=DRAWS,
                              max_new_tokens=COMPLETION_LIMIT, revision_contexts=seeds,
                              revision_contexts_sha256=sha(plan_path))
        generate_samples(cfg, sorted(seeds), audit, args.run)
        return

    plan = load(plan_path)
    seeds = plan["seeds"]
    if (any(plan[key] != value for key, value in fingerprints.items()) or len(seeds) != PROBLEMS
            or plan["draws"] != DRAWS or trained_ids.intersection(seeds)
            or any(seed["retry_prompt"] != screen["problems"][pid]["prompt"] for pid, seed in seeds.items())):
        raise ValueError("Calibration plan changed or overlaps the SFT pairs")
    cfg = load(args.run / "trained/run_meta.json")
    expected = {"revision_contexts_sha256": sha(plan_path), "adapter_weights_sha256": fingerprints["adapter_sha256"],
                "validation_ids": sorted(seeds), "draws": DRAWS, "do_sample": True, "max_new_tokens": COMPLETION_LIMIT}
    if any(cfg[key] != value for key, value in expected.items()):
        raise ValueError("Calibration generations do not match the plan")
    compiler = subprocess.check_output(["g++", "--version"], text=True).splitlines()[0]
    target = subprocess.check_output(["g++", "-dumpmachine"], text=True).strip()
    if ((compiler, target) != (metadata["compiler"]["version"], metadata["compiler"]["target"])
            or sha(Path(__file__).with_name("step1c_weighted_asm.py")) != SCORER_SHA):
        raise ValueError("Use the audited NYU host compiler and assembly scorer")
    os.sched_setaffinity(0, {min(os.sched_getaffinity(0))})
    weights = metadata["assembly"]["weights"]
    rows = {}
    for pid, seed in seeds.items():
        source = args.screen / "before" / f"{pid}.cpp"
        if sha(source) != screen["problems"][pid]["seed_sha256"]:
            raise ValueError(f"Seed source changed: {pid}")
        cases = verified_cases(args.example_suite.parent, suite["problems"][pid])
        rows[pid] = []
        with tempfile.TemporaryDirectory(prefix="rewrite-grpo-check-") as tmp:
            work = Path(tmp)
            baseline, score = tested_build(source, work, "seed", cases, args.example_suite.parent, index[pid], weights)
            if baseline is None or score["weighted_instruction_count"] != seed["seed_count"]:
                raise ValueError(f"Seed did not reproduce: {pid}")
            for draw in range(1, DRAWS + 1):
                scratch = work / f"sample-{draw}"
                scratch.mkdir()
                folder = args.run / "trained" / pid / f"sample-{draw}"
                result = verify_candidate(folder, pid, draw, seed, source, baseline, cases, scratch,
                                          index[pid], args.example_suite.parent, weights)
                result["reward"] = reward(result, seed["seed_count"])
                rows[pid].append(result)
        print(f"{pid}: rewards {[round(row['reward'], 3) for row in rows[pid]]}", flush=True)
    summary = summarize(rows)
    save(args.run / "reward_calibration.json", {"summary": summary, "problems": rows, "plan_sha256": sha(plan_path)})
    print(summary, flush=True)


if __name__ == "__main__":
    main()
