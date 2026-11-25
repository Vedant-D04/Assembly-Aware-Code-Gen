#!/usr/bin/env python3
"""Adapt and benchmark saved Qwen 1.5B results on the original Linux/GCC host.

The default comparison is standard, assembly-aware and iterative prompting.
Additional saved-result directories can be registered with --extra-method
NAME=PATH and selected with --methods. They must use the prompting result and
metadata schema, including selected_problem_ids, selected_count, human-reference
fields, original-sample results and the same split-wide test fingerprint.

Only original samples are timed. Separate human-relative measurements are
not paired comparisons between methods. Small inputs and process startup can
dominate timings; the human reference minimizes static score, not runtime.
Reports, logs and raw measurements are saved under --output. Resume preserves
recorded failures rather than silently retrying them. Use a new output directory
for an independent rerun or to retry failed benchmarks.
"""

import argparse
import csv
import fcntl
import json
import math
import os
import platform
import random
import re
import shlex
import shutil
import statistics
import subprocess
import sys
import tempfile
from pathlib import Path

import benchmark_execution_time as benchmark
import step2_qwen15b_baseline as baseline
import step2_qwen15b_prompting as prompting
import step3_qwen15b_iterative as iterative


METHODS = ("standard", "assembly_aware", "iterative")
# Step 5 imports the historical report keys; audited runs use the keys below.
METADATA_KEYS = (
    "split", "index_sha256", "tests_sha256", "human_summary_sha256",
    "human_meta_sha256", "compiler", "target", "flags", "weights",
)
AUDITED_METADATA_KEYS = (
    "split", *benchmark.AUDIT_FINGERPRINTS, "compiler", "target", "flags", "weights",
)
REPORT_FIELDS = (
    "problem_id", "method", "weighted_instruction_count",
    "human_best_submission_id", "human_weighted_count",
    "median_wall_ms", "median_cpu_ms", "wall_mad_ms", "cpu_mad_ms",
    "human_median_wall_ms", "human_median_cpu_ms", "human_wall_mad_ms", "human_cpu_mad_ms",
    "llm_over_human_wall_ratio", "llm_over_human_cpu_ratio",
    "status", "failure_reason", "input_sha256", "output_sha256",
    "benchmark_dir", "test_scope", "compiler", "target", "flags", "cpu", "warmups", "repeats", "seed",
)


def read_json(path):
    with path.open() as handle:
        return json.load(handle)


def finite_number(value):
    return isinstance(value, (int, float)) and not isinstance(value, bool) and math.isfinite(value)


def full_correct(result, row):
    total = len(row["public_tests"]) + len(row["private_tests"])
    return (total > 0 and result.get("status") == "correct"
            and type(result.get("tests_total")) is int and type(result.get("tests_passed")) is int
            and result.get("tests_total") == total
            and result.get("tests_passed") == total)


def validate_reference(root, result, human, pid):
    return benchmark.validate_audited_reference(root, pid, result, human)


def validate_score(result, pid):
    score = result.get("weighted_instruction_count")
    if not finite_number(score) or score < 0:
        raise ValueError(f"{pid}: missing or invalid weighted instruction count")


def load_saved_experiment(directory, problems, humans, root, eligible):
    """Load a prompting-schema experiment, retaining exclusions and fingerprints."""
    meta_path = directory / "run_meta.json"
    meta = read_json(meta_path)
    ids = meta.get("selected_problem_ids")
    if (not isinstance(ids, list) or not ids or ids != sorted(set(ids))
            or meta.get("selected_count") != len(ids)):
        raise ValueError(f"{directory}: invalid selected_problem_ids or selected_count")
    entries, fingerprints = {}, {"run_meta.json": benchmark.sha256(meta_path)}
    for pid in ids:
        if pid not in problems or pid not in humans or pid not in eligible:
            raise ValueError(f"{directory}: invalid selected problem {pid}")
        folder = directory / "problems" / pid
        path, source = folder / "result.json", folder / "solution.cpp"
        if not path.is_file():
            entries[pid] = {"eligible": False, "reason": "missing result"}
            continue
        result = read_json(path)
        fingerprints[str(path)] = benchmark.sha256(path)
        if source.is_file():
            fingerprints[str(source)] = benchmark.sha256(source)
        if result.get("problem_id") != pid:
            raise ValueError(f"{path}: problem ID mismatch")
        validate_reference(root, result, humans[pid], pid)
        if not full_correct(result, problems[pid]):
            entries[pid] = {"eligible": False, "reason": f"not original-sample correct: {result.get('status')}"}
            continue
        if not source.is_file():
            raise ValueError(f"{pid}: correct result has no source: {source}")
        validate_score(result, pid)
        entries[pid] = {"eligible": True, "result": result, "source": source}
    return {"directory": directory, "meta": meta, "entries": entries, "fingerprints": fingerprints}


