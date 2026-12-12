"""Reduction report for best-of-8 runs: how much leaner the wins are, against the best human.

Reads only existing files (no compiling): <run>/plan.json, <run>/scores/*.json and the
lowest-count human per problem from dpo_humans/manifest.json (baseline_weighted_count).

For each run and arm (greedy, best of 8) it reports, over the problems:
  strong_wins                      verified_improvement that also passes the strong tests (as in summary)
  median_win_reduction_percent     median over wins of the best win's count reduction vs the seed
  mean_reduction_all_problems      the same, averaged over every problem, counting a non-win as 0
  ceiling_median_percent           median reduction of the best accepted human vs the seed, over
                                   problems where that human is lighter than the seed (static count only)
  wins_matching_best_human         wins whose count is at or below the best human's count
  median_share_of_ceiling          median over wins of model reduction / best-human reduction
  runtime                          paired runtime interval of each problem's best win: how many have an
                                   upper bound <= 1.0 (faster) and <= 1.025, and the median midpoint

Usage: python bestof_tools/reduction_report.py --humans dpo_humans/manifest.json RUN [RUN ...]
"""
import argparse
import json
import math
import statistics
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import bestof  # noqa: E402


def median(values):
    return round(statistics.median(values), 1) if values else None


def best_win(rows):
    wins = [r for r in rows if bestof.is_win(r) and bestof.passes_strong(r)]
    return min(wins, key=lambda r: r["weighted_count"]) if wins else None


def arm_report(records, rows_of, human_counts):
    wins, all_reductions, shares, matching, midpoints = [], [], [], 0, []
    faster, within = 0, 0
    ceiling = []
    for pid, rec in records.items():
        seed = rec["seed_count"]
        human = human_counts.get(pid)
        if human is not None and human < seed:
            ceiling.append(100.0 * (seed - human) / seed)
        win = best_win(rows_of(rec))
        if win is None:
            all_reductions.append(0.0)
            continue
        reduction = win["count_reduction_percent"]
        wins.append(reduction)
        all_reductions.append(reduction)
        if human is not None:
            if win["weighted_count"] <= human:
                matching += 1
            if human < seed:
                shares.append(min(reduction / (100.0 * (seed - human) / seed), 9.99))
        low, high = (win.get("paired_interval_95") or [None, None])[:2]
        if low and high:
            midpoints.append(math.sqrt(low * high))
            faster += high <= 1.0
            within += high <= 1.025
    return {
        "problems": len(records),
        "strong_wins": len(wins),
        "median_win_reduction_percent": median(wins),
        "mean_reduction_all_problems": round(sum(all_reductions) / len(all_reductions), 1),
        "ceiling_problems_with_lighter_human": len(ceiling),
        "ceiling_median_percent": median(ceiling),
        "wins_matching_best_human": matching,
        "median_share_of_ceiling": round(statistics.median(shares), 2) if shares else None,
        "runtime_wins_with_interval": len(midpoints),
        "runtime_upper_bound_le_1_0": faster,
        "runtime_upper_bound_le_1_025": within,
        "runtime_median_ratio_midpoint": round(statistics.median(midpoints), 3) if midpoints else None,
    }


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--humans", type=Path, required=True)
    parser.add_argument("runs", type=Path, nargs="+")
    args = parser.parse_args()
    human_counts = {pid: row["baseline_weighted_count"]
                    for pid, row in bestof.load(args.humans)["problems"].items()}
    report = {}
    for run in args.runs:
        plan = bestof.load(run / "plan.json")
        records = {pid: bestof.load(run / "scores" / f"{pid}.json") for pid in sorted(plan["problems"])
                   if (run / "scores" / f"{pid}.json").exists()}
        report[run.name] = {
            "greedy": arm_report(records, lambda rec: rec["candidates"][:1], human_counts),
            "best_of_8": arm_report(records, lambda rec: rec["candidates"][1:9], human_counts),
        }
    print(json.dumps(report, indent=1))
    first = next(iter(report))
    sample = next((r for rec in [bestof.load(p) for p in sorted((args.runs[0] / "scores").glob("*.json"))[:20]]
                   for r in rec["candidates"] if bestof.is_win(r)), None)
    if sample:
        print(f"# keys of one win row in {first}: {sorted(sample)}")


if __name__ == "__main__":
    main()
