#!/usr/bin/env python3
"""Benchmark the saved NYU 14B GRPO validation programs on original examples."""

import argparse
import math
import os
import platform
import random
import statistics
import subprocess
import tempfile
from collections import Counter
from itertools import combinations
from pathlib import Path

import step1c_weighted_asm as scorer
from grpo_diagnostic import compile_source, run_once
from grpo_reference_preflight import SCORER_SHA, inputs, load, safe_path, save, sha
from original_example_suite import load_suite, verified_cases

MODELS = ("base", "correctness", "full_reward")
HUMAN_RUNTIME_THRESHOLD = 1.025


def human_runtime_gate(interval):
    lo, hi = interval
    if hi <= HUMAN_RUNTIME_THRESHOLD:
        return "clears"
    if lo > HUMAN_RUNTIME_THRESHOLD:
        return "rejected"
    return "inconclusive_deadline_fallback"


def paired_wall_interval(case_blocks, left, right, seed):
    """Bootstrap paired rounds within each input and sum the input medians."""
    rng = random.Random(seed)
    observed = [sum(statistics.median(row[m]["wall_ms"] for row in blocks)
                    for blocks in case_blocks) for m in (left, right)]
    ratios = []
    for _ in range(1000):
        totals = [0.0, 0.0]
        for blocks in case_blocks:
            sample = rng.choices(blocks, k=len(blocks))
            for i, method in enumerate((left, right)):
                totals[i] += statistics.median(row[method]["wall_ms"] for row in sample)
        ratios.append(totals[1] / totals[0])
    ratios.sort()
    return observed[1] / observed[0], [ratios[24], ratios[974]]


def benchmark_problem(binaries, cases, case_root, work, problem, warmups, repeats, seed):
    timeout = float(problem["time_limit"]) / 1000
    memory = max(64, math.ceil(float(problem.get("memory_limit", 262144)) / 1024))
    rng = random.Random(seed)
    failures, measurements = {}, []
    for case in cases:
        blocks = []
        for repeat in range(-warmups, repeats):
            order = [m for m in binaries if m not in failures]
            rng.shuffle(order)
            block = {}
            for method in order:
                row = run_once(binaries[method], case, case_root, work, timeout, memory)
                if row["status"] == "sample_pass":
                    block[method] = row
                else:
                    failures[method] = {"example": case["number"], "repeat": repeat, **row}
            if repeat >= 0:
                blocks.append({"order": order, "timings": block})
        measurements.append({"example": case["number"], "input_sha256": case["input_sha256"],
                             "output_sha256": case["output_sha256"], "blocks": blocks})
    surviving = set(binaries) - failures.keys()
    blocks = [[row["timings"] for row in case["blocks"]] for case in measurements]
    methods = {}
    for method in sorted(surviving):
        methods[method] = {metric: sum(statistics.median(row[method][metric] for row in case) for case in blocks)
                           for metric in ("wall_ms", "child_cpu_ms")}
    return measurements, failures, blocks, methods