def load_iterative_experiment(directory, standard, problems, humans, root):
    """Validate step3 final artifacts and construct benchmark-compatible records."""
    meta_path = directory / "run_meta.json"
    meta = read_json(meta_path)
    std_dir = standard["directory"]
    if meta.get("baseline_metadata_sha256") != benchmark.sha256(std_dir / "run_meta.json"):
        raise ValueError("Iterative baseline metadata hash mismatch")
    ids = meta.get("selected_problem_ids")
    if (not isinstance(ids, list) or not ids or ids != sorted(set(ids))
            or meta.get("selected_count") != len(ids)
            or not set(ids).issubset(standard["meta"]["selected_problem_ids"])):
        raise ValueError("Iterative selected IDs are not a valid subset of the standard baseline")
    for key in AUDITED_METADATA_KEYS:
        if meta.get(key) != standard["meta"].get(key):
            raise ValueError(f"Iterative metadata mismatch: {key}")
    entries, fingerprints = {}, {"run_meta.json": benchmark.sha256(meta_path)}
    for pid in ids:
        std_folder = std_dir / "problems" / pid
        std_result = std_folder / "result.json"
        if (not std_result.is_file() or
                meta.get("baseline_result_sha256", {}).get(pid) != benchmark.sha256(std_result)):
            raise ValueError(f"{pid}: iterative baseline result hash mismatch")
        std_source = std_folder / "solution.cpp"
        expected_source = meta.get("baseline_source_sha256", {}).get(pid)
        if (benchmark.sha256(std_source) if std_source.is_file() else None) != expected_source:
            raise ValueError(f"{pid}: iterative baseline source hash mismatch")
        final = directory / "problems" / pid / "final"
        metrics_path, result_path = final / "final.json", final / "result.json"
        if not metrics_path.is_file() and not result_path.is_file():
            entries[pid] = {"eligible": False, "reason": "missing final evaluation"}
            continue
        if not metrics_path.is_file() or not result_path.is_file():
            raise ValueError(f"{pid}: incomplete final artifacts")
        metrics = iterative.load_completed_final(final)
        result = read_json(result_path)
        source = final / "solution.cpp"
        fingerprints[str(metrics_path)] = benchmark.sha256(metrics_path)
        fingerprints[str(result_path)] = benchmark.sha256(result_path)
        if source.is_file():
            fingerprints[str(source)] = benchmark.sha256(source)
        if (metrics.get("problem_id") != pid or metrics.get("split") != meta["split"]
                or result.get("evaluation_scope") != "full"
                or not all(key in metrics for key in ("final_full_evaluation_status",
                           "final_full_evaluation_tests_passed", "final_full_evaluation_tests_total",
                           "initial_original_sample_status", "best_original_sample_status",
                           "initial_original_sample_weighted_instruction_count",
                           "best_original_sample_weighted_instruction_count",
                           "original_sample_instruction_reduction_percent"))
                or metrics["final_full_evaluation_status"] != result.get("status")
                or metrics["final_full_evaluation_tests_passed"] != result.get("tests_passed")
                or metrics["final_full_evaluation_tests_total"] != result.get("tests_total")
                or not isinstance(result.get("status"), str) or not result["status"]
                or any(not isinstance(result.get(key), int) or isinstance(result[key], bool)
                       for key in ("tests_passed", "tests_total"))
                or not 0 <= result["tests_passed"] <= result["tests_total"] == 1
                or not isinstance(metrics["initial_original_sample_status"], str)
                or not isinstance(metrics["best_original_sample_status"], str)
                or not isinstance(metrics.get("selected_iteration"), int)
                or isinstance(metrics["selected_iteration"], bool) or metrics["selected_iteration"] < 0):
            raise ValueError(f"{pid}: inconsistent iterative final evaluation")
        original = read_json(std_result)
        validate_reference(root, original, humans[pid], pid)
        human_score = metrics.get("human_reference_weighted_instruction_count")
        if not finite_number(human_score) or human_score != original["human_best_weighted_count"]:
            raise ValueError(f"{pid}: iterative human weighted count mismatch")
        expected_path = f"problems/{pid}/final/solution.cpp"
        if source.is_file() and metrics.get("selected_source_path") != expected_path:
            raise ValueError(f"{pid}: unexpected selected source path")
        if not source.is_file() and metrics.get("selected_source_path") is not None:
            raise ValueError(f"{pid}: unexpected selected source path")
        if not full_correct(result, problems[pid]):
            entries[pid] = {"eligible": False, "reason": f"not original-sample correct: {result.get('status')}"}
            continue
        if not source.is_file() or metrics.get("selected_source_sha256") is None:
            raise ValueError(f"{pid}: correct final has no verified source")
        if metrics.get("selected_source_path") != expected_path:
            raise ValueError(f"{pid}: unexpected selected source path")
        validate_score(result, pid)
        best_score = metrics["best_original_sample_weighted_instruction_count"]
        if (metrics["best_original_sample_status"] != "correct" or not finite_number(best_score)
                or best_score != result["weighted_instruction_count"]):
            raise ValueError(f"{pid}: iterative best original-sample score mismatch")
        adapted = dict(result, problem_id=pid,
                       human_best_submission_id=original["human_best_submission_id"],
                       human_best_weighted_count=original["human_best_weighted_count"])
        entries[pid] = {
            "eligible": True, "result": adapted, "source": source,
            "provenance": {
                "iterative_final_json": str(metrics_path),
                "iterative_final_sha256": benchmark.sha256(metrics_path),
                "final_result": str(result_path),
                "final_result_sha256": benchmark.sha256(result_path),
                "final_source": str(source),
                "final_source_sha256": benchmark.sha256(source),
                "standard_result": str(std_result),
                "standard_result_sha256": benchmark.sha256(std_result),
                "selected_iteration": metrics["selected_iteration"],
            },
        }
    return {"directory": directory, "meta": meta, "entries": entries, "fingerprints": fingerprints}


