#!/usr/bin/env python3
"""Recheck passing pilot programs after replacing cout endl insertions."""
import argparse
import math
import re
import subprocess
import tempfile
from pathlib import Path

from grpo_diagnostic import candidate_dir, compile_source, run_once
from grpo_reference_preflight import SCORER_SHA, inputs, load, save, sha
from original_example_suite import load_suite, verified_cases
import step1c_weighted_asm as scorer


CPP_TOKENS = re.compile(
    r'R"(?P<delimiter>[^\s\\()]{0,16})\(.*?\)(?P=delimiter)"'
    r'|/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\])*"'
    r"|'(?:\\.|[^'\\])*'|(?P<endl><<[ \t]*(?:std::)?endl\b(?=[ \t]*(?:;|<<)))",
    re.DOTALL,
)
OUTPUT_START = re.compile(r"(?<![\w:.>])(?:std::)?cout\s*<<")


def replace_endl(source):
    # Search executable text for cout and endl, preserving the original spans.
    masked = list(source)
    tokens = list(CPP_TOKENS.finditer(source))
    for token in tokens:
        if token["endl"] is None:
            masked[token.start():token.end()] = [" "] * len(token[0])
    code = "".join(masked)
    edits = []
    for token in tokens:
        if token["endl"] is not None:
            prefix = re.split(r"[;{}]", code[:token.start()])[-1]
            if OUTPUT_START.search(prefix):
                edits.append(token.span())
    for start, end in reversed(edits):
        source = source[:start] + r"<< '\n'" + source[end:]
    return source, len(edits)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ("run", "dataset-root", "example-suite", "output"):
        parser.add_argument("--" + name, required=True, type=Path)
    args = parser.parse_args()
    index, _, _, meta, audit = inputs(args.dataset_root.resolve(), 1, 42)
    suite_path = args.example_suite.resolve()
    suite = load_suite(suite_path, audit)
    report = load(args.run / "summary.json")
    if report["configuration"]["example_suite_sha256"] != sha(suite_path):
        raise ValueError("Example manifest differs from the pilot")
    compiler = subprocess.check_output(["g++", "--version"], text=True).splitlines()[0]
    target = subprocess.check_output(["g++", "-dumpmachine"], text=True).strip()
    if (compiler, target) != (meta["compiler"]["version"], meta["compiler"]["target"]):
        raise ValueError("Use the audited NYU compiler from the host terminal")
    if sha(Path(scorer.__file__)) != SCORER_SHA:
        raise ValueError("Weighted scorer hash mismatch")
    args.output.mkdir(parents=True, exist_ok=False)
    result = {"source_summary_sha256": sha(args.run / "summary.json"),
              "example_suite_sha256": sha(suite_path), "compiler": compiler,
              "target": target, "methods": {}}
    with tempfile.TemporaryDirectory(prefix="sampled-endl-") as tmp:
        work = Path(tmp)
        for method, arm in report["results"].items():
            groups = {}
            for pid, attempts in arm["problems"].items():
                passing = [row for row in attempts if row["status"] == "sample_pass"]
                raw_counts = sorted({r["weighted_instruction_count"] for r in passing})
                if len(raw_counts) < 2:
                    continue
                cases = verified_cases(suite_path.parent, suite["problems"][pid])
                timeout = float(index[pid]["time_limit"]) / 1000
                memory = max(64, math.ceil(float(index[pid].get("memory_limit", 262144)) / 1024))
                rows = []
                for row in passing:
                    source = candidate_dir(args.run / method, pid, row["candidate"]) / "solution.cpp"
                    if sha(source) != row["source_sha256"]:
                        raise ValueError(f"Source changed: {source}")
                    _, original = compile_source(source, work, "original", meta["assembly"]["weights"])
                    if original.get("weighted_instruction_count") != row["weighted_instruction_count"]:
                        raise ValueError(f"Original score did not reproduce: {source}")
                    rewritten, edits = replace_endl(source.read_text())
                    variant = work / "cleaned.cpp"
                    variant.write_text(rewritten)
                    binary, score = compile_source(variant, work, "cleaned", meta["assembly"]["weights"])
                    checks = [] if binary is None else [
                        dict(number=case["number"], **run_once(binary, case, suite_path.parent, work, timeout, memory))
                        for case in cases
                    ]
                    passed = len(checks) == len(cases) and all(c["status"] == "sample_pass" for c in checks)
                    rows.append({"candidate": row["candidate"], "original_count": row["weighted_instruction_count"],
                                 "edits": edits, "cleaned_pass": passed, "compile": score, "examples": checks})
                cleaned = sorted({r["compile"]["weighted_instruction_count"] for r in rows if r["cleaned_pass"]})
                complete = all(r["cleaned_pass"] for r in rows)
                groups[pid] = {"raw_counts": raw_counts, "cleaned_counts": cleaned,
                               "outcome": ("gap_remains" if len(cleaned) > 1 else "gap_disappears") if complete else "inconclusive",
                               "candidates": rows}
                print(f"{method}/{pid}: {raw_counts} -> {cleaned}; {groups[pid]['outcome']}", flush=True)
            result["methods"][method] = {"groups": groups, "validation_problems": len(arm["problems"])}
            for outcome in ("gap_remains", "gap_disappears", "inconclusive"):
                n = sum(g["outcome"] == outcome for g in groups.values())
                result["methods"][method][outcome] = n
                print(f"{method}: {outcome} {n}/{len(groups)} raw varied groups", flush=True)
    save(args.output / "summary.json", result)
    print(f"Saved {args.output / 'summary.json'}")


if __name__ == "__main__":
    main()
