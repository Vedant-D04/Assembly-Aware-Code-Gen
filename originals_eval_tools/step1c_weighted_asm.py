#!/usr/bin/env python3
"""Recompile previously passing submissions and compare weighted static assembly.

No binaries are executed and no correctness tests are repeated. Sources and GCC
settings must match the original audit. Weights are heuristic, not cycle counts.
Uses only the Python standard library; the original audit script is not needed.
"""

import argparse
import csv
import json
import math
import os
import re
import subprocess
import sys
import tempfile
from collections import Counter
from multiprocessing import Pool
from pathlib import Path

FLAGS = ["-std=c++17", "-O3", "-fno-asynchronous-unwind-tables"]
LABEL = re.compile(r"^\s*(?:[A-Za-z_.$][\w.$@]*|\d+):\s*")
MUL = re.compile(r"^(?:i?mul[bwlq]?|v?mul(?:ss|sd|ps|pd)|v?pmul\w*|f(?:i)?mul\w*)$")
DIV = re.compile(r"^(?:i?div[bwlq]?|v?div(?:ss|sd|ps|pd)|f(?:i)?div\w*)$")
CONFIG = {}


def score_assembly(text, weights):
    counts = Counter()
    for line in text.splitlines():
        line = line.split("#", 1)[0]
        while True:
            match = LABEL.match(line)
            if not match:
                break
            line = line[match.end():]
        line = line.strip()
        if not line or line.startswith("."):
            continue
        parts = line.lower().split()
        while parts and parts[0] in {"lock", "rep", "repe", "repz", "repne", "repnz", "notrack"}:
            parts.pop(0)
        if parts:
            counts[parts[0]] += 1
    total = 0.0
    for mnemonic, count in counts.items():
        category = "multiply" if MUL.fullmatch(mnemonic) else "divide" if DIV.fullmatch(mnemonic) else "default"
        total += count * weights.get(mnemonic, weights[category])
    return sum(counts.values()), total, dict(counts)


def records(path):
    with path.open() as handle:
        for number, line in enumerate(handle, 1):
            if line.strip():
                try:
                    yield json.loads(line)
                except json.JSONDecodeError as exc:
                    raise ValueError(f"Invalid JSON at {path}:{number}: {exc}") from exc


def init_worker(config):
    CONFIG.update(config)


def compile_submission(row):
    result = {key: row[key] for key in ("problem_id", "submission_id", "source_path")}
    source = Path(CONFIG["root"]) / row["source_path"]
    result["compilation_status"] = "failure"
    try:
        with tempfile.TemporaryDirectory() as directory:
            assembly = Path(directory) / "solution.s"
            run = subprocess.run(
                ["g++", *FLAGS, "-S", str(source), "-o", str(assembly)],
                capture_output=True, text=True, timeout=CONFIG["timeout"],
            )
            if run.returncode:
                result.update(compilation_status="compile_error", error=run.stderr[-2000:])
                return result
            count, score, histogram = score_assembly(assembly.read_text(errors="replace"), CONFIG["weights"])
            result.update(compilation_status="success", instruction_count=count,
                          weighted_instruction_count=score, opcode_counts=histogram)
    except subprocess.TimeoutExpired:
        result["compilation_status"] = "compile_timeout"
    except OSError as exc:
        result.update(compilation_status="io_error", error=str(exc))
    return result