def select_cohort(experiments, sample, seed):
    all_ids = sorted(set().union(*(set(e["entries"]) for e in experiments.values())))
    excluded = {}
    common = []
    for pid in all_ids:
        reasons = {name: exp["entries"].get(pid, {"reason": "not selected by method"}).get("reason")
                   for name, exp in experiments.items()
                   if not exp["entries"].get(pid, {}).get("eligible")}
        if reasons:
            excluded[pid] = reasons
        else:
            common.append(pid)
    if not common:
        raise ValueError("No problems are original-sample correct for every selected method")
    if sample is not None and (sample < 1 or sample > len(common)):
        raise ValueError(f"Sample size must be between 1 and {len(common)}")
    selected = sorted(random.Random(seed).sample(common, sample)) if sample is not None else common
    return common, selected, excluded


def benchmark_command(root, directory, pid, output, cpu, warmups, repeats, seed):
    return [sys.executable, str(root / "benchmark_execution_time.py"),
            "--root", str(root), "--baseline", str(directory), "--problem", pid,
            "--output", str(output), "--cpu", str(cpu), "--warmups", str(warmups),
            "--repeats", str(repeats), "--seed", str(seed)]


def write_json(path, value):
    baseline.atomic_json(path, value)


def write_adapter(destination, experiment):
    with tempfile.TemporaryDirectory(prefix=".adapter-", dir=destination.parent) as temporary:
        staging = Path(temporary) / "adapter"
        staging.mkdir()
        write_json(staging / "run_meta.json", experiment["meta"])
        for pid, entry in experiment["entries"].items():
            if not entry["eligible"]:
                continue
            folder = staging / "problems" / pid
            folder.mkdir(parents=True)
            shutil.copyfile(entry["source"], folder / "solution.cpp")
            write_json(folder / "result.json", entry["result"])
            write_json(folder / "provenance.json", entry["provenance"])
        staging.rename(destination)


def verify_adapter(destination, experiment):
    if read_json(destination / "run_meta.json") != experiment["meta"]:
        raise ValueError("Adapted metadata changed")
    for pid, entry in experiment["entries"].items():
        if not entry["eligible"]:
            continue
        folder = destination / "problems" / pid
        if (read_json(folder / "result.json") != entry["result"]
                or read_json(folder / "provenance.json") != entry["provenance"]
                or benchmark.sha256(folder / "solution.cpp") != benchmark.sha256(entry["source"])):
            raise ValueError(f"{pid}: adapted artifacts changed")


