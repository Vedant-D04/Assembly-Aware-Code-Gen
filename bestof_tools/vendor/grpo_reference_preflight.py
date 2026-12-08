#!/usr/bin/env python3
"""Check transferred GRPO inputs and reproduce selected audited human scores.

Run on the NYU host, outside Singularity. Standard library only; no GPU.
"""

import argparse
import csv
import hashlib
import json
import math
import random
import subprocess
import sys
import tempfile
import time
from pathlib import Path

from step1c_weighted_asm import FLAGS, score_assembly

SCORER_SHA = "0573790fb637c758d577a2246d7bf74496806ac036e65755e99717bf8b2b716c"
EXCLUSIONS = {"p02431", "p02437", "p02802"}


def sha(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def load(path):
    return json.loads(path.read_text())


def save(path, value):
    temp = path.with_suffix(".tmp")
    temp.write_text(json.dumps(value, indent=2) + "\n")
    temp.replace(path)


def safe_path(root, relative):
    root = root.resolve()
    path = Path(relative)
    if path.is_absolute() or ".." in path.parts:
        raise ValueError(f"Invalid relative path: {relative}")
    resolved = (root / path).resolve()
    resolved.relative_to(root)
    return resolved


def inputs(root, count, seed):
    audit = root / "data/dataset_audit_nyu"
    manifest = load(audit / "split_manifest.json")
    groups = {}
    for name, expected in [("training", 547), ("validation", 100), ("evaluation", 100)]:
        ids = manifest[name]["problems"]
        if len(ids) != expected or len(set(ids)) != expected:
            raise ValueError(f"Unexpected or duplicate {name} IDs")
        if set((root / "problem_splits" / (name + "_ids.txt")).read_text().split()) != set(ids):
            raise ValueError(f"Split text/manifest mismatch: {name}")
        groups[name] = set(ids)
    if any(groups[a] & groups[b] for a, b in [("training", "validation"), ("training", "evaluation"), ("validation", "evaluation")]):
        raise ValueError("Problem splits overlap")
    union = set().union(*groups.values())
    rows = [json.loads(line) for line in (audit / "original_sample_index.jsonl").read_text().splitlines() if line.strip()]
    index = {row["problem_id"]: row for row in rows}
    with (audit / "human_references.csv").open() as handle:
        human_rows = list(csv.DictReader(handle))
    humans = {row["problem_id"]: row for row in human_rows}
    if len(index) != len(rows) or len(humans) != len(human_rows) or set(index) != union or set(humans) != union:
        raise ValueError("Duplicate or incomplete audit problem coverage")
    failed = {pid for pid, row in humans.items() if row["status"].lower() != "correct"}
    if failed != EXCLUSIONS or not failed <= groups["training"]:
        raise ValueError(f"Human failure/exclusion list changed: {sorted(failed)}")
    for pid in sorted(union):
        row, human = index[pid], humans[pid]
        sid = human["submission_id"]
        if not sid.startswith("s") or not sid[1:].isdigit():
            raise ValueError(f"Invalid human submission ID: {pid}")
        source = safe_path(root, f"Project_CodeNet/data/{pid}/C++/{sid}.cpp")
        if sha(source) != human["source_hash"]:
            raise ValueError(f"Human source changed: {pid}")
        for field, hash_field in [("input_path", "original_input_hash"), ("output_path", "original_output_hash")]:
            path = safe_path(root, row["original_sample"][field])
            expected_name = "input.txt" if field == "input_path" else "output.txt"
            if path.name != expected_name or sha(path) != row[hash_field]:
                raise ValueError(f"Original sample changed: {pid} {field}")
        if pid not in failed:
            if int(human["tests_passed"]) != 1 or int(human["tests_total"]) != 1:
                raise ValueError(f"Unexpected audit test scope: {pid}")
            score = float(human["weighted_instruction_count"])
            if not math.isfinite(score) or score <= 0:
                raise ValueError(f"Invalid reference score: {pid}")
    eligible = sorted(groups["training"] - failed)
    if not 1 <= count <= len(eligible):
        raise ValueError(f"Count must be between 1 and {len(eligible)}")
    selected = sorted(random.Random(seed).sample(eligible, count))
    meta = load(audit / "audit_metadata.json")
    if meta["compiler"]["flags"] != FLAGS or meta["assembly"]["weights"] != {"default": 1, "multiply": 3, "divide": 10}:
        raise ValueError("Compiler flags or instruction weights differ")
    return index, humans, selected, meta, audit


def check_reference(root, pid, row, human, weights, work):
    sid = human["submission_id"]
    source = safe_path(root, f"Project_CodeNet/data/{pid}/C++/{sid}.cpp")
    assembly, binary = work / (pid + ".s"), work / pid
    result = {"problem_id": pid, "human_submission_id": sid,
              "source_sha256": sha(source), "status": "compiler_error"}
    for command in [["g++", *FLAGS, "-S", str(source), "-o", str(assembly)], ["g++", str(assembly), "-o", str(binary)]]:
        compiled = subprocess.run(command, capture_output=True, text=True, timeout=60)
        if compiled.returncode:
            result["error"] = compiled.stderr[-4000:]
            return result
    raw_count, weighted, _ = score_assembly(assembly.read_text(), weights)
    expected_count, expected_weighted = int(human["instruction_count"]), float(human["weighted_instruction_count"])
    result.update(instruction_count=raw_count, weighted_instruction_count=weighted,
                  audited_instruction_count=expected_count, audited_weighted_instruction_count=expected_weighted)
    native = row["original_sample"]
    timeout = min(max(float(row.get("time_limit", 2000)) / 1000 * 2, 2), 15)
    with safe_path(root, native["input_path"]).open("rb") as stdin, (work / (pid + ".stdout")).open("wb") as stdout, (work / (pid + ".stderr")).open("wb") as stderr:
        ran = subprocess.run([str(binary)], stdin=stdin, stdout=stdout, stderr=stderr,
                             cwd=work, timeout=timeout)
    if ran.returncode:
        result.update(status="runtime_error", exit_code=ran.returncode)
    elif (work / (pid + ".stdout")).read_bytes().split() != safe_path(root, native["output_path"]).read_bytes().split():
        result["status"] = "sample_mismatch"
    elif raw_count != expected_count or weighted != expected_weighted:
        result["status"] = "score_mismatch"
    else:
        result["status"] = "match"
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--dataset-root", type=Path, default=Path("grpo_inputs"))
    parser.add_argument("--count", type=int, default=16)
    parser.add_argument("--seed", type=int, default=42)
    parser.add_argument("--validate-only", action="store_true", help="Check inputs without compilation or report writes")
    parser.add_argument("--output", type=Path, help="New report directory; default data/grpo_reference_checks/TIMESTAMP")
    args = parser.parse_args()
    root = args.dataset_root.resolve()
    scorer = Path(__file__).resolve().with_name("step1c_weighted_asm.py")
    if sha(scorer) != SCORER_SHA:
        raise ValueError("Scorer differs from the handoff; use the bundled scorer")
    index, humans, selected, meta, audit = inputs(root, args.count, args.seed)
    print("Verified 747 source/sample hashes; splits 547/100/100, zero overlap", flush=True)
    print("Human-relative training: 544 eligible; 3 failed references excluded", flush=True)
    print("Selected training IDs: " + ", ".join(selected), flush=True)
    if args.validate_only:
        print("Input validation passed; no compilation, model or GPU used")
        return
    if sys.platform != "linux":
        raise ValueError("Compile checks must run on the Linux NYU host, outside the old container")
    compiler = subprocess.run(["g++", "--version"], capture_output=True, text=True, timeout=10, check=True).stdout.splitlines()[0]
    target = subprocess.run(["g++", "-dumpmachine"], capture_output=True, text=True, timeout=10, check=True).stdout.strip()
    if compiler != meta["compiler"]["version"] or target != meta["compiler"]["target"]:
        raise ValueError(f"Compiler mismatch: {compiler}; {target}. Use the audited host toolchain")
    output = args.output or Path("data/grpo_reference_checks") / str(time.time_ns())
    output.mkdir(parents=True, exist_ok=False)
    report = {"status": "running", "selected_training_ids": selected, "seed": args.seed,
              "test_scope": "original_sample_only", "compiler": compiler, "target": target,
              "flags": FLAGS, "weights": meta["assembly"]["weights"], "scorer_sha256": sha(scorer),
              "script_sha256": sha(Path(__file__)),
              "audit_hashes": {name: sha(audit / name) for name in ["split_manifest.json", "human_references.csv", "original_sample_index.jsonl", "audit_metadata.json"]},
              "results": []}
    save(output / "summary.json", report)
    with tempfile.TemporaryDirectory(prefix="grpo-reference-") as temporary:
        for number, pid in enumerate(selected, 1):
            try:
                result = check_reference(root, pid, index[pid], humans[pid], meta["assembly"]["weights"], Path(temporary))
            except (OSError, ValueError, subprocess.SubprocessError) as exc:
                result = {"problem_id": pid, "status": "check_error", "error": str(exc)}
            report["results"].append(result)
            save(output / "summary.json", report)
            print(f"[{number}/{len(selected)}] {pid}: {result['status']}", flush=True)
    matches = sum(r["status"] == "match" for r in report["results"])
    report.update(status="passed" if matches == len(selected) else "failed", matches=matches)
    save(output / "summary.json", report)
    print(f"Matched sample outputs and audited counts: {matches}/{len(selected)}")
    print(f"Saved: {(output / 'summary.json').resolve()}")
    if matches != len(selected):
        sys.exit(1)


if __name__ == "__main__":
    try:
        main()
    except (OSError, ValueError, KeyError, subprocess.SubprocessError) as exc:
        sys.exit(f"ERROR: {exc}")