def load_passes(run, validation_ids, suite_hash):
    passing, folders = {}, {}
    for arm in MODELS[1:]:
        comparison = run / "comparisons" / ("base-vs-" + arm.replace("_", "-"))
        report = load(comparison / "evaluation/comparison_summary.json")
        if report["example_suite_sha256"] != suite_hash:
            raise ValueError("Saved validation used a different example suite")
        for role, name in (("base", "base"), ("trained", arm)):
            rows = {row["problem_id"]: row for row in report["results"] if row["method"] == role}
            if set(rows) != validation_ids:
                raise ValueError(f"Saved validation coverage differs: {role}, {comparison}")
            selected = {pid: row["weighted_instruction_count"] for pid, row in rows.items()
                        if row["status"] == "sample_pass"}
            folder = (comparison / role).resolve()
            if name in passing and (passing[name] != selected or folders[name] != folder):
                raise ValueError("Saved base passes or sources differ across comparisons")
            passing[name], folders[name] = selected, folder
    return passing, folders


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ("run", "dataset-root", "example-suite", "output"):
        parser.add_argument("--" + name, type=Path, required=True)
    parser.add_argument("--warmups", type=int, default=3)
    parser.add_argument("--repeats", type=int, default=25)
    parser.add_argument("--seed", type=int, default=42)
    parser.add_argument("--split", choices=["validation", "evaluation"], default="validation")
    args = parser.parse_args()
    if args.warmups < 0 or args.repeats < 3:
        parser.error("Use nonnegative warm-ups and at least three repeats")

    root, suite_path = args.dataset_root.resolve(), args.example_suite.resolve()
    index, humans, _, metadata, audit = inputs(root, 1, 42)
    suite = load_suite(suite_path, audit)
    suite_hash = sha(suite_path)
    compiler = subprocess.check_output(["g++", "--version"], text=True).splitlines()[0]
    target = subprocess.check_output(["g++", "-dumpmachine"], text=True).strip()
    if (compiler, target) != (metadata["compiler"]["version"], metadata["compiler"]["target"]):
        raise ValueError("Use the audited NYU host compiler")
    if sha(Path(scorer.__file__)) != SCORER_SHA:
        raise ValueError("Assembly scorer checksum mismatch")
    weights = metadata["assembly"]["weights"]
    validation_ids = set(load(audit / "split_manifest.json")[args.split]["problems"])
    passing, folders = load_passes(args.run, validation_ids, suite_hash)
    selected = sorted(set().union(*passing.values()))
    cpu = min(os.sched_getaffinity(0))
    os.sched_setaffinity(0, {cpu})
    args.output.mkdir(parents=True, exist_ok=False)
    summary = {"source_run": str(args.run.resolve()), "suite_sha256": suite_hash,
               "node": platform.node(), "cpu": cpu, "compiler": compiler, "target": target,
               "flags": scorer.FLAGS, "weights": weights, "seed": args.seed,
               "warmups": args.warmups, "repeats": args.repeats,
               "human_runtime_threshold": HUMAN_RUNTIME_THRESHOLD,
               "split": args.split, "split_size": len(validation_ids), "problems": {},
               "original_example_passes": {m: len(rows) for m, rows in passing.items()}}
    if args.split == "validation":
        summary["validation_size"] = len(validation_ids)
    for n, pid in enumerate(selected, 1):
        cases = verified_cases(suite_path.parent, suite["problems"][pid])
        sources = {}
        for method in MODELS:
            if pid in passing[method]:
                folder = folders[method] / pid
                sources[method] = (folder / "solution.cpp", load(folder / "generation.json")["source_sha256"],
                                   passing[method][pid])
        human = humans[pid]
        source = safe_path(root, f"Project_CodeNet/data/{pid}/C++/{human['submission_id']}.cpp")
        sources["human"] = (source, human["source_hash"], float(human["weighted_instruction_count"]))
        with tempfile.TemporaryDirectory(prefix="grpo-runtime-") as temporary:
            work = Path(temporary)
            binaries = {}
            for method, (source, expected_hash, expected_count) in sources.items():
                if sha(source) != expected_hash:
                    raise ValueError(f"Saved source changed: {pid}/{method}")
                binary, score = compile_source(source, work, method, weights)
                if binary is None or score["weighted_instruction_count"] != expected_count:
                    raise ValueError(f"Saved weighted count did not reproduce: {pid}/{method}: {score}")
                binaries[method] = binary
            control = next(iter(binaries))
            binaries["same_binary_control"] = binaries[control]
            raw, failures, blocks, methods = benchmark_problem(
                binaries, cases, suite_path.parent, work, index[pid], args.warmups, args.repeats, args.seed + n)
        comparisons = {}
        pairs = list(combinations([m for m in ("human", *MODELS) if m in methods], 2))
        if control in methods and "same_binary_control" in methods:
            pairs.append((control, "same_binary_control"))
        for left, right in pairs:
            ratio, ci = paired_wall_interval(blocks, left, right, args.seed + n)
            comparisons[f"{left}_vs_{right}"] = {
                "wall_ratio_right_over_left": ratio, "paired_interval_95": ci,
                "timing_direction": "right_faster" if ci[1] < 1 else "right_slower" if ci[0] > 1 else "inconclusive",
            }
            if right != "same_binary_control":
                comparisons[f"{left}_vs_{right}"]["weighted_count_reduction_percent"] = (
                    100 * (sources[left][2] - sources[right][2]) / sources[left][2])
                if left == "human":
                    comparisons[f"{left}_vs_{right}"]["human_runtime_gate"] = human_runtime_gate(ci)
        save(args.output / f"{pid}.json", {"source_hashes": {m: v[1] for m, v in sources.items()},
                                         "same_binary_as": control, "measurements": raw})
        summary["problems"][pid] = {"weighted_counts": {m: v[2] for m, v in sources.items()},
                                     "suite_median_sums_ms": methods, "timing_failures": failures,
                                     "comparisons": comparisons}
        print(f"[{n}/{len(selected)}] {pid}: timed {len(methods)} programs including the control when available", flush=True)

    across_pairs = {}
    controls = []
    for row in summary["problems"].values():
        for pair, stats in row["comparisons"].items():
            if pair.endswith("_vs_same_binary_control"):
                controls.append(stats)
            else:
                across_pairs.setdefault(pair, []).append(stats)
    summary["comparisons"] = {
        pair: {"problems": len(rows), "median_wall_ratio_right_over_left": statistics.median(
                r["wall_ratio_right_over_left"] for r in rows),
               "timing_directions": dict(Counter(r["timing_direction"] for r in rows)),
               "timing_directions_when_right_uses_fewer_instructions": dict(Counter(
                   r["timing_direction"] for r in rows if r["weighted_count_reduction_percent"] > 0))}
        for pair, rows in across_pairs.items()
    }
    summary["same_binary_control"] = {
        "problems": len(controls), "median_absolute_ratio_deviation_percent": statistics.median(
            100 * abs(r["wall_ratio_right_over_left"] - 1) for r in controls) if controls else None,
        "intervals_excluding_one": sum(r["timing_direction"] != "inconclusive" for r in controls),
    }
    for pair, rows in across_pairs.items():
        if pair.startswith("human_vs_"):
            summary["comparisons"][pair]["human_runtime_gate_counts"] = dict(Counter(
                row["human_runtime_gate"] for row in rows))
    save(args.output / "summary.json", summary)
    print("Same-binary controls:", summary["same_binary_control"])
    for pair, statistics_by_pair in summary["comparisons"].items():
        print(pair, statistics_by_pair)
    print(f"Saved {args.output / 'summary.json'}")


if __name__ == "__main__":
    main()