def check_resume(output, config, resume):
    if not output.exists():
        if resume:
            raise ValueError("Cannot resume: output directory does not exist")
        return
    if not resume:
        raise ValueError("Output directory already exists; use --resume or a new output")
    config_path = output / "config.json"
    if not config_path.is_file() or read_json(config_path) != config:
        raise ValueError("Resume configuration or input fingerprints changed")


def load_report_rows(output, selected, methods):
    report_path = output / "report.json"
    rows = read_json(report_path)["results"] if report_path.exists() else []
    completed = set()
    for row in rows:
        key = (row["problem_id"], row["method"])
        if key in completed or row["problem_id"] not in selected or row["method"] not in methods:
            raise ValueError("Invalid or duplicate resumed report entry")
        if row.get("status") not in {"success", "failed"}:
            raise ValueError("Invalid resumed benchmark status")
        completed.add(key)
        if row["status"] == "success":
            folder = Path(row["benchmark_dir"])
            if (benchmark.sha256(folder / "summary.json") != row["summary_sha256"]
                    or benchmark.sha256(folder / "measurements.csv") != row["measurements_sha256"]):
                raise ValueError(f"Saved benchmark artifacts changed: {folder}")
    return rows, completed


def next_attempt(parent):
    number = 1
    while (parent / f"attempt_{number:04d}").exists() or (parent / f"attempt_{number:04d}.log").exists():
        number += 1
    return parent / f"attempt_{number:04d}"


def run_benchmark(command, report_dir, expected):
    """Execute one existing benchmark and validate its saved result."""
    log_path = report_dir.parent / (report_dir.name + ".log")
    result = {"status": "failed", "failure_reason": None, "benchmark_dir": str(report_dir)}
    try:
        process = subprocess.run(command, capture_output=True, text=True)
    except (OSError, subprocess.SubprocessError) as exc:
        result["failure_reason"] = f"could not execute benchmark: {exc}"
        log_path.write_text(result["failure_reason"] + "\n")
        return result
    log_path.write_text(f"exit_code: {process.returncode}\nstdout:\n{process.stdout}\nstderr:\n{process.stderr}")
    if process.returncode:
        result["failure_reason"] = f"benchmark exited {process.returncode}: {process.stderr[-2000:]}"
        return result
    summary_path, measurements = report_dir / "summary.json", report_dir / "measurements.csv"
    if not summary_path.is_file() or not measurements.is_file():
        result["failure_reason"] = "benchmark did not produce summary.json and measurements.csv"
        return result
    try:
        summary = read_json(summary_path)
    except (OSError, json.JSONDecodeError) as exc:
        result["failure_reason"] = f"cannot read benchmark summary: {exc}"
        return result
    failures = summary.get("failures", [])
    tests, per_test = summary.get("tests", []), summary.get("per_test", [])
    if failures or len(tests) != 1 or len(per_test) != 1:
        result["failure_reason"] = json.dumps(failures) if failures else "missing or incomplete native timing"
        return result
    info, timing = tests[0], per_test[0]
    checks = {
        "problem_id": expected["problem_id"], "cpu_affinity": expected["cpu"],
        "warmups": expected["warmups"], "repeats": expected["repeats"],
        "seed": expected["seed"], "test_scope": "original_native_only",
        "human_best_submission_id": expected["human_best_submission_id"],
        "human_weighted_count": expected["human_weighted_count"],
        "llm_weighted_count": expected["weighted_instruction_count"],
        "human_source_sha256": expected["human_source_sha256"],
        "llm_source_sha256": expected["source_sha256"],
        "compiler": expected["compiler"], "target": expected["target"], "flags": expected["flags"],
    }
    if (any(summary.get(key) != value for key, value in checks.items())
            or info.get("input_sha256") != expected["input_sha256"]
            or info.get("output_sha256") != expected["output_sha256"]
            or timing.get("test_id") != 0):
        result["failure_reason"] = "benchmark summary does not match planned inputs or configuration"
        return result
    keys = ("llm_median_wall_ms", "llm_median_child_cpu_ms", "llm_mad_wall_ms",
            "llm_mad_child_cpu_ms", "human_median_wall_ms", "human_median_child_cpu_ms",
            "human_mad_wall_ms", "human_mad_child_cpu_ms",
            "llm_over_human_wall_ratio")
    cpu_ratio = timing.get("llm_over_human_child_cpu_ratio")
    if (any(not finite_number(timing.get(key)) for key in keys)
            or (cpu_ratio is not None and not finite_number(cpu_ratio))
            or (cpu_ratio is None and timing.get("human_median_child_cpu_ms") != 0)):
        result["failure_reason"] = "benchmark summary has missing or invalid timing metrics"
        return result
    with measurements.open(newline="") as handle:
        rows = list(csv.DictReader(handle))
    expected_pairs = {(str(i), name) for i in range(1, expected["repeats"] + 1)
                      for name in ("human", "llm")}
    if (len(rows) != len(expected_pairs)
            or {(r.get("repeat"), r.get("solution")) for r in rows} != expected_pairs
            or any(r.get("test_id") != "0" for r in rows)):
        result["failure_reason"] = "benchmark raw measurements are incomplete"
        return result
    result.update(
        status="success", median_wall_ms=timing["llm_median_wall_ms"],
        median_cpu_ms=timing["llm_median_child_cpu_ms"], wall_mad_ms=timing["llm_mad_wall_ms"],
        cpu_mad_ms=timing["llm_mad_child_cpu_ms"], human_median_wall_ms=timing["human_median_wall_ms"],
        human_median_cpu_ms=timing["human_median_child_cpu_ms"],
        human_wall_mad_ms=timing["human_mad_wall_ms"], human_cpu_mad_ms=timing["human_mad_child_cpu_ms"],
        llm_over_human_wall_ratio=timing["llm_over_human_wall_ratio"],
        llm_over_human_cpu_ratio=timing["llm_over_human_child_cpu_ratio"],
        summary_sha256=benchmark.sha256(summary_path), measurements_sha256=benchmark.sha256(measurements),
    )
    return result