def summarize(output, destination):
    groups = {}
    statuses = Counter()
    for row in records(output):
        statuses[row["compilation_status"]] += 1
        if row["compilation_status"] != "success":
            continue
        score = row["weighted_instruction_count"]
        group = groups.setdefault(row["problem_id"], {"n": 0, "sum": 0.0, "best": math.inf, "best_id": ""})
        group["n"] += 1
        group["sum"] += score
        if score < group["best"]:
            group["best"] = score
            group["best_id"] = row["submission_id"]
    destination.parent.mkdir(parents=True, exist_ok=True)
    fields = ["problem_id", "n_correct_submissions", "avg_weighted_count", "best_weighted_count",
              "avg_minus_best", "room_percent", "best_submission_id"]
    room_values = []
    with destination.open("w", newline="") as handle:
        writer = csv.DictWriter(handle, fieldnames=fields)
        writer.writeheader()
        for pid, group in sorted(groups.items()):
            average = group["sum"] / group["n"]
            room = 100 * (average - group["best"]) / average if average else 0.0
            room_values.append(room)
            writer.writerow(dict(zip(fields, [pid, group["n"], average, group["best"],
                                               average - group["best"], room, group["best_id"]])))
    print(f"Compilation results: {dict(statuses)}")
    print(f"Problems represented: {len(groups):,}")
    if groups:
        n = sum(g["n"] for g in groups.values())
        total = sum(g["sum"] for g in groups.values())
        matched_best = sum(g["best"] * g["n"] for g in groups.values())
        print(f"Passing submissions scored: {n:,}")
        print(f"Mean weighted score across submissions: {total / n:.2f}")
        print(f"Mean matched best score: {matched_best / n:.2f}")
        print(f"Aggregate reduction to each problem's best: {100 * (total - matched_best) / total if total else 0:.2f}%")
        print(f"Mean per-problem room (equal problem weight): {sum(room_values) / len(room_values):.2f}%")
        print(f"Problems with at least two scored solutions: {sum(g['n'] >= 2 for g in groups.values()):,}")
    print(f"Per-problem comparison: {destination}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--root", type=Path, default=Path(__file__).resolve().parent)
    parser.add_argument("--audit", type=Path, default=Path("data/asm_audit.jsonl"))
    parser.add_argument("--output", type=Path, default=Path("data/weighted_asm_audit.jsonl"))
    parser.add_argument("--summary", type=Path, default=Path("data/weighted_asm_summary.csv"))
    parser.add_argument("--weights", type=Path, help='JSON overrides, e.g. {"multiply":3,"divide":10,"default":1,"imulq":4}')
    parser.add_argument("--workers", type=int, default=min(8, os.cpu_count() or 1))
    parser.add_argument("--timeout", type=float, default=60)
    parser.add_argument("--resume", action="store_true", help="Skip previously recorded attempts, including compilation failures")
    parser.add_argument("--limit", type=int, help="Maximum new passing submissions to compile (for a trial run)")
    parser.add_argument("--summary-only", action="store_true")
    args = parser.parse_args()
    root = args.root.resolve()
    audit, output, summary = [root / path for path in (args.audit, args.output, args.summary)]
    if output == audit or summary in {audit, output}:
        parser.error("Audit, output, and summary paths must be distinct")
    if args.workers < 1 or args.timeout <= 0 or (args.limit is not None and args.limit < 1):
        parser.error("Workers, timeout, and limit must be positive")
    if args.summary_only:
        summarize(output, summary)
        return
    if not audit.is_file():
        parser.error(f"Audit file not found: {audit}")
    weights = {"default": 1, "multiply": 3, "divide": 10}
    if args.weights:
        overrides = json.loads((root / args.weights).read_text())
        if not isinstance(overrides, dict):
            parser.error("Weights must be a JSON object")
        weights.update(overrides)
    if any(not isinstance(v, (int, float)) or isinstance(v, bool) or not math.isfinite(v) or v <= 0 for v in weights.values()):
        parser.error("All weights must be finite positive numbers")
    version = subprocess.run(["g++", "--version"], capture_output=True, text=True, timeout=10, check=True).stdout
    target = subprocess.run(["g++", "-dumpmachine"], capture_output=True, text=True, timeout=10, check=True).stdout.strip()
    if "clang" in version.lower() or not re.match(r"(?:x86_64|i[3-6]86)-", target):
        parser.error("This weighting parser requires GNU GCC targeting x86; run on the Linux server")
    metadata = {"compiler": version.splitlines()[0], "target": target, "flags": FLAGS,
                "weights": weights, "audit": str(audit), "metric": "heuristic weighted static instructions"}
    meta_path = output.with_suffix(".meta.json")
    seen = set()
    if output.exists():
        if not args.resume:
            parser.error(f"Output already exists: {output}; use --resume or a different --output")
        if not meta_path.exists() or json.loads(meta_path.read_text()) != metadata:
            parser.error("Resume metadata mismatch; use the same compiler and weights or a different output")
        for row in records(output):
            seen.add((row["problem_id"], row["submission_id"]))
        # A complete final JSON record may lack a newline after interruption.
        if output.stat().st_size:
            with output.open("rb+") as handle:
                handle.seek(-1, 2)
                if handle.read(1) != b"\n":
                    handle.write(b"\n")
    output.parent.mkdir(parents=True, exist_ok=True)
    meta_path.write_text(json.dumps(metadata, indent=2) + "\n")

    def jobs():
        count = 0
        for row in records(audit):
            key = (row["problem_id"], row["submission_id"])
            if row.get("correctness_status") != "correct" or key in seen:
                continue
            seen.add(key)
            yield row
            count += 1
            if args.limit and count >= args.limit:
                break

    print(f"Compiler: {metadata['compiler']} ({target})", flush=True)
    print(f"Weights: {weights}; static heuristic costs, not runtime cycles", flush=True)
    print(f"Previously recorded submissions: {len(seen):,}", flush=True)
    config = {"root": str(root), "timeout": args.timeout, "weights": weights}
    with output.open("a") as handle, Pool(args.workers, initializer=init_worker, initargs=(config,)) as pool:
        for number, result in enumerate(pool.imap_unordered(compile_submission, jobs(), chunksize=1), 1):
            handle.write(json.dumps(result) + "\n")
            handle.flush()
            if number % 1000 == 0:
                print(f"Recorded {number:,} new submissions", flush=True)
    summarize(output, summary)


if __name__ == "__main__":
    try:
        main()
    except (OSError, ValueError, subprocess.SubprocessError) as exc:
        sys.exit(f"ERROR: {exc}")
