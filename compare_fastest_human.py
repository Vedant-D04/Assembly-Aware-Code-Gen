#!/usr/bin/env python3
"""Find the fastest measured verified human submission, then compare with Qwen.

CPU-only, standard library. Default: p02314, native plus constraint-checked inputs.
Human candidates come from correctness_status=correct in the original asm audit.
The timing objective is the sum of per-input median wall times. No instruction
score or arbitrary speed-tolerance threshold is used to select the winner.
"""

import argparse
import csv
import fcntl
import hashlib
import json
import math
import os
import platform
import random
import shutil
import statistics
import subprocess
import sys
import tempfile
from collections import Counter
from pathlib import Path

from benchmark_execution_time import FLAGS, RunFailure, normalized, run_once, sha256
from step1c_weighted_asm import records, score_assembly
from valid_benchmark_inputs import generate_cases


def save_json(path, value):
    temporary = path.with_suffix(".tmp")
    with temporary.open("w") as handle:
        json.dump(value, handle, indent=2, allow_nan=False)
        handle.write("\n")
        handle.flush()
        os.fsync(handle.fileno())
    temporary.replace(path)


def get_candidates(audit, root, problem):
    candidates = {}
    for row in records(audit):
        if row.get("problem_id") != problem or row.get("correctness_status") != "correct":
            continue
        sid = row["submission_id"]
        if not sid.startswith("s") or not sid[1:].isdigit():
            raise ValueError(f"Unexpected submission ID: {sid}")
        path = (root / row["source_path"]).resolve()
        if sid in candidates and candidates[sid] != path:
            raise ValueError(f"Conflicting source paths for {sid}")
        candidates[sid] = path
    if not candidates:
        raise ValueError(f"No previously passing human candidates for {problem}")
    return dict(sorted(candidates.items()))


def measure(source, identity, tests, root, weights, repeats, warmups, timeout, memory_mb):
    result = {"identity": identity, "source_path": str(source), "source_sha256": sha256(source),
              "status": "compile_error", "test_results": []}
    with tempfile.TemporaryDirectory() as directory:
        work = Path(directory)
        assembly, binary = work / "solution.s", work / "solution"
        for command in (["g++", *FLAGS, "-S", str(source), "-o", str(assembly)],
                        ["g++", str(assembly), "-o", str(binary)]):
            try:
                compiled = subprocess.run(command, capture_output=True, text=True, timeout=60)
            except subprocess.TimeoutExpired:
                result["status"] = "compile_timeout"
                return result
            if compiled.returncode:
                result["compiler_error"] = compiled.stderr[-4000:]
                return result
        # Every candidate receives identical cases and repetitions. Run order
        # across candidates is shuffled outside this function with a fixed seed.
        for number, test in enumerate(tests):
            inp = root / test["input_path"]
            expected = normalized((root / test["output_path"]).read_bytes())
            case = {"test_id": number, "label": test.get("label", "native"), "status": "passed"}
            try:
                for _ in range(warmups):
                    run_once(binary, inp, expected, work, timeout, memory_mb)
                timings = [run_once(binary, inp, expected, work, timeout, memory_mb) for _ in range(repeats)]
            except RunFailure as exc:
                case.update(status=exc.status, error=str(exc), actual_output=exc.actual, expected_output=expected[:1000])
                result["test_results"].append(case)
                result["status"] = "failed_valid_suite"
                return result
            wall = [r["wall_ms"] for r in timings]
            cpu = [r["child_cpu_ms"] for r in timings]
            median = statistics.median(wall)
            case.update(median_wall_ms=median, median_child_cpu_ms=statistics.median(cpu),
                        wall_mad_ms=statistics.median(abs(v - median) for v in wall), raw_timings=timings)
            result["test_results"].append(case)
        count, weighted, opcodes = score_assembly(assembly.read_text(errors="replace"), weights)
        result.update(status="correct", instruction_count=count, weighted_instruction_count=weighted,
                      opcode_counts=opcodes,
                      suite_median_wall_sum_ms=sum(t["median_wall_ms"] for t in result["test_results"]),
                      suite_median_cpu_sum_ms=sum(t["median_child_cpu_ms"] for t in result["test_results"]))
    return result