def save_reports(output, config, rows):
    selected, methods = config["selected_problem_ids"], config["methods"]
    successes = {(row["problem_id"], row["method"]) for row in rows if row["status"] == "success"}
    common_success = [pid for pid in selected if all((pid, name) in successes for name in methods)]
    aggregates = {}
    for name in methods:
        subset = [r for r in rows if r["method"] == name and r["problem_id"] in common_success]
        aggregates[name] = {
            "problems": len(subset),
            "median_wall_ms": statistics.median(r["median_wall_ms"] for r in subset) if subset else None,
            "median_cpu_ms": statistics.median(r["median_cpu_ms"] for r in subset) if subset else None,
            "median_llm_over_human_wall_ratio": statistics.median(r["llm_over_human_wall_ratio"] for r in subset) if subset else None,
        }
    report = {
        "configuration": config, "results": rows, "common_successful_problem_ids": common_success,
        "common_successful_count": len(common_success), "aggregate_on_common_successful": aggregates,
        "limitations": [
            "Human reference minimizes weighted static assembly score; it is not necessarily fastest.",
            "Separate human-relative runs are not directly paired comparisons between methods.",
            "Original samples may be small or unrepresentative; process startup and scheduling can dominate.",
            "Original-sample correctness is not proof on all valid inputs.",
        ],
    }
    write_json(output / "report.json", report)
    with (output / "report.csv").open("w", newline="") as handle:
        writer = csv.DictWriter(handle, fieldnames=REPORT_FIELDS, extrasaction="ignore")
        writer.writeheader()
        writer.writerows(rows)


def parse_args():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--root", type=Path, default=Path(__file__).resolve().parent)
    parser.add_argument("--standard-dir", type=Path, default=Path("data/qwen15b_prompting/standard"))
    parser.add_argument("--assembly-aware-dir", type=Path, default=Path("data/qwen15b_prompting/assembly_aware"))
    parser.add_argument("--iterative-dir", type=Path, default=Path("data/qwen15b_iterative"))
    parser.add_argument("--extra-method", action="append", default=[], metavar="NAME=PATH",
                        help="Register a prompting-schema saved experiment; select it with --methods")
    parser.add_argument("--methods", nargs="+", default=list(METHODS),
                        help="Methods to compare; default: standard assembly_aware iterative")
    parser.add_argument("--output", type=Path, default=Path("data/qwen15b_runtime"))
    parser.add_argument("--sample", type=int, help="Number sampled from the common original-sample-passing cohort; default: all")
    parser.add_argument("--seed", type=int, default=42)
    parser.add_argument("--warmups", type=int, default=3)
    parser.add_argument("--repeats", type=int, default=25)
    parser.add_argument("--cpu", type=int, help="Allowed CPU core; default: first allowed core")
    parser.add_argument("--resume", action="store_true", help="Resume unchanged configuration; retain failures")
    parser.add_argument("--dry-run", action="store_true", help="Validate inputs and print commands without creating output")
    return parser.parse_args()


