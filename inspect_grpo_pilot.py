#!/usr/bin/env python3
"""Read-only pilot diagnostics: lost sample passes, reward groups and trainer logs."""

import argparse
import difflib
import json
import statistics
from collections import Counter
from pathlib import Path


def load(path):
    return json.loads(path.read_text())


def describe(values):
    if not values:
        return None
    return {"count": len(values), "min": min(values), "median": statistics.median(values),
            "max": max(values)}


def inspect(root):
    comparison = load(root / "validation/comparison_summary.json")
    rows = {(r["method"], r["problem_id"]): r for r in comparison["results"]}
    changed = []
    for pid in comparison["selected_validation_ids"]:
        before, after = rows["base", pid], rows["trained", pid]
        if before["status"] != after["status"]:
            changed.append({"problem_id": pid, "before": before["status"], "after": after["status"]})
    batches, passing_rewards, ratios, counts = [], [], [], Counter()
    for path in sorted((root / "ipc").glob("*.reply.json")):
        reply = load(path)
        if reply.get("status") != "ok":
            counts["infrastructure_error_batches"] += 1
            continue
        results = reply["results"]
        rewards = [r["reward"] for r in results]
        passes = [r for r in results if r["status"] == "sample_pass"]
        statuses = Counter(r["status"] for r in results)
        span = max(rewards) - min(rewards)
        category = "mixed_pass_fail" if 0 < len(passes) < len(results) else "all_pass" if passes else "no_pass"
        counts[category] += 1
        counts["identical_reward_batches" if span == 0 else "different_reward_batches"] += 1
        for r in passes:
            passing_rewards.append(r["reward"])
            ratios.append(r["weighted_instruction_count"] / r["human_weighted_instruction_count"])
        request = path.with_name(path.name.replace(".reply.json", ".request.json"))
        request_data = load(request) if request.is_file() else {}
        batches.append({"optimizer_step": request_data.get("optimizer_step"),
                        "problem_ids": sorted({r["problem_id"] for r in results}),
                        "category": category, "statuses": dict(statuses),
                        "reward_range": span, "rewards": rewards})
    batches.sort(key=lambda r: (-1 if r["optimizer_step"] is None else r["optimizer_step"]))
    checkpoints = list((root / "training").glob("checkpoint-*/trainer_state.json"))
    latest = max(checkpoints, key=lambda p: int(p.parent.name.split("-")[-1])) if checkpoints else None
    state = load(latest) if latest else {}
    logs = state.get("log_history", [])
    metrics = {}
    for key in ["loss", "grad_norm", "kl", "reward", "reward_std", "frac_reward_zero_std", "completions/mean_length", "completions/clipped_ratio"]:
        values = [r[key] for r in logs if isinstance(r.get(key), (int, float))]
        metrics[key] = describe(values)
    return {"validation_status_changes": changed, "reward_batch_categories": dict(counts),
            "passing_reward_distribution": describe(passing_rewards),
            "passing_candidate_over_human_instruction_ratio": describe(ratios),
            "batches": batches, "trainer_state_path": str(latest) if latest else None,
            "trainer_metrics": metrics,
            "note": "Reward diversity and logged metrics diagnose training; they do not establish causation or improvement."}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--run", type=Path, required=True)
    args = parser.parse_args()
    root = args.run.resolve()
    result = inspect(root)
    print("VALIDATION STATUS CHANGES")
    print(json.dumps(result["validation_status_changes"], indent=2))
    for label, key in [("REWARD GROUPS", "reward_batch_categories"),
                       ("PASSING REWARDS", "passing_reward_distribution"),
                       ("PASSING INSTRUCTION RATIO (candidate / human)", "passing_candidate_over_human_instruction_ratio"),
                       ("TRAINING METRICS", "trainer_metrics")]:
        print("\n" + label)
        print(json.dumps(result[key], indent=2))
    print("\nPER-STEP REWARDS")
    for row in result["batches"]:
        print(f"step={row['optimizer_step']} {','.join(row['problem_ids'])} {row['category']} "
              f"range={row['reward_range']:.6f} rewards={[round(v, 6) for v in row['rewards']]}")
    for change in result["validation_status_changes"]:
        pid = change["problem_id"]
        before = root / "validation/base" / pid
        after = root / "validation/trained" / pid
        print(f"\nSTATUS CHANGE DETAILS: {pid}")
        for method, folder in [("base", before), ("trained", after)]:
            record = load(folder / "evaluation.json")
            print(method, json.dumps({k: record[k] for k in ["status", "actual_excerpt", "expected_excerpt", "error", "compiler_error", "generated_tokens"] if k in record}, ensure_ascii=False))
        if (before / "solution.cpp").exists() and (after / "solution.cpp").exists():
            diff = list(difflib.unified_diff((before / "solution.cpp").read_text().splitlines(),
                        (after / "solution.cpp").read_text().splitlines(), fromfile="untrained.cpp", tofile="trained.cpp", lineterm=""))
            print("\n".join(diff[:160]))
            if len(diff) > 160:
                print(f"[diff truncated: {len(diff)} lines total]")
    print("\nNo files were modified.")


if __name__ == "__main__":
    main()
