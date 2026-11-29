#!/usr/bin/env python3
"""Read-only inspection of full GRPO validation outcomes and changed programs."""

import argparse
import difflib
import json
import math
import statistics
from pathlib import Path


def load(path):
    return json.loads(path.read_text())


def analyse(summary):
    selected = summary["selected_validation_ids"]
    if not selected or len(selected) != len(set(selected)):
        raise ValueError("Empty or duplicate validation selection")
    rows = summary["results"]
    lookup = {(r["method"], r["problem_id"]): r for r in rows}
    expected = {(method, pid) for method in ["base", "trained"] for pid in selected}
    if len(lookup) != len(rows) or set(lookup) != expected:
        raise ValueError("Comparison is incomplete, duplicated, or contains unexpected IDs")
    lost, gained, common, changes = [], [], [], []
    for pid in selected:
        before, after = lookup["base", pid], lookup["trained", pid]
        old_pass, new_pass = before["status"] == "sample_pass", after["status"] == "sample_pass"
        if old_pass and not new_pass:
            lost.append(pid)
        elif new_pass and not old_pass:
            gained.append(pid)
        elif old_pass and new_pass:
            h, q = before["weighted_instruction_count"], after["weighted_instruction_count"]
            if not all(isinstance(v, (float, int)) and not isinstance(v, bool) and math.isfinite(v) and v > 0 for v in [h, q]):
                raise ValueError(f"Invalid weighted count for {pid}")
            common.append({"problem_id": pid, "base": h, "trained": q,
                           "reduction_percent": 100 * (h - q) / h,
                           "base_tokens": before["generated_tokens"], "trained_tokens": after["generated_tokens"],
                           "base_wall_ms": before.get("timing", {}).get("candidate_median_wall_ms"),
                           "trained_wall_ms": after.get("timing", {}).get("candidate_median_wall_ms")})
        if before["status"] != after["status"]:
            changes.append({"problem_id": pid, "base": before["status"], "trained": after["status"]})
    values = [r["reduction_percent"] for r in common]
    return {"selected": len(selected), "base_passes": len(common) + len(lost),
            "trained_passes": len(common) + len(gained), "lost": lost, "gained": gained,
            "common": common, "status_changes": changes,
            "fewer_instructions": sum(r["trained"] < r["base"] for r in common),
            "equal_instructions": sum(r["trained"] == r["base"] for r in common),
            "more_instructions": sum(r["trained"] > r["base"] for r in common),
            "mean_reduction_percent": statistics.mean(values) if values else None,
            "median_reduction_percent": statistics.median(values) if values else None}


def program_diff(root, pid, limit):
    before = root / "base" / pid / "solution.cpp"
    after = root / "trained" / pid / "solution.cpp"
    if not before.exists() or not after.exists():
        return "[One or both extracted source files are missing.]"
    lines = list(difflib.unified_diff(before.read_text().splitlines(), after.read_text().splitlines(),
                 fromfile=f"{pid}/base.cpp", tofile=f"{pid}/trained.cpp", lineterm=""))
    if not lines:
        return "[Source text is identical. Inspect runtime/output variability and evaluation records.]"
    text = "\n".join(lines[:limit])
    if len(lines) > limit:
        text += f"\n[Diff truncated: {len(lines)} lines total.]"
    return text


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--validation-root", type=Path, required=True)
    parser.add_argument("--dataset-root", type=Path, help="Optional grpo_inputs folder for lost-case original input/output")
    parser.add_argument("--diff-lines", type=int, default=100)
    args = parser.parse_args()
    if args.diff_lines < 1:
        parser.error("--diff-lines must be positive")
    root = args.validation_root.resolve()
    summary = load(root / "comparison_summary.json")
    result = analyse(summary)
    print(f"Sample passes: base {result['base_passes']}/{result['selected']}; trained {result['trained_passes']}/{result['selected']}")
    print("Lost passes:", ", ".join(result["lost"]) or "none")
    print("New passes:", ", ".join(result["gained"]) or "none")
    print(f"Matched passing programs: {len(result['common'])}; fewer instructions {result['fewer_instructions']}; unchanged {result['equal_instructions']}; more instructions {result['more_instructions']}")
    print("Mean reduction (%):", result["mean_reduction_percent"])
    print("Median reduction (%):", result["median_reduction_percent"])
    print("\nINSTRUCTION CHANGES ON MATCHED PASSES")
    for row in sorted(result["common"], key=lambda r: -r["reduction_percent"]):
        timing = ""
        if row["base_wall_ms"] is not None and row["trained_wall_ms"] is not None:
            timing = f"; measured wall ms={row['base_wall_ms']:.3f} -> {row['trained_wall_ms']:.3f}"
        print(f"{row['problem_id']}: {row['base']:g} -> {row['trained']:g}; reduction={row['reduction_percent']:.2f}%; tokens={row['base_tokens']} -> {row['trained_tokens']}{timing}")
    print("\nALL STATUS CHANGES")
    for row in result["status_changes"]:
        print(f"{row['problem_id']}: {row['base']} -> {row['trained']}")
    index = {}
    if args.dataset_root:
        for line in (args.dataset_root / "data/dataset_audit_nyu/original_sample_index.jsonl").read_text().splitlines():
            if line.strip():
                row = json.loads(line)
                index[row["problem_id"]] = row
    for pid in result["lost"]:
        print(f"\nLOST PASS DETAILS: {pid}")
        for method in ["base", "trained"]:
            row = load(root / method / pid / "evaluation.json")
            fields = ["status", "actual_excerpt", "expected_excerpt", "error", "exit_code", "compiler_error", "generated_tokens"]
            print(method, json.dumps({k: row[k] for k in fields if k in row}, ensure_ascii=False))
        if pid in index:
            native = index[pid]["original_sample"]
            for label, key in [("Original input", "input_path"), ("Expected output", "output_path")]:
                path = (args.dataset_root / native[key]).resolve()
                path.relative_to(args.dataset_root.resolve())
                print(label + ":", path.read_text(errors="replace")[:1500])
        print(program_diff(root, pid, args.diff_lines))
    print("\nCODE CHANGES FOR IMPROVED MATCHED PASSES")
    for row in result["common"]:
        if row["reduction_percent"] > 0:
            print(program_diff(root, row["problem_id"], args.diff_lines))
    print("\nCounts concern original-sample passes, not proven general correctness. Times are descriptive separate runs, not paired before/after speedup tests. No files were modified.")


if __name__ == "__main__":
    main()