def run(args):
    if args.warmups < 0 or args.repeats < 3:
        raise ValueError("warmups must be nonnegative and repeats must be at least 3")
    if sys.platform != "linux":
        raise ValueError("Run on the original Linux/GCC server, including dry runs")
    root = args.root.resolve()
    dirs = {"standard": args.standard_dir, "assembly_aware": args.assembly_aware_dir,
            "iterative": args.iterative_dir}
    for item in args.extra_method:
        name, sep, path = item.partition("=")
        if not sep or not re.fullmatch(r"[a-z][a-z0-9_]*", name) or not path or name in dirs:
            raise ValueError(f"Invalid or duplicate extra method: {item}")
        dirs[name] = Path(path)
    if not args.methods or len(set(args.methods)) != len(args.methods) or any(m not in dirs for m in args.methods):
        raise ValueError("Methods must be unique registered method names")
    dirs = {name: (root / path).resolve() for name, path in dirs.items()}
    output = (root / args.output).resolve()
    required_dirs = {dirs[name] for name in args.methods}
    if "iterative" in args.methods:
        required_dirs.add(dirs["standard"])
    for directory in required_dirs:
        if output == directory or output in directory.parents or directory in output.parents:
            raise ValueError("Output and input experiment directories must be separate and non-nested")
    first = "standard" if "iterative" in args.methods else args.methods[0]
    first_meta = read_json(dirs[first] / "run_meta.json")
    split = first_meta.get("split")
    problems, humans, eligible, actual = benchmark.load_audited_dataset(root, first_meta)
    compiler = subprocess.run(["g++", "--version"], capture_output=True, text=True, timeout=10, check=True).stdout.splitlines()[0]
    target = subprocess.run(["g++", "-dumpmachine"], capture_output=True, text=True, timeout=10, check=True).stdout.strip()
    for key, value in {"compiler": compiler, "target": target, "flags": benchmark.FLAGS}.items():
        if first_meta.get(key) != value:
            raise ValueError(f"Compiler configuration mismatch: {key}")
    standard = load_saved_experiment(dirs["standard"], problems, humans, root, eligible) if "iterative" in args.methods else None
    if standard and standard["meta"].get("mode") != "standard":
        raise ValueError("Iterative baseline must use standard prompting mode")
    experiments = {}
    for name in args.methods:
        benchmark.validate_audit_fingerprints(read_json(dirs[name] / "run_meta.json"), actual)
        exp = (load_iterative_experiment(dirs[name], standard, problems, humans, root)
               if name == "iterative" else load_saved_experiment(dirs[name], problems, humans, root, eligible))
        for key in AUDITED_METADATA_KEYS:
            if exp["meta"].get(key) != first_meta.get(key):
                raise ValueError(f"{name}: metadata mismatch: {key}")
        if name in ("standard", "assembly_aware") and exp["meta"].get("mode") != name:
            raise ValueError(f"{name}: incorrect prompting mode")
        experiments[name] = exp
    common, selected, excluded = select_cohort(experiments, args.sample, args.seed)
    allowed = os.sched_getaffinity(0)
    cpu = min(allowed) if args.cpu is None else args.cpu
    if cpu not in allowed:
        raise ValueError(f"CPU {cpu} is not in the allowed affinity set")
    native = {}
    for pid in selected:
        test = problems[pid]["public_tests"][0]
        human = validate_reference(root, experiments[args.methods[0]]["entries"][pid]["result"], humans[pid], pid)
        native[pid] = {"input_sha256": benchmark.sha256(root / test["input_path"]),
                       "output_sha256": benchmark.sha256(root / test["output_path"]),
                       "human_source_sha256": benchmark.sha256(human)}
    correctness = {}
    for name, exp in experiments.items():
        entries = list(exp["entries"].values())
        correct = sum(entry["eligible"] for entry in entries)
        pending = sum(entry.get("reason") in {"missing result", "missing final evaluation"} for entry in entries)
        evaluated = len(entries) - pending
        correctness[name] = {
            "selected": len(entries), "pending": pending, "evaluated": evaluated,
            "original_sample_correct": correct, "original_sample_incorrect": evaluated - correct,
            "original_sample_correct_percent_of_evaluated": 100 * correct / evaluated if evaluated else None,
            "full_suite_correct": correct, "full_suite_incorrect": evaluated - correct,
            "full_suite_correct_percent_of_evaluated": 100 * correct / evaluated if evaluated else None,
        }
    config = {
        "root": str(root), "output": str(output), "methods": args.methods,
        "directories": {name: str(dirs[name]) for name in args.methods},
        "standard_reference": str(dirs["standard"]) if standard else None,
        "experiment_fingerprints": {name: exp["fingerprints"] for name, exp in experiments.items()},
        "standard_reference_fingerprints": standard["fingerprints"] if standard else None,
        "dataset": actual, "metadata": {key: first_meta.get(key) for key in AUDITED_METADATA_KEYS},
        "benchmark_script_sha256": benchmark.sha256(root / "benchmark_execution_time.py"),
        "runner_sha256": benchmark.sha256(Path(__file__)),
        "python": sys.version, "host": platform.node(), "platform": platform.platform(),
        "sample": args.sample, "seed": args.seed, "warmups": args.warmups, "repeats": args.repeats,
        "cpu": cpu, "native": native, "correctness_scope": "original_sample_only",
        "common_eligible_problem_ids": common,
        "selected_problem_ids": selected, "excluded": excluded, "correctness": correctness,
    }
    check_resume(output, config, args.resume)
    adapter = output / "iterative_adapter"
    if args.dry_run:
        print(f"Common original-sample passing: {len(common)}; selected: {len(selected)}; excluded: {len(excluded)}")
        if args.resume and "iterative" in experiments and adapter.exists():
            verify_adapter(adapter, experiments["iterative"])
        _, completed = load_report_rows(output, selected, args.methods) if args.resume else ([], set())
        for pid in selected:
            for name in args.methods:
                if (pid, name) in completed:
                    continue
                directory = adapter if name == "iterative" else dirs[name]
                destination = next_attempt(output / "benchmarks" / name / pid)
                command = benchmark_command(root, directory, pid, destination,
                                            cpu, args.warmups, args.repeats, args.seed)
                print(shlex.join(command))
        return
    if not args.resume:
        output.mkdir(parents=True, exist_ok=False)
        write_json(output / "config.json", config)
    with (output / ".lock").open("a") as lock:
        try:
            fcntl.flock(lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
        except BlockingIOError as exc:
            raise ValueError("Another runtime batch is using this output") from exc
        if "iterative" in experiments:
            if adapter.exists():
                verify_adapter(adapter, experiments["iterative"])
            else:
                write_adapter(adapter, experiments["iterative"])
        rows, completed = load_report_rows(output, selected, args.methods)
        save_reports(output, config, rows)
        for pid in selected:
            for name in args.methods:
                if (pid, name) in completed:
                    continue
                entry = experiments[name]["entries"][pid]
                result = entry["result"]
                parent = output / "benchmarks" / name / pid
                parent.mkdir(parents=True, exist_ok=True)
                destination = next_attempt(parent)
                directory = adapter if name == "iterative" else dirs[name]
                command = benchmark_command(root, directory, pid, destination, cpu, args.warmups, args.repeats, args.seed)
                expected = {"problem_id": pid, "method": name, "weighted_instruction_count": result["weighted_instruction_count"],
                            "human_best_submission_id": result["human_best_submission_id"],
                            "human_weighted_count": result["human_best_weighted_count"],
                            "source_sha256": experiments[name]["fingerprints"][str(entry["source"])], **native[pid],
                            "cpu": cpu, "warmups": args.warmups, "repeats": args.repeats, "seed": args.seed,
                            "compiler": compiler, "target": target, "flags": benchmark.FLAGS,
                            "test_scope": "original_native_only"}
                print(f"Benchmarking {pid} / {name}", flush=True)
                measured = run_benchmark(command, destination, expected)
                rows.append({**expected, **measured})
                save_reports(output, config, rows)
                print(f"  {measured['status']}: {measured.get('failure_reason') or destination}", flush=True)
    print(f"Saved reports in {output}")
    return any(row["status"] == "failed" for row in rows)


if __name__ == "__main__":
    try:
        if run(parse_args()):
            sys.exit(1)
    except (OSError, ValueError, KeyError, subprocess.SubprocessError) as exc:
        sys.exit(f"ERROR: {exc}")
