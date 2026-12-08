#!/usr/bin/env python3
"""Rebenchmark saved Qwen14B/human pairs on original samples, without a GPU."""

import argparse
import json
import os
import platform
import random
import statistics
import subprocess
import sys
import time
from collections import Counter
from pathlib import Path

from benchmark_execution_time import sha256


def save_json(path, value):
    temporary = path.with_suffix(".tmp")
    temporary.write_text(json.dumps(value, indent=2) + "\n")
    temporary.replace(path)


def eligible_pairs(root, baseline, references=None):
    with (root / "data/data_prep_index.jsonl").open() as handle:
        index = {}
        for line in handle:
            if line.strip():
                row = json.loads(line)
                pid = row["problem_id"]
                if pid in index:
                    raise ValueError(f"Duplicate problem in index: {pid}")
                index[pid] = row
    pairs = []
    missing = []
    for path in sorted((baseline / "problems").glob("*/result.json")):
        result = json.loads(path.read_text())
        if result["status"] != "correct":
            continue
        pid = result["problem_id"]
        if references is not None and pid not in references:
            continue
        if pid not in index or not index[pid].get("public_tests"):
            raise ValueError(f"No original sample for historically passing problem {pid}")
        native = index[pid]["public_tests"][0]
        sid = references[pid]["submission_id"] if references is not None else result["human_best_submission_id"]
        if not sid.startswith("s") or not sid[1:].isdigit():
            raise ValueError(f"Invalid human submission ID: {sid}")
        human = root / "Project_CodeNet/data" / pid / "C++" / (sid + ".cpp")
        paths = {"human_source": human, "qwen_source": path.with_name("solution.cpp"),
                 "original_input": root / native["input_path"],
                 "original_output": root / native["output_path"]}
        absent = [str(p) for p in paths.values() if not p.is_file()]
        if absent:
            missing.extend(absent)
            continue
        pairs.append({"problem_id": pid, "human_submission_id": sid,
                      "paths": {k: str(p.resolve()) for k, p in paths.items()},
                      "sha256": {k: sha256(p) for k, p in paths.items()}})
    if missing:
        raise ValueError("Required files missing; finish dataset extraction first: " + "; ".join(missing[:5]))
    return pairs


def comparison(pid, report, log_path):
    if report["test_scope"] != "original_native_only" or len(report["tests"]) != 1:
        raise ValueError(f"Refusing non-native-only report for {pid}")
    row = {"problem_id": pid, "log": str(log_path), "test_scope": "original_native_only"}
    if report["failures"] or len(report["per_test"]) != 1:
        return {**row, "status": "sample_validation_failed", "failures": report["failures"]}
    h, q = report["human_weighted_count"], report["llm_weighted_count"]
    return {**row, "status": "both_passed_sample", "human_weighted_count": h,
            "qwen_weighted_count": q,
            "instruction_reduction_vs_qwen_percent": 100 * (q - h) / q if q else None,
            "human_time_ms": report["human_sum_of_test_median_wall_ms"],
            "qwen_time_ms": report["llm_sum_of_test_median_wall_ms"],
            "qwen_over_human_time_ratio": report["llm_over_human_wall_ratio"],
            "human_time_reduction_vs_qwen_percent": report["human_wall_reduction_vs_llm_percent"]}


