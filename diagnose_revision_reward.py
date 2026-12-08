#!/usr/bin/env python3
"""Measure how much assembly supervision the saved revision groups supplied."""

import argparse
import json
import math
import statistics
from itertools import combinations
from pathlib import Path


def load(path):
    return json.loads(path.read_text())


def inspect(groups):
    rows = []
    for pid, candidates in sorted(groups.items()):
        passing = [r for r in candidates if r["status"] == "sample_pass"]
        pairs = [(a, b) for a, b in combinations(passing, 2)
                 if a["reward_candidate_weighted_count"] != b["reward_candidate_weighted_count"]]
        gaps, reversed_pairs, tied_pairs = [], 0, 0
        for a, b in pairs:
            cheaper, dearer = sorted((a, b), key=lambda r: r["reward_candidate_weighted_count"])
            gaps.append(cheaper["reward_before_token_penalty"] - dearer["reward_before_token_penalty"])
            difference = cheaper["reward"] - dearer["reward"]
            reversed_pairs += difference < -1e-10
            tied_pairs += math.isclose(difference, 0, abs_tol=1e-10)
        rows.append({"problem_id": pid, "passing": len(passing),
                     "distinct_rewards": len({r["reward"] for r in candidates}),
                     "different_count_pairs": len(pairs), "assembly_reward_gaps": gaps,
                     "ranking_reversals_after_token_penalty": reversed_pairs,
                     "ranking_ties_after_token_penalty": tied_pairs})
    gaps = [gap for r in rows for gap in r["assembly_reward_gaps"]]
    return {"groups_total": len(rows),
            "groups_with_distinct_rewards": sum(r["distinct_rewards"] > 1 for r in rows),
            "groups_with_mixed_pass_and_fail": sum(0 < r["passing"] < 4 for r in rows),
            "groups_with_two_passing_counts": sum(r["different_count_pairs"] > 0 for r in rows),
            "passing_pairs_with_different_counts": len(gaps),
            "median_reward_gap_due_to_count_alone": statistics.median(gaps) if gaps else None,
            "pairs_preferring_the_more_expensive_program_after_token_penalty":
                sum(r["ranking_reversals_after_token_penalty"] for r in rows),
            "pairs_tied_after_token_penalty": sum(r["ranking_ties_after_token_penalty"] for r in rows),
            "per_problem": rows}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--run", required=True, type=Path)
    args = parser.parse_args()
    groups = {}
    for path in (args.run / "ipc").glob("*.reply.json"):
        reply = load(path)
        rows = reply["results"]
        if reply["status"] != "ok" or len(rows) != 4:
            raise ValueError(f"Missing or invalid rollouts: {path}")
        pid = rows[0]["problem_id"]
        if pid in groups or any(row["problem_id"] != pid for row in rows):
            raise ValueError(f"Duplicate or mismatched training group: {pid}")
        groups[pid] = rows
    metadata = load(args.run / "training/smoke_metadata.json")
    if metadata["status"] != "completed" or set(groups) != set(metadata["selected_training_ids"]):
        raise ValueError("Expected a completed one-epoch revision run")
    result = inspect(groups)
    print(json.dumps({key: value for key, value in result.items() if key != "per_problem"}, indent=2))


if __name__ == "__main__":
    main()
