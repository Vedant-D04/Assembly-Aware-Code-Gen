#!/usr/bin/env python3
"""
Summarize Step 1b assembly audit results against the best human baseline.

Default inputs:
  data/asm_audit.jsonl
  data/data_prep_index.jsonl

Useful on the Linux machine after running:
  python3 step1b_asm_audit.py --workers 16

Then:
  python3 summarize_asm_audit.py
  python3 summarize_asm_audit.py --per-problem-csv data/asm_audit_summary.csv
"""

import argparse
import csv
import json
import statistics
import sys
from collections import defaultdict
from pathlib import Path


def mean(xs):
    return sum(xs) / len(xs) if xs else float("nan")


def pct(x):
    return f"{x * 100:.2f}%"


def fmt(x):
    if isinstance(x, int):
        return f"{x:,}"
    if x != x:
        return "n/a"
    return f"{x:,.2f}"


def load_baselines(index_path):
    baselines = {}
    with index_path.open() as f:
        for line in f:
            if not line.strip():
                continue
            rec = json.loads(line)
            baseline = rec.get("best_baseline_asm_count")
            if baseline is not None and baseline > 0:
                baselines[rec["problem_id"]] = {
                    "best_baseline_asm_count": baseline,
                    "baseline_submission_id": rec.get("baseline_submission_id"),
                    "split": rec.get("split"),
                    "n_baseline_pool": rec.get("n_baseline_pool"),
                    "n_validated_solutions": rec.get("n_validated_solutions"),
                }
    return baselines


def load_correct_audit_rows(audit_path, baselines):
    rows = []
    status_counts = defaultdict(int)
    with audit_path.open() as f:
        for line in f:
            if not line.strip():
                continue
            rec = json.loads(line)
            status_counts[rec.get("correctness_status", "missing")] += 1
            if rec.get("correctness_status") != "correct":
                continue
            count = rec.get("instruction_count")
            pid = rec.get("problem_id")
            if count is None or count <= 0 or pid not in baselines:
                continue
            baseline = baselines[pid]["best_baseline_asm_count"]
            rows.append({
                "problem_id": pid,
                "submission_id": rec.get("submission_id"),
                "instruction_count": count,
                "best_baseline_asm_count": baseline,
                "ratio_to_best": count / baseline,
                "gap_to_best": count - baseline,
                "reduction_to_best": (count - baseline) / count,
            })
    return rows, status_counts


def summarize_by_problem(rows, baselines):
    grouped = defaultdict(list)
    for row in rows:
        grouped[row["problem_id"]].append(row["instruction_count"])

    out = []
    for pid, counts in grouped.items():
        baseline = baselines[pid]["best_baseline_asm_count"]
        avg_count = mean(counts)
        out.append({
            "problem_id": pid,
            "n_correct_submissions": len(counts),
            "avg_instruction_count": avg_count,
            "median_instruction_count": statistics.median(counts),
            "min_instruction_count": min(counts),
            "best_baseline_asm_count": baseline,
            "avg_ratio_to_best": avg_count / baseline,
            "avg_gap_to_best": avg_count - baseline,
            "room_vs_avg_pct": (avg_count - baseline) / avg_count,
            "split": baselines[pid].get("split"),
            "baseline_submission_id": baselines[pid].get("baseline_submission_id"),
        })
    return sorted(out, key=lambda r: r["avg_gap_to_best"], reverse=True)


def write_per_problem_csv(path, problem_rows):
    fieldnames = [
        "problem_id",
        "split",
        "n_correct_submissions",
        "avg_instruction_count",
        "median_instruction_count",
        "min_instruction_count",
        "best_baseline_asm_count",
        "avg_ratio_to_best",
        "avg_gap_to_best",
        "room_vs_avg_pct",
        "baseline_submission_id",
    ]
    with path.open("w", newline="") as f:
        w = csv.DictWriter(f, fieldnames=fieldnames)
        w.writeheader()
        for row in problem_rows:
            w.writerow(row)


def main():
    ap = argparse.ArgumentParser(description="Compare audited assembly counts to best human baselines.")
    ap.add_argument("--audit", default="data/asm_audit.jsonl", help="Step 1b audit JSONL")
    ap.add_argument("--index", default="data/data_prep_index.jsonl", help="Data prep index JSONL")
    ap.add_argument("--per-problem-csv", help="Optional output CSV with one row per problem")
    ap.add_argument("--top", type=int, default=10, help="How many largest-gap problems to print")
    args = ap.parse_args()

    audit_path = Path(args.audit)
    index_path = Path(args.index)
    if not audit_path.exists():
        sys.exit(f"ERROR: audit file not found: {audit_path}")
    if not index_path.exists():
        sys.exit(f"ERROR: index file not found: {index_path}")

    baselines = load_baselines(index_path)
    rows, status_counts = load_correct_audit_rows(audit_path, baselines)
    problem_rows = summarize_by_problem(rows, baselines)

    if not rows:
        sys.exit("ERROR: no correct audited rows with matching positive baselines.")

    counts = [r["instruction_count"] for r in rows]
    baseline_repeated = [r["best_baseline_asm_count"] for r in rows]
    ratios = [r["ratio_to_best"] for r in rows]
    gaps = [r["gap_to_best"] for r in rows]

    problem_avg_counts = [r["avg_instruction_count"] for r in problem_rows]
    problem_baselines = [r["best_baseline_asm_count"] for r in problem_rows]
    problem_ratios = [r["avg_ratio_to_best"] for r in problem_rows]

    print("Assembly audit vs. best human baseline")
    print("=" * 44)
    print(f"Correct audited submissions used: {fmt(len(rows))}")
    print(f"Problems represented:             {fmt(len(problem_rows))}")
    print(f"Problems with baselines in index:  {fmt(len(baselines))}")
    print()
    print("Correctness statuses in audit:")
    for status, n in sorted(status_counts.items()):
        print(f"  {status}: {fmt(n)}")
    print()
    print("Submission-weighted view")
    print(f"  Avg audited instruction count:   {fmt(mean(counts))}")
    print(f"  Avg matched best baseline:       {fmt(mean(baseline_repeated))}")
    print(f"  Avg absolute gap to best:        {fmt(mean(gaps))}")
    print(f"  Avg ratio audited/best:          {fmt(mean(ratios))}x")
    print(f"  Net room vs audited average:     {pct((mean(counts) - mean(baseline_repeated)) / mean(counts))}")
    print()
    print("Problem-weighted view")
    print(f"  Avg per-problem audited mean:    {fmt(mean(problem_avg_counts))}")
    print(f"  Avg per-problem best baseline:   {fmt(mean(problem_baselines))}")
    print(f"  Avg per-problem ratio to best:   {fmt(mean(problem_ratios))}x")
    print(f"  Net room vs per-problem average: {pct((mean(problem_avg_counts) - mean(problem_baselines)) / mean(problem_avg_counts))}")
    print()
    print(f"Top {min(args.top, len(problem_rows))} largest average gaps:")
    for row in problem_rows[: args.top]:
        print(
            "  "
            f"{row['problem_id']}: avg={fmt(row['avg_instruction_count'])}, "
            f"best={fmt(row['best_baseline_asm_count'])}, "
            f"gap={fmt(row['avg_gap_to_best'])}, "
            f"room={pct(row['room_vs_avg_pct'])}, "
            f"n={row['n_correct_submissions']}"
        )

    if args.per_problem_csv:
        out_path = Path(args.per_problem_csv)
        write_per_problem_csv(out_path, problem_rows)
        print()
        print(f"Wrote per-problem CSV: {out_path}")


if __name__ == "__main__":
    main()