def summarize(rows, total, reference_scope="original_minimum_weighted_count_human_not_fastest_human"):
    passed = [r for r in rows if r["status"] == "both_passed_sample"]
    instruction_gaps = [r["instruction_reduction_vs_qwen_percent"] for r in passed
                        if r["instruction_reduction_vs_qwen_percent"] is not None]
    time_gaps = [r["human_time_reduction_vs_qwen_percent"] for r in passed
                 if r["human_time_reduction_vs_qwen_percent"] is not None]
    return {"selected": total, "attempted": len(rows), "remaining": total - len(rows),
            "statuses": dict(Counter(r["status"] for r in rows)),
            "both_passed_original_sample": len(passed),
            "human_measured_faster": sum(r["human_time_ms"] < r["qwen_time_ms"] for r in passed),
            "human_lower_weighted_count": sum(r["human_weighted_count"] < r["qwen_weighted_count"] for r in passed),
            "human_measured_better_both": sum(r["human_time_ms"] < r["qwen_time_ms"]
                                             and r["human_weighted_count"] < r["qwen_weighted_count"] for r in passed),
            "median_instruction_reduction_vs_qwen_percent": statistics.median(instruction_gaps) if instruction_gaps else None,
            "median_time_reduction_vs_qwen_percent": statistics.median(time_gaps) if time_gaps else None,
            "test_scope": "one_original_sample_per_problem",
            "reference_scope": reference_scope,
            "timing_scope": "descriptive_medians_not_paired_significance_confirmation",
            "cohort_scope": "sample_of_historically_passing_qwen14b_outputs_not_all_problems",
            "problems": rows}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--root", type=Path, default=Path(__file__).resolve().parent)
    parser.add_argument("--baseline", type=Path, default=Path("data/qwen14b_baseline"))
    parser.add_argument("--count", type=int, default=10)
    parser.add_argument("--all", action="store_true", help="Use all available pairs instead of --count")
    parser.add_argument("--human-reference", choices=["minimum-count", "jackal-fastest"], default="minimum-count")
    parser.add_argument("--seed", type=int, default=42)
    parser.add_argument("--repeats", type=int, default=25)
    parser.add_argument("--warmups", type=int, default=3)
    parser.add_argument("--cpu", type=int)
    parser.add_argument("--output", type=Path, help="New directory; defaults to data/nyu_reproduction/TIMESTAMP")
    args = parser.parse_args()
    if sys.platform != "linux":
        parser.error("Run inside your NYU Linux/GCC container")
    if args.count < 1 or args.repeats < 3 or args.warmups < 0:
        parser.error("Use positive count, at least 3 repeats and nonnegative warmups")
    root = args.root.resolve()
    baseline = (root / args.baseline).resolve()
    script = Path(__file__).resolve().with_name("benchmark_execution_time.py")
    if "--new-platform" not in script.read_text():
        parser.error("Upload the updated benchmark_execution_time.py with --new-platform support first")
    references = None
    reference_scope = "original_minimum_weighted_count_human_not_fastest_human"
    reference_path = root / "data/native_tradeoff_all_summary.json"
    if args.human_reference == "jackal-fastest":
        reference_scope = "fastest_observed_on_jackal_remeasured_on_nyu_not_fastest_on_nyu"
        historical = json.loads(reference_path.read_text())
        references = {}
        for entry in historical["problems"]:
            if entry.get("search_complete") and entry.get("fastest_human"):
                pid = entry["problem_id"]
                if pid in references:
                    parser.error(f"Duplicate reference: {pid}")
                references[pid] = entry["fastest_human"]
    pairs = eligible_pairs(root, baseline, references)
    count = len(pairs) if args.all else args.count
    if not count or count > len(pairs):
        parser.error(f"Only {len(pairs)} complete historically passing pairs are available")
    selected = sorted(random.Random(args.seed).sample(pairs, count), key=lambda r: r["problem_id"])
    allowed = os.sched_getaffinity(0)
    cpu = min(allowed) if args.cpu is None else args.cpu
    if cpu not in allowed:
        parser.error("Requested CPU is outside this job's allocation")
    output = (root / args.output).resolve() if args.output else root / "data/nyu_reproduction" / str(time.time_ns())
    output.mkdir(parents=True, exist_ok=False)
    (output / "logs").mkdir()
    metadata = {"host": platform.node(), "platform": platform.platform(), "cpu": cpu,
                "cpu_model_info": Path("/proc/cpuinfo").read_text() if Path("/proc/cpuinfo").exists() else None,
                "compiler": subprocess.run(["g++", "--version"], capture_output=True, text=True, check=True).stdout.splitlines()[0],
                "python": sys.version, "count": count, "seed": args.seed,
                "reference_scope": reference_scope,
                "reference_manifest_sha256": sha256(reference_path) if references is not None else None,
                "repeats": args.repeats, "warmups": args.warmups, "eligible_pairs": len(pairs),
                "selection": selected, "script_sha256": sha256(Path(__file__)),
                "benchmark_sha256": sha256(script), "scorer_sha256": sha256(script.with_name("step1c_weighted_asm.py")),
                "baseline_metadata_sha256": sha256(baseline / "run_meta.json"),
                "index_sha256": sha256(root / "data/data_prep_index.jsonl")}
    save_json(output / "run_meta.json", metadata)
    rows = []
    print(f"Selected {len(selected)} of {len(pairs)} saved Qwen14B/human pairs; original samples only", flush=True)
    print(f"Human reference: {reference_scope}", flush=True)
    print(f"Output: {output}", flush=True)
    save_json(output / "summary.json", summarize(rows, len(selected), reference_scope))
    for number, pair in enumerate(selected, 1):
        pid = pair["problem_id"]
        directory = output / pid
        log = output / "logs" / (pid + ".log")
        command = [sys.executable, str(script), "--root", str(root), "--baseline", str(baseline),
                   "--problem", pid, "--new-platform", "--repeats", str(args.repeats),
                   "--warmups", str(args.warmups), "--seed", str(args.seed), "--cpu", str(cpu),
                   "--output", str(directory)]
        if references is not None:
            command.extend(["--human-submission", pair["human_submission_id"]])
        print(f"[{number}/{len(selected)}] {pid}: compiling and checking original sample...", flush=True)
        try:
            for key, path in pair["paths"].items():
                if sha256(Path(path)) != pair["sha256"][key]:
                    raise ValueError(f"Input changed after selection: {path}")
            with log.open("w") as handle:
                process = subprocess.run(command, stdout=handle, stderr=subprocess.STDOUT, timeout=1800)
            if process.returncode:
                row = {"problem_id": pid, "status": "benchmark_error", "exit_code": process.returncode, "log": str(log)}
            else:
                row = comparison(pid, json.loads((directory / "summary.json").read_text()), log)
        except (OSError, ValueError, KeyError, subprocess.SubprocessError) as exc:
            row = {"problem_id": pid, "status": "benchmark_error", "error": str(exc), "log": str(log)}
        row["human_submission_id"] = pair["human_submission_id"]
        rows.append(row)
        save_json(output / "summary.json", summarize(rows, len(selected), reference_scope))
        if row["status"] == "both_passed_sample":
            print(f"  Both passed | human {row['human_time_ms']:.3f} ms / Qwen {row['qwen_time_ms']:.3f} ms"
                  f" | weighted counts {row['human_weighted_count']:g} / {row['qwen_weighted_count']:g}", flush=True)
        else:
            print(f"  {row['status']}; see {log}", flush=True)
    report = summarize(rows, len(selected), reference_scope)
    print(f"Completed {len(rows)} attempts; both passed sample: {report['both_passed_original_sample']}", flush=True)
    print(f"Human measured faster: {report['human_measured_faster']}; lower count: {report['human_lower_weighted_count']}; both: {report['human_measured_better_both']}", flush=True)
    print("These are measured timing differences, not reliable-speedup classifications", flush=True)
    print(f"Saved: {output / 'summary.json'}", flush=True)


if __name__ == "__main__":
    try:
        main()
    except (OSError, ValueError, KeyError, subprocess.SubprocessError) as exc:
        sys.exit(f"ERROR: {exc}")
