#!/usr/bin/env python3
"""Time a test-passing LLM solution against its same-problem human baseline.

Standard library only. Use --new-platform for a fresh Linux/GCC measurement
on another machine; the default requires the original compiler. No GPU is used.
By default select the available passing problem with the largest native input,
and benchmark only its original public test (not generated fuzzed inputs).
"""

import argparse
import csv
import hashlib
import json
import math
import os
import platform
import random
import resource
import statistics
import subprocess
import sys
import tempfile
import time
from pathlib import Path

from step1c_weighted_asm import score_assembly

FLAGS = ["-std=c++17", "-O3", "-fno-asynchronous-unwind-tables"]


def validate_toolchain(meta, compiler, target, new_platform=False):
    if FLAGS != meta["flags"]:
        raise ValueError("Compiler flags differ from the baseline; use an explicitly versioned protocol")
    if not target.startswith("x86_64-"):
        raise ValueError("The current assembly scoring protocol requires an x86_64 target")
    if not new_platform and (compiler != meta["compiler"] or target != meta["target"]):
        raise ValueError("Compiler version or target differs from the original baseline; "
                         "use --new-platform to record a separate fresh measurement")


class RunFailure(ValueError):
    def __init__(self, status, message, actual=None):
        super().__init__(message)
        self.status = status
        self.actual = actual


def sha256(path):
    value = hashlib.sha256()
    with path.open("rb") as handle:
        for block in iter(lambda: handle.read(1024 * 1024), b""):
            value.update(block)
    return value.hexdigest()


def normalized(data):
    text = data.decode(errors="replace")
    return "\n".join(line.rstrip() for line in text.strip().splitlines())


def select_problem(root, baseline, index, requested):
    candidates = []
    for path in sorted((baseline / "problems").glob("*/result.json")):
        result = json.loads(path.read_text())
        pid = result["problem_id"]
        if result["status"] != "correct" or requested and pid != requested:
            continue
        if pid not in index or not index[pid]["public_tests"]:
            continue
        sid = result["human_best_submission_id"]
        human = root / "Project_CodeNet/data" / pid / "C++" / (sid + ".cpp")
        llm = path.with_name("solution.cpp")
        native = root / index[pid]["public_tests"][0]["input_path"]
        if human.is_file() and llm.is_file() and native.is_file():
            candidates.append((native.stat().st_size, pid, result, human, llm))
    if not candidates:
        raise ValueError("No matching passing problem with both source files and a native input. Check --problem and --baseline.")
    return max(candidates, key=lambda row: (row[0], row[1]))[1:]


def run_once(executable, input_path, expected, directory, timeout, memory_mb):
    def limits():
        resource.setrlimit(resource.RLIMIT_CPU, (math.ceil(timeout), math.ceil(timeout) + 1))
        resource.setrlimit(resource.RLIMIT_AS, (memory_mb * 1024**2,) * 2)
        resource.setrlimit(resource.RLIMIT_CORE, (0, 0))

    # Child CPU excludes parent Python work; wall time includes process startup,
    # input/output, and scheduling, not just the solution's algorithm.
    with input_path.open("rb") as stdin:
        before = resource.getrusage(resource.RUSAGE_CHILDREN)
        started = time.perf_counter_ns()
        try:
            process = subprocess.run([str(executable)], stdin=stdin, stdout=subprocess.PIPE,
                                     stderr=subprocess.PIPE, cwd=directory, timeout=timeout,
                                     preexec_fn=limits)
        except subprocess.TimeoutExpired as exc:
            raise RunFailure("timeout", f"Timed out: {executable.name} on {input_path}") from exc
        wall_ms = (time.perf_counter_ns() - started) / 1_000_000
        after = resource.getrusage(resource.RUSAGE_CHILDREN)
    cpu_ms = 1000 * ((after.ru_utime - before.ru_utime) + (after.ru_stime - before.ru_stime))
    if process.returncode != 0:
        raise RunFailure("runtime_error", f"{executable.name} exited {process.returncode}: {process.stderr.decode(errors='replace')[-1000:]}")
    if normalized(process.stdout) != expected:
        raise RunFailure("wrong_answer", f"Output mismatch: {executable.name} on {input_path}; no valid timing comparison",
                         normalized(process.stdout)[:1000])
    return {"wall_ms": wall_ms, "child_cpu_ms": cpu_ms}


