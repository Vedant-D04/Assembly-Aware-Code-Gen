#!/usr/bin/env python3
"""Shortlist up to two local source windows per audited human training seed."""

import argparse
import re
import shlex
import subprocess
import tempfile
from collections import Counter, defaultdict
from pathlib import Path

from grpo_reference_preflight import SCORER_SHA, inputs, load, safe_path, save, sha
from original_example_suite import load_suite, training_selection
from step1c_weighted_asm import FLAGS, score_assembly


def mapped_instructions(assembly, source, weights):
    source_files = set()
    lines = defaultdict(list)
    source_line = None
    for raw in assembly.splitlines():
        line = raw.strip()
        if line.startswith(".file") and re.match(r"^\.file\s+\d+\s", line):
            fields = shlex.split(line)
            if any(Path(name).name == source.name for name in fields[2:4]):
                source_files.add(int(fields[1]))
        elif line.startswith(".loc") and re.match(r"^\.loc\s+\d+\s+\d+", line):
            _, file_id, number, *_ = line.split()
            source_line = int(number) if int(file_id) in source_files else None
        elif source_line and score_assembly(line, weights)[0]:
            lines[source_line].append(line)
    return lines


def gcc_remarks(text, source):
    remarks = defaultdict(list)
    for line in text.splitlines():
        match = re.match(r"^(.+?):(\d+):\d+: missed: (.+)$", line)
        if match and Path(match[1]).name == source.name:
            number, message = int(match[2]), match[3]
            if message not in remarks[number]:
                remarks[number].append(message)
    return remarks


def shortlist(lines, remarks, source_text, weights):
    source_lines = source_text.splitlines()
    scores = {number: score_assembly("\n".join(ops), weights)[1] for number, ops in lines.items()}
    points = [n for n in lines.keys() | remarks.keys() if 1 <= n <= len(source_lines)]
    regions = []
    targeted = {n for n, messages in remarks.items() if any(
        re.search(r"vectoriz|alias|dependen|inlin|unroll|loop", message, re.I)
        for message in messages
    )}
    for point in sorted(points, key=lambda n: (n not in targeted, -scores.get(n, 0), n)):
        start, end = max(1, point - 8), min(len(source_lines), point + 8)
        if any(start <= row["end_line"] and row["start_line"] <= end for row in regions):
            continue
        ops = [op for n in range(start, end + 1) for op in lines.get(n, [])]
        _, mapped_count, mnemonics = score_assembly("\n".join(ops), weights)
        regions.append({
            "anchor_line": point, "start_line": start, "end_line": end,
            "selection_evidence": "gcc_missed_remark" if point in remarks else "static_assembly_footprint",
            "source_excerpt": "\n".join(source_lines[start - 1:end]),
            "gcc_remarks": [{"line": n, "message": msg} for n in range(start, end + 1)
                            for msg in remarks.get(n, [])][:10],
            "mapped_weighted_count": mapped_count,
            "mapped_mnemonics": Counter(mnemonics).most_common(12),
            "anchor_assembly_excerpt": lines.get(point, [])[:20],
        })
        if len(regions) == 2:
            break
    return regions


def scan(source, work, weights, expected_count):
    baseline = work / "baseline.s"
    mapped = work / "mapped.s"
    remarks = work / "remarks.txt"
    subprocess.run(["g++", *FLAGS, "-S", str(source), "-o", str(baseline)], check=True, timeout=120)
    _, count, _ = score_assembly(baseline.read_text(), weights)
    if count != expected_count:
        raise ValueError(f"Ranked seed count did not reproduce: {source.name}: {count} versus {expected_count}")
    subprocess.run(["g++", *FLAGS, "-g", f"-fopt-info-missed={remarks}", "-S",
                    str(source), "-o", str(mapped)], check=True, timeout=120)
    assembly = mapped.read_text()
    instructions = mapped_instructions(assembly, source, weights)
    missed = gcc_remarks(remarks.read_text() if remarks.exists() else "", source)
    return {
        "baseline_weighted_count": count,
        "debug_assembly_weighted_count": score_assembly(assembly, weights)[1],
        "mapped_source_lines": len(instructions),
        "gcc_missed_remark_lines": len(missed),
        "regions": shortlist(instructions, missed, source.read_text(), weights),
    }


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ("dataset-root", "example-suite", "seed-manifest", "output"):
        parser.add_argument("--" + name, type=Path, required=True)
    args = parser.parse_args()
    _, _, _, metadata, audit = inputs(args.dataset_root.resolve(), 1, 42)
    suite = load_suite(args.example_suite, audit)
    selected = training_selection(suite, 0, 42)
    manifest = load(args.seed_manifest)
    seeds = manifest["problems"]
    if (manifest["split"] != "training" or manifest["suite_sha256"] != sha(args.example_suite)
            or set(seeds) != set(selected)):
        raise ValueError("Ranked seeds differ from the audited training split")
    compiler = subprocess.check_output(["g++", "--version"], text=True).splitlines()[0]
    target = subprocess.check_output(["g++", "-dumpmachine"], text=True).strip()
    if ((compiler, target) != (metadata["compiler"]["version"], metadata["compiler"]["target"])
            or sha(Path(__file__).with_name("step1c_weighted_asm.py")) != SCORER_SHA):
        raise ValueError("Use the audited NYU host compiler and assembly scorer")
    args.output.mkdir(parents=True, exist_ok=False)
    weights = metadata["assembly"]["weights"]
    results = {}
    for number, pid in enumerate(selected, 1):
        seed = seeds[pid]
        source = safe_path(args.seed_manifest.parent, f"{pid}.seed.cpp")
        if sha(source) != seed["seed_sha256"]:
            raise ValueError(f"Ranked seed changed: {pid}")
        with tempfile.TemporaryDirectory(prefix="optimization-scan-") as tmp:
            row = scan(source, Path(tmp), weights, seed["seed_count"])
        results[pid] = {"submission_id": seed["submission_id"], "seed_sha256": seed["seed_sha256"], **row}
        if number % 20 == 0 or number == len(selected):
            print(f"Scanned {number}/{len(selected)} seeds", flush=True)
    evidence = Counter(r["selection_evidence"] for row in results.values() for r in row["regions"])
    summary = {"training_seeds": len(results),
               "seeds_with_regions": sum(bool(row["regions"]) for row in results.values()),
               "seeds_with_any_source_mapping": sum(bool(row["mapped_source_lines"]) for row in results.values()),
               "regions_by_evidence": dict(evidence)}
    save(args.output / "regions.json", {"split": "training", "scope": "unverified_candidate_regions",
                                       "seed_manifest_sha256": sha(args.seed_manifest),
                                       "example_suite_sha256": sha(args.example_suite),
                                       "compiler": compiler, "target": target, "flags": FLAGS,
                                       "summary": summary, "problems": results})
    print(summary)
    print(f"Saved {args.output / 'regions.json'}")


if __name__ == "__main__":
    main()
