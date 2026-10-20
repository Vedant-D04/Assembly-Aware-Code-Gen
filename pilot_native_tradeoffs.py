#!/usr/bin/env python3
"""Pilot ten passing problems using native inputs; report speed/count tradeoffs.

Search all audited passing human candidates, without selecting a proximity or
instruction-reduction threshold. Raw timings, nearby lower-count alternatives,
and a paired fastest-human/Qwen timing confirmation are retained separately.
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
import statistics
import subprocess
import sys
import tempfile
from collections import Counter
from pathlib import Path

from benchmark_execution_time import FLAGS, RunFailure, normalized, run_once, sha256
from compare_fastest_human import measure, save_json
from step1c_weighted_asm import records


def candidates_for_problems(audit, root, selected):
    pools = {pid: {} for pid in selected}
    for row in records(audit):
        pid = row.get("problem_id")
        if pid not in pools or row.get("correctness_status") != "correct":
            continue
        sid = row["submission_id"]
        if not sid.startswith("s") or not sid[1:].isdigit():
            raise ValueError(f"Unexpected submission ID: {sid}")
        path = (root / row["source_path"]).resolve()
        if sid in pools[pid] and pools[pid][sid] != path:
            raise ValueError(f"Conflicting paths: {pid}/{sid}")
        pools[pid][sid] = path
    return {pid: dict(sorted(pool.items())) for pid, pool in pools.items()}


def tradeoffs(humans, llm):
    passing = sorted((r for r in humans if r["status"] == "correct"),
                     key=lambda r: (r["suite_median_wall_sum_ms"], r["identity"]))
    if not passing:
        return [], []
    fastest = passing[0]
    ft, fw = fastest["suite_median_wall_sum_ms"], fastest["weighted_instruction_count"]
    rows, improvements = [], []
    best_weight = fw
    for rank, human in enumerate(passing, 1):
        ht, hw = human["suite_median_wall_sum_ms"], human["weighted_instruction_count"]
        entry = {"rank_by_time": rank, "submission_id": human["identity"],
                 "time_ms": ht, "weighted_count": hw,
                 "time_penalty_vs_fastest_percent": 100 * (ht - ft) / ft,
                 "weighted_reduction_vs_fastest_percent": 100 * (fw - hw) / fw,
                 "weighted_instructions_saved_vs_fastest": fw - hw}
        if llm and llm["status"] == "correct":
            qt, qw = llm["suite_median_wall_sum_ms"], llm["weighted_instruction_count"]
            entry.update(llm_over_human_time_ratio=qt / ht,
                         weighted_reduction_vs_llm_percent=100 * (qw - hw) / qw)
        rows.append(entry)
        if hw < best_weight:
            improvements.append(entry)
            best_weight = hw
    return rows, improvements


def paired_confirmation(human_source, llm_source, test, root, timeout, memory_mb, repeats, seed):
    with tempfile.TemporaryDirectory() as temporary:
        directory = Path(temporary)
        binaries = {}
        for name, source in (("human", human_source), ("llm", llm_source)):
            assembly, binary = directory / (name + ".s"), directory / name
            for command in (["g++", *FLAGS, "-S", str(source), "-o", str(assembly)],
                            ["g++", str(assembly), "-o", str(binary)]):
                compiled = subprocess.run(command, capture_output=True, text=True, timeout=60)
                if compiled.returncode:
                    return {"status": "compile_error", "solution": name, "error": compiled.stderr[-2000:]}
            binaries[name] = binary
        inp = root / test["input_path"]
        expected = normalized((root / test["output_path"]).read_bytes())
        pairs = []
        rng = random.Random(seed)
        try:
            for _ in range(3):
                for name in binaries:
                    run_once(binaries[name], inp, expected, directory, timeout, memory_mb)
            for _ in range(repeats):
                names = ["human", "llm"]
                rng.shuffle(names)
                pair = {}
                for name in names:
                    pair[name] = run_once(binaries[name], inp, expected, directory, timeout, memory_mb)
                pairs.append(pair)
        except RunFailure as exc:
            return {"status": exc.status, "solution": name, "error": str(exc)}
    differences = [p["llm"]["wall_ms"] - p["human"]["wall_ms"] for p in pairs]
    bootstrap = sorted(statistics.median(rng.choices(differences, k=len(differences))) for _ in range(2000))
    low, high = bootstrap[49], bootstrap[1949]
    return {"status": "correct", "pairs": pairs, "repeats": repeats,
            "human_median_wall_ms": statistics.median(p["human"]["wall_ms"] for p in pairs),
            "llm_median_wall_ms": statistics.median(p["llm"]["wall_ms"] for p in pairs),
            "median_llm_minus_human_wall_ms": statistics.median(differences),
            "paired_bootstrap_95_percent_interval_ms": [low, high],
            "observed_direction": "human_faster" if low > 0 else "llm_faster" if high < 0 else "unclear",
            "note": "Within-run timing uncertainty only; not an adjustment for all candidate searches or evidence about larger inputs."}


def problem_report(directory, pid, pool):
    humans = []
    for sid in pool:
        path = directory / "human_results" / (sid + ".json")
        if path.exists():
            humans.append(json.loads(path.read_text()))
    llm_path = directory / "llm_result.json"
    llm = json.loads(llm_path.read_text()) if llm_path.exists() else None
    rows, options = tradeoffs(humans, llm)
    if rows:
        with (directory / "tradeoffs.csv").open("w", newline="") as handle:
            fields = sorted({key for row in rows for key in row})
            writer = csv.DictWriter(handle, fieldnames=fields)
            writer.writeheader()
            writer.writerows(rows)
    report = {"problem_id": pid, "human_candidates": len(pool), "completed": len(humans),
              "search_complete": len(pool) == len(humans), "statuses": dict(Counter(r["status"] for r in humans)),
              "llm": {k: v for k, v in llm.items() if k not in {"test_results", "opcode_counts"}} if llm else None,
              "fastest_human": rows[0] if rows else None,
              "closest_lower_count_alternative": options[0] if options else None,
              "progressively_lower_count_options": options,
              "selection_policy": "No closeness/significance cutoff or final tradeoff baseline selected; inspect explicit percentages."}
    confirm = directory / "paired_confirmation.json"
    if confirm.exists():
        result = json.loads(confirm.read_text())
        report["timing_confirmation"] = {k: v for k, v in result.items() if k != "pairs"}
    save_json(directory / "summary.json", report)
    return report


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--root", type=Path, default=Path(__file__).resolve().parent)
    parser.add_argument("--baseline", type=Path, default=Path("data/qwen14b_baseline"))
    parser.add_argument("--audit", type=Path, default=Path("data/asm_audit.jsonl"))
    parser.add_argument("--output", type=Path, default=Path("data/native_tradeoff_pilot"))
    parser.add_argument("--count", type=int, default=10)
    parser.add_argument("--seed", type=int, default=42)
    parser.add_argument("--repeats", type=int, default=10)
    parser.add_argument("--warmups", type=int, default=3)
    parser.add_argument("--confirmation-repeats", type=int, default=25)
    parser.add_argument("--cpu", type=int)
    parser.add_argument("--resume", action="store_true")
    args = parser.parse_args()
    if sys.platform != "linux":
        parser.error("Run on the original Linux/GCC server; no GPU needed")
    if args.count < 1 or args.repeats < 3 or args.warmups < 0 or args.confirmation_repeats < 3:
        parser.error("Positive count, >=3 repetitions, and >=0 warmups required")
    root = args.root.resolve()
    baseline, output = [(root / p).resolve() for p in (args.baseline, args.output)]
    if output == baseline or baseline in output.parents or output in baseline.parents:
        parser.error("Output must be separate from the original baseline")
    baseline_meta = json.loads((baseline / "run_meta.json").read_text())
    index_path = root / "data/data_prep_index.jsonl"
    if sha256(index_path) != baseline_meta["index_sha256"]:
        parser.error("Problem index changed since baseline")
    index = {r["problem_id"]: r for r in records(index_path)}
    eligible = []
    for path in sorted((baseline / "problems").glob("*/result.json")):
        row = json.loads(path.read_text())
        pid = row["problem_id"]
        if row["status"] == "correct" and pid in index and index[pid]["public_tests"] and path.with_name("solution.cpp").is_file():
            eligible.append(pid)
    if args.count > len(eligible):
        parser.error(f"Only {len(eligible)} passing problems available")
    selected = sorted(random.Random(args.seed).sample(eligible, args.count))
    print(f"Selected {len(selected)} native-input problems: {', '.join(selected)}", flush=True)
    pools = candidates_for_problems(root / args.audit, root, selected)
    if any(not pool for pool in pools.values()):
        parser.error("A selected problem has no audited passing humans")
    compiler = subprocess.run(["g++", "--version"], capture_output=True, text=True, timeout=10, check=True).stdout.splitlines()[0]
    target = subprocess.run(["g++", "-dumpmachine"], capture_output=True, text=True, timeout=10, check=True).stdout.strip()
    if (compiler, target, FLAGS) != (baseline_meta["compiler"], baseline_meta["target"], baseline_meta["flags"]):
        parser.error("GCC version/target/flags must match original baseline")
    allowed = os.sched_getaffinity(0)
    cpu = min(allowed) if args.cpu is None else args.cpu
    if cpu not in allowed:
        parser.error("CPU is not in the job's allowed set")
    output.mkdir(parents=True, exist_ok=True)
    lock = (output / ".lock").open("w")
    try:
        fcntl.flock(lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
    except BlockingIOError:
        parser.error("Another pilot is already using this output")
    hashes = {}
    for pid in selected:
        test = index[pid]["public_tests"][0]
        hashes[pid] = {"input": sha256(root / test["input_path"]), "expected": sha256(root / test["output_path"]),
                       "llm": sha256(baseline / "problems" / pid / "solution.cpp"),
                       "humans": {sid: sha256(p) if p.is_file() else "missing" for sid, p in pools[pid].items()}}
    metadata = {"selected_problems": selected, "eligible_problems": len(eligible), "seed": args.seed,
                "repeats": args.repeats, "warmups": args.warmups, "confirmation_repeats": args.confirmation_repeats,
                "compiler": compiler, "target": target, "flags": FLAGS, "weights": baseline_meta["weights"],
                "cpu": cpu, "host": platform.node(), "baseline_metadata_sha256": sha256(baseline / "run_meta.json"),
                "inputs_sha256": hashlib.sha256(json.dumps(hashes, sort_keys=True).encode()).hexdigest(),
                "script_sha256": sha256(Path(__file__)),
                "helper_sha256": {name: sha256(Path(__file__).with_name(name)) for name in
                                  ("compare_fastest_human.py", "benchmark_execution_time.py", "step1c_weighted_asm.py")}}
    saved = output / "run_meta.json"
    if saved.exists() and (not args.resume or json.loads(saved.read_text()) != metadata):
        parser.error("Use --resume with identical settings/inputs, or choose a new output")
    save_json(saved, metadata)
    os.sched_setaffinity(0, {cpu})
    reports = []
    try:
        for pid in selected:
            directory = output / pid
            (directory / "human_results").mkdir(parents=True, exist_ok=True)
            test = {**index[pid]["public_tests"][0], "label": "native"}
            timeout = min(max(float(index[pid].get("time_limit", 2000)) / 1000 * 2, 2), 15)
            memory_mb = max(64, math.ceil(float(index[pid].get("memory_limit", 262144)) / 1024))
            llm_source = baseline / "problems" / pid / "solution.cpp"
            jobs = [("llm", llm_source)]
            humans = list(pools[pid].items())
            random.Random(args.seed).shuffle(humans)
            jobs += humans
            print(f"{pid}: {len(humans)} human candidates; native input { (root / test['input_path']).stat().st_size} bytes", flush=True)
            for number, (identity, source) in enumerate(jobs):
                destination = directory / "llm_result.json" if identity == "llm" else directory / "human_results" / (identity + ".json")
                if destination.exists():
                    continue
                result = measure(source, identity, [test], root, baseline_meta["weights"], args.repeats,
                                 args.warmups, timeout, memory_mb) if source.is_file() else {"identity": identity, "status": "source_missing"}
                save_json(destination, result)
                if identity == "llm" or number % 25 == 0:
                    print(f"{pid}: {number}/{len(humans)} humans; {identity}: {result['status']}", flush=True)
                    problem_report(directory, pid, pools[pid])
            report = problem_report(directory, pid, pools[pid])
            llm = report["llm"]
            fastest = report["fastest_human"]
            if fastest and llm and llm["status"] == "correct" and not (directory / "paired_confirmation.json").exists():
                confirmation = paired_confirmation(pools[pid][fastest["submission_id"]], llm_source, test,
                                                   root, timeout, memory_mb, args.confirmation_repeats, args.seed)
                save_json(directory / "paired_confirmation.json", confirmation)
                report = problem_report(directory, pid, pools[pid])
            reports.append(report)
            save_json(output / "summary.json", {"test_scope": "original_native_input_only",
                      "problems_completed": len(reports), "selected_problems": selected, "problems": reports})
            print(f"{pid}: complete; confirmation={report.get('timing_confirmation', {}).get('observed_direction', 'unavailable')}; "
                  f"lower-count tradeoffs={len(report['progressively_lower_count_options'])}", flush=True)
    finally:
        os.sched_setaffinity(0, allowed)
    print(f"Saved pilot summary and per-problem tradeoffs.csv in {output}", flush=True)


if __name__ == "__main__":
    try:
        main()
    except KeyboardInterrupt:
        sys.exit("Stopped; completed candidate results are saved. Restart with --resume.")
    except (OSError, ValueError, KeyError, subprocess.SubprocessError) as exc:
        sys.exit(f"ERROR: {exc}")