def summarize_measurements(measurements, test_count):
    summaries = []
    for test_id in range(test_count):
        if not all(any(r["test_id"] == test_id and r["solution"] == name for r in measurements) for name in ("human", "llm")):
            continue
        entry = {"test_id": test_id}
        for name in ("human", "llm"):
            subset = [r for r in measurements if r["test_id"] == test_id and r["solution"] == name]
            for metric in ("wall_ms", "child_cpu_ms"):
                values = [r[metric] for r in subset]
                median = statistics.median(values)
                entry[f"{name}_median_{metric}"] = median
                entry[f"{name}_mad_{metric}"] = statistics.median(abs(v - median) for v in values)
        entry["llm_over_human_wall_ratio"] = entry["llm_median_wall_ms"] / entry["human_median_wall_ms"] if entry["human_median_wall_ms"] else None
        entry["llm_over_human_child_cpu_ratio"] = entry["llm_median_child_cpu_ms"] / entry["human_median_child_cpu_ms"] if entry["human_median_child_cpu_ms"] else None
        summaries.append(entry)
    total_human = sum(r["human_median_wall_ms"] for r in summaries)
    total_llm = sum(r["llm_median_wall_ms"] for r in summaries)
    return {"per_test": summaries, "human_sum_of_test_median_wall_ms": total_human,
            "llm_sum_of_test_median_wall_ms": total_llm,
            "llm_over_human_wall_ratio": total_llm / total_human if total_human else None,
            "human_wall_reduction_vs_llm_percent": 100 * (total_llm - total_human) / total_llm if total_llm else None,
            "very_short_child_cpu_runs": any(r["child_cpu_ms"] < 1 for r in measurements)}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--root", type=Path, default=Path(__file__).resolve().parent)
    parser.add_argument("--baseline", type=Path, default=Path("data/qwen14b_baseline"))
    parser.add_argument("--problem", help="Optional specific passing problem ID, e.g. p00101")
    parser.add_argument("--human-submission", help="Explicit human reference submission; requires --problem")
    parser.add_argument("--repeats", type=int, default=25)
    parser.add_argument("--warmups", type=int, default=3)
    parser.add_argument("--all-tests", action="store_true", help="Also time generated public/private tests; default native input only")
    parser.add_argument("--generated-valid", action="store_true", help="Add independently validated size/edge cases for p02089 or p02314")
    parser.add_argument("--cpu", type=int, help="CPU core; default first core allowed by your job allocation")
    parser.add_argument("--seed", type=int, default=42)
    parser.add_argument("--output", type=Path, help="New report directory; default data/runtime_benchmarks/PROBLEM_TIMESTAMP")
    parser.add_argument("--new-platform", action="store_true",
                        help="Record a separate measurement using this Linux/GCC toolchain; recompute both assembly scores")
    args = parser.parse_args()
    if args.repeats < 3 or args.warmups < 0:
        parser.error("Use at least 3 repeats and a nonnegative warmup count")
    if args.generated_valid and (args.all_tests or args.problem not in {"p02089", "p02314"}):
        parser.error("Use --generated-valid with --problem p02089 or p02314, without --all-tests")
    if sys.platform != "linux":
        parser.error("Run on a Linux/GCC compute node")
    root = args.root.resolve()
    baseline = (root / args.baseline).resolve()
    meta = json.loads((baseline / "run_meta.json").read_text())
    index_path = root / "data/data_prep_index.jsonl"
    if sha256(index_path) != meta["index_sha256"]:
        parser.error("Problem index changed since the original evaluation")
    with index_path.open() as handle:
        index = {row["problem_id"]: row for row in map(json.loads, filter(str.strip, handle))}
    pid, original, human_source, llm_source = select_problem(root, baseline, index, args.problem)
    human_id = original["human_best_submission_id"]
    if args.human_submission:
        if not args.problem or not args.human_submission.startswith("s") or not args.human_submission[1:].isdigit():
            parser.error("Use --human-submission sDIGITS with --problem")
        human_id = args.human_submission
        human_source = root / "Project_CodeNet/data" / pid / "C++" / (human_id + ".cpp")
        if not human_source.is_file():
            parser.error(f"Missing human reference: {human_source}")
    row = index[pid]
    tests = row["public_tests"] + row["private_tests"] if args.all_tests else row["public_tests"][:1]
    compiler = subprocess.run(["g++", "--version"], capture_output=True, text=True, timeout=10, check=True).stdout.splitlines()[0]
    target = subprocess.run(["g++", "-dumpmachine"], capture_output=True, text=True, timeout=10, check=True).stdout.strip()
    validate_toolchain(meta, compiler, target, args.new_platform)
    weights = meta["weights"]
    if any(key not in weights for key in ("default", "multiply", "divide")) or any(
            not isinstance(v, (int, float)) or not math.isfinite(v) or v <= 0 for v in weights.values()):
        parser.error("Baseline weights must be finite, positive and include default/multiply/divide")
    allowed = os.sched_getaffinity(0)
    cpu = args.cpu if args.cpu is not None else min(allowed)
    if cpu not in allowed:
        parser.error(f"CPU {cpu} is not in the job's allowed affinity set")
    output = (root / args.output).resolve() if args.output else root / "data/runtime_benchmarks" / f"{pid}_{time.time_ns()}"
    output.mkdir(parents=True, exist_ok=False)
    if args.generated_valid:
        from valid_benchmark_inputs import generate_cases
        tests = tests + generate_cases(pid, output / "inputs", args.seed)
    expected = []
    test_info = []
    for number, test in enumerate(tests):
        inp, out = root / test["input_path"], root / test["output_path"]
        expected.append(normalized(out.read_bytes()))
        test_info.append({**test, "test_id": number,
                          "input_bytes": inp.stat().st_size, "input_sha256": sha256(inp), "output_sha256": sha256(out)})
    (output / "cases.json").write_text(json.dumps(test_info, indent=2) + "\n")
    measurements = []
    failures = []
    timeout = min(max(float(row.get("time_limit", 2000)) / 1000 * 2, 2), 15)
    memory_mb = max(64, math.ceil(float(row.get("memory_limit", 262144)) / 1024))
    print(f"Problem: {pid}; human submission: {human_id}; CPU: {cpu}", flush=True)
    print(f"Tests: {len(tests)}; warmups: {args.warmups}; repeats: {args.repeats}; no GPU required", flush=True)
    print(f"Compiler: {compiler}; mode: {'new platform measurement' if args.new_platform else 'original toolchain'}", flush=True)
    rng = random.Random(args.seed)
    assembly_scores = {}
    with tempfile.TemporaryDirectory() as temporary:
        work = Path(temporary)
        binaries = {}
        for name, source in (("human", human_source), ("llm", llm_source)):
            assembly, binary = work / f"{name}.s", work / name
            for command in (["g++", *FLAGS, "-S", str(source), "-o", str(assembly)],
                            ["g++", str(assembly), "-o", str(binary)]):
                result = subprocess.run(command, capture_output=True, text=True, timeout=60)
                if result.returncode:
                    raise ValueError(f"{name} compilation failed: {result.stderr[-3000:]}")
            binaries[name] = binary
            count, weighted, _ = score_assembly(assembly.read_text(), weights)
            assembly_scores[name] = {"instruction_count": count, "weighted_instruction_count": weighted}
        os.sched_setaffinity(0, {cpu})
        try:
            for test_id, test in enumerate(tests):
                inp = root / test["input_path"]
                label = test.get("label", "native" if not args.all_tests else f"available_{test_id}")
                # Establish correctness for both before collecting timing data.
                invalid = False
                for name in ("human", "llm"):
                    try:
                        run_once(binaries[name], inp, expected[test_id], work, timeout, memory_mb)
                    except RunFailure as exc:
                        failures.append({"test_id": test_id, "label": label, "solution": name,
                                         "status": exc.status, "stage": "validation", "error": str(exc),
                                         "actual_output": exc.actual, "expected_output": expected[test_id][:1000]})
                        invalid = True
                if invalid:
                    print(f"Test {test_id + 1}/{len(tests)} {label}: validation failed; no timing ratio", flush=True)
                    continue
                try:
                    for _ in range(args.warmups):
                        for name in ("human", "llm"):
                            run_once(binaries[name], inp, expected[test_id], work, timeout, memory_mb)
                    for repeat in range(args.repeats):
                        names = ["human", "llm"]
                        rng.shuffle(names)
                        for order, name in enumerate(names):
                            timing = run_once(binaries[name], inp, expected[test_id], work, timeout, memory_mb)
                            measurements.append({"test_id": test_id, "repeat": repeat + 1, "order": order + 1,
                                                 "solution": name, **timing})
                except RunFailure as exc:
                    failures.append({"test_id": test_id, "label": label, "solution": name,
                                     "status": exc.status, "stage": "warmup_or_measurement", "error": str(exc),
                                     "actual_output": exc.actual, "expected_output": expected[test_id][:1000]})
                    measurements = [r for r in measurements if r["test_id"] != test_id]
                    print(f"Test {test_id + 1}/{len(tests)} {label}: failed; no timing ratio", flush=True)
                    continue
                print(f"Timed test {test_id + 1}/{len(tests)} {label}; both outputs verified", flush=True)
        finally:
            os.sched_setaffinity(0, allowed)
    fields = ["test_id", "repeat", "order", "solution", "wall_ms", "child_cpu_ms"]
    with (output / "measurements.csv").open("w", newline="") as handle:
        writer = csv.DictWriter(handle, fieldnames=fields)
        writer.writeheader()
        writer.writerows(measurements)
    summary = {"problem_id": pid, "human_best_submission_id": human_id,
               "human_best_definition": "explicit reference supplied by caller; not a fastest-human search on this platform" if args.human_submission else "selected by minimum weighted count in the original Jackal audit; not necessarily minimum-count or fastest on this platform",
               "human_source": str(human_source), "llm_source": str(llm_source),
               "human_source_sha256": sha256(human_source), "llm_source_sha256": sha256(llm_source),
               "human_weighted_count": assembly_scores["human"]["weighted_instruction_count"],
               "llm_weighted_count": assembly_scores["llm"]["weighted_instruction_count"],
               "assembly_scores": assembly_scores, "weights": weights,
               "historical_jackal_counts": {"human": None if args.human_submission else original["human_best_weighted_count"],
                                            "llm": original["weighted_instruction_count"]},
               "measurement_mode": "new_platform_rerun" if args.new_platform else "original_toolchain",
               "historical_jackal_toolchain": {k: meta[k] for k in ("compiler", "target", "flags")},
               "protocol_sha256": sha256(Path(__file__)),
               "scorer_sha256": sha256(Path(__file__).with_name("step1c_weighted_asm.py")),
               "baseline_model": meta.get("base"), "baseline_precision": meta.get("precision"),
               "compiler": compiler, "target": target, "flags": FLAGS,
               "cpu_affinity": cpu, "host": platform.node(), "platform": platform.platform(),
               "repeats": args.repeats, "warmups": args.warmups, "seed": args.seed,
               "test_scope": "native_plus_valid_generated" if args.generated_valid else "all_available" if args.all_tests else "original_native_only",
               "failures": failures, "tests": test_info,
               "valid_generator_sha256": sha256(Path(__file__).with_name("valid_benchmark_inputs.py")) if args.generated_valid else None,
               **summarize_measurements(measurements, len(tests))}
    (output / "summary.json").write_text(json.dumps(summary, indent=2) + "\n")
    print(f"Fresh weighted counts: human={summary['human_weighted_count']:g}; Qwen={summary['llm_weighted_count']:g}", flush=True)
    for entry in summary["per_test"]:
        info = test_info[entry["test_id"]]
        print(f"Test {entry['test_id'] + 1} {info.get('label', 'native')}: human median wall {entry['human_median_wall_ms']:.3f} ms; "
              f"LLM {entry['llm_median_wall_ms']:.3f} ms", flush=True)
        print(f"  Child CPU: human {entry['human_median_child_cpu_ms']:.3f} ms; "
              f"LLM {entry['llm_median_child_cpu_ms']:.3f} ms", flush=True)
        print(f"  LLM/human wall-time ratio: {entry['llm_over_human_wall_ratio']:.3f}x", flush=True)
    if summary["llm_over_human_wall_ratio"] is not None:
        print(f"LLM/human wall-time ratio on passing cases: {summary['llm_over_human_wall_ratio']:.3f}x (>1 means human faster)", flush=True)
    for failure in failures:
        print(f"FAIL {failure['label']}: {failure['solution']} {failure['status']}; "
              f"expected={failure['expected_output']!r}, actual={failure['actual_output']!r}", flush=True)
    if summary["very_short_child_cpu_runs"]:
        print("Short execution: startup and timing noise may dominate. Avoid interpreting small differences as algorithm speedups.", flush=True)
    print(f"Saved measurements.csv and summary.json to {output}", flush=True)


if __name__ == "__main__":
    try:
        main()
    except (OSError, ValueError, KeyError, subprocess.SubprocessError) as exc:
        sys.exit(f"ERROR: {exc}")