def write_report(output, candidates, metadata):
    rows = []
    for sid in candidates:
        path = output / "human_results" / (sid + ".json")
        if path.exists():
            rows.append(json.loads(path.read_text()))
    valid = sorted((r for r in rows if r["status"] == "correct"),
                   key=lambda r: (r["suite_median_wall_sum_ms"], r["identity"]))
    llm_path = output / "llm_result.json"
    llm = json.loads(llm_path.read_text()) if llm_path.exists() else None
    fields = ["rank", "submission_id", "status", "suite_median_wall_sum_ms", "suite_median_cpu_sum_ms",
              "instruction_count", "weighted_instruction_count"]
    ranks = {r["identity"]: rank for rank, r in enumerate(valid, 1)}
    with (output / "human_ranking.csv").open("w", newline="") as handle:
        writer = csv.DictWriter(handle, fieldnames=fields)
        writer.writeheader()
        for row in sorted(rows, key=lambda r: (ranks.get(r["identity"], math.inf), r["identity"])):
            writer.writerow({"rank": ranks.get(row["identity"], ""), "submission_id": row["identity"],
                             **{key: row.get(key, "") for key in fields[2:]}})
    summary = {"problem_id": metadata["problem_id"], "human_candidates": len(candidates),
               "human_candidates_completed": len(rows), "human_status_counts": dict(Counter(r["status"] for r in rows)),
               "search_complete": len(rows) == len(candidates), "candidate_limit": metadata["limit"],
               "selection_metric": "sum of per-input median wall times in milliseconds",
               "baseline_scope": "fastest observed eligible human candidate on this fixed valid suite, not a global optimum",
               "repeats": metadata["repeats"], "warmups": metadata["warmups"],
               "weights": metadata["weights"], "llm_status": llm["status"] if llm else "pending"}
    if valid:
        human = valid[0]
        summary["fastest_human"] = {k: v for k, v in human.items() if k not in {"opcode_counts", "test_results"}}
        if llm and llm["status"] == "correct":
            ht, qt = human["suite_median_wall_sum_ms"], llm["suite_median_wall_sum_ms"]
            hw, qw = human["weighted_instruction_count"], llm["weighted_instruction_count"]
            summary["comparison"] = {"human_time_ms": ht, "llm_time_ms": qt,
                                     "llm_over_human_time_ratio": qt / ht if ht else None,
                                     "human_time_reduction_vs_llm_percent": 100 * (qt - ht) / qt if qt else None,
                                     "human_weighted_count": hw, "llm_weighted_count": qw,
                                     "llm_minus_human_weighted_count": qw - hw,
                                     "weighted_gap_vs_llm_percent": 100 * (qw - hw) / qw if qw else None}
            summary["per_input_comparison"] = [
                {"label": h["label"], "human_median_wall_ms": h["median_wall_ms"],
                 "llm_median_wall_ms": q["median_wall_ms"],
                 "human_median_cpu_ms": h["median_child_cpu_ms"], "llm_median_cpu_ms": q["median_child_cpu_ms"],
                 "human_wall_mad_ms": h["wall_mad_ms"], "llm_wall_mad_ms": q["wall_mad_ms"]}
                for h, q in zip(human["test_results"], llm["test_results"])]
        shutil.copyfile(human["source_path"], output / "fastest_human.cpp")
    save_json(output / "summary.json", summary)
    return summary


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--root", type=Path, default=Path(__file__).resolve().parent)
    parser.add_argument("--problem", choices=["p02314", "p02089"], default="p02314")
    parser.add_argument("--baseline", type=Path, default=Path("data/qwen14b_baseline"))
    parser.add_argument("--audit", type=Path, default=Path("data/asm_audit.jsonl"))
    parser.add_argument("--output", type=Path)
    parser.add_argument("--repeats", type=int, default=10)
    parser.add_argument("--warmups", type=int, default=3)
    parser.add_argument("--seed", type=int, default=42)
    parser.add_argument("--cpu", type=int)
    parser.add_argument("--limit", type=int, help="Optional smoke-test subset; not a full human search")
    parser.add_argument("--resume", action="store_true")
    args = parser.parse_args()
    if sys.platform != "linux":
        parser.error("Run on the original Linux/GCC server; no GPU is needed")
    if args.repeats < 3 or args.warmups < 0 or args.limit is not None and args.limit < 1:
        parser.error("repeats >= 3, warmups >= 0, and limit >= 1 required")
    root = args.root.resolve()
    baseline = (root / args.baseline).resolve()
    output = (root / (args.output or Path("data") / ("fastest_human_" + args.problem))).resolve()
    if output == baseline or baseline in output.parents or output in baseline.parents:
        parser.error("Output must be separate from the original baseline")
    meta = json.loads((baseline / "run_meta.json").read_text())
    original = json.loads((baseline / "problems" / args.problem / "result.json").read_text())
    if original["status"] != "correct":
        parser.error("The selected LLM solution did not pass the original suite")
    compiler = subprocess.run(["g++", "--version"], capture_output=True, text=True, timeout=10, check=True).stdout.splitlines()[0]
    target = subprocess.run(["g++", "-dumpmachine"], capture_output=True, text=True, timeout=10, check=True).stdout.strip()
    if (compiler, target, FLAGS) != (meta["compiler"], meta["target"], meta["flags"]):
        parser.error("Compiler/version/target/flags must match the baseline")
    index_path = root / "data/data_prep_index.jsonl"
    if sha256(index_path) != meta["index_sha256"]:
        parser.error("Problem index changed since baseline")
    row = next(r for r in records(index_path) if r["problem_id"] == args.problem)
    candidates = get_candidates(root / args.audit, root, args.problem)
    full_pool_size = len(candidates)
    if args.limit:
        candidates = dict(list(candidates.items())[:args.limit])
    print(f"Found {full_pool_size:,} unique audited passing human submissions; benchmarking {len(candidates):,}", flush=True)
    allowed = os.sched_getaffinity(0)
    cpu = min(allowed) if args.cpu is None else args.cpu
    if cpu not in allowed:
        parser.error("Selected CPU is outside this job's allowed cores")
    output.mkdir(parents=True, exist_ok=True)
    lock = (output / ".lock").open("w")
    try:
        fcntl.flock(lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
    except BlockingIOError:
        parser.error("Another search is using this output directory")
    old_path = output / "run_meta.json"
    if old_path.exists() and not args.resume:
        parser.error("Output exists; use --resume or a new --output")
    llm_source = baseline / "problems" / args.problem / "solution.cpp"
    fingerprints = {sid: sha256(path) if path.is_file() else "missing" for sid, path in candidates.items()}
    fingerprint = hashlib.sha256(json.dumps(fingerprints, sort_keys=True).encode()).hexdigest()
    tests = [{**test, "label": "native"} for test in row["public_tests"][:1]]
    generated_dir = output / "inputs"
    # Regenerate into a temporary directory first so resume verifies exact inputs.
    with tempfile.TemporaryDirectory() as tmp:
        generated = generate_cases(args.problem, Path(tmp) / "inputs", args.seed)
        for case in generated:
            for key in ("input_path", "output_path"):
                temporary = Path(case[key])
                destination = generated_dir / temporary.name
                if destination.exists() and sha256(destination) != sha256(temporary):
                    parser.error("Saved generated input/output changed; use a new --output")
                if not destination.exists():
                    generated_dir.mkdir(exist_ok=True)
                    shutil.copyfile(temporary, destination)
                case[key] = str(destination)
        tests += generated
    test_hashes = [{"input": sha256(root / t["input_path"]), "output": sha256(root / t["output_path"])} for t in tests]
    metadata = {"problem_id": args.problem, "compiler": compiler, "target": target, "flags": FLAGS,
                "weights": meta["weights"], "baseline_model": meta.get("base"), "baseline_precision": meta.get("precision"),
                "repeats": args.repeats, "warmups": args.warmups, "seed": args.seed, "cpu": cpu,
                "host": platform.node(), "full_human_pool_size": full_pool_size, "limit": args.limit,
                "human_source_fingerprint": fingerprint, "llm_source_sha256": sha256(llm_source),
                "tests": tests, "test_hashes": test_hashes,
                "script_sha256": sha256(Path(__file__)),
                "helper_sha256": {name: sha256(Path(__file__).with_name(name)) for name in
                                  ("benchmark_execution_time.py", "valid_benchmark_inputs.py", "step1c_weighted_asm.py")}}
    if old_path.exists() and json.loads(old_path.read_text()) != metadata:
        parser.error("Search configuration or inputs changed; restore settings or choose a new output")
    save_json(old_path, metadata)
    (output / "human_results").mkdir(exist_ok=True)
    timeout = min(max(float(row.get("time_limit", 2000)) / 1000 * 2, 2), 15)
    memory_mb = max(64, math.ceil(float(row.get("memory_limit", 262144)) / 1024))
    jobs = [(sid, path) for sid, path in candidates.items()]
    jobs.append(("llm", llm_source))
    random.Random(args.seed).shuffle(jobs)
    os.sched_setaffinity(0, {cpu})
    try:
        for number, (identity, source) in enumerate(jobs, 1):
            destination = output / "llm_result.json" if identity == "llm" else output / "human_results" / (identity + ".json")
            if destination.exists():
                continue
            if not source.is_file():
                result = {"identity": identity, "status": "source_missing", "source_path": str(source)}
            else:
                result = measure(source, identity, tests, root, meta["weights"], args.repeats, args.warmups, timeout, memory_mb)
            save_json(destination, result)
            runtime = result.get("suite_median_wall_sum_ms")
            print(f"[{number}/{len(jobs)}] {identity}: {result['status']}" + (f"; suite {runtime:.3f} ms" if runtime is not None else ""), flush=True)
            if number % 25 == 0 or identity == "llm":
                write_report(output, candidates, metadata)
    finally:
        os.sched_setaffinity(0, allowed)
    summary = write_report(output, candidates, metadata)
    print(json.dumps(summary, indent=2), flush=True)
    print(f"Saved summary.json, human_ranking.csv, raw measurements, and fastest_human.cpp in {output}")


if __name__ == "__main__":
    try:
        main()
    except KeyboardInterrupt:
        sys.exit("Stopped. Completed results are saved; restart with --resume.")
    except (OSError, ValueError, KeyError, StopIteration, subprocess.SubprocessError) as exc:
        sys.exit(f"ERROR: {exc}")
