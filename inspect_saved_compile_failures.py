#!/usr/bin/env python3
"""Recompile saved failures to recover GCC root diagnostics without running the programs."""

import argparse
import subprocess
import tempfile
from pathlib import Path

from grpo_diagnostic import FLAGS, compact_compiler_error
from grpo_reference_preflight import load, sha


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--first", required=True, type=Path)
    parser.add_argument("--run", required=True, type=Path)
    args = parser.parse_args()
    report = load(args.run / "summary.json")
    for pid, entry in sorted(report["cases"].items()):
        failures = [(arm, args.run / arm / "base" / pid)
                    for arm, result in entry["conditions"].items() if result["status"] == "compile_error"]
        if not failures:
            continue
        first = args.first / f"first-{entry['split']}" / "base" / pid
        initial_hash = load(first / "generation.json")["source_sha256"]
        print(f"\n{pid}")
        for label, folder in [("first", first), *failures]:
            source = (folder / "solution.cpp").resolve()
            digest = sha(source)
            if digest != load(folder / "generation.json")["source_sha256"]:
                raise ValueError(f"Saved source changed: {pid}/{label}")
            print(f"{label} (same source as first: {digest == initial_hash})")
            with tempfile.TemporaryDirectory(prefix="compile-diagnosis-") as tmp:
                assembly = Path(tmp) / "candidate.s"
                binary = Path(tmp) / "candidate"
                result = subprocess.run(["g++", *FLAGS, "-S", str(source), "-o", str(assembly)],
                                        capture_output=True, text=True, timeout=60)
                if result.returncode == 0:
                    result = subprocess.run(["g++", str(assembly), "-o", str(binary)],
                                            capture_output=True, text=True, timeout=60)
            print(compact_compiler_error(result.stderr, 1100) if result.returncode else
                  "Compilation succeeded on this host")


if __name__ == "__main__":
    main()
