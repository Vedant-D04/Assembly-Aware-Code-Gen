#!/usr/bin/env python3
"""
Step 1b: Assembly Audit — compile, verify, and count assembly instructions for
every accepted C++ submission in data/accepted_manifest.jsonl.

For each accepted submission in the manifest:
  1. Compiles to assembly (-S) and executable using GNU GCC
  2. Counts static assembly instructions (code-size proxy, NOT runtime)
  3. Runs executable against all verified test cases from data/data_prep_index.jsonl
  4. Appends result record to data/asm_audit.jsonl

Usage:
  python3 step1b_asm_audit.py                          # defaults using data/accepted_manifest.jsonl
  python3 step1b_asm_audit.py --workers 16              # use 16 parallel CPU workers
  python3 step1b_asm_audit.py --resume                 # resume from partial run
  python3 step1b_asm_audit.py --limit 1000             # test first 1000 submissions
"""

import argparse
import json
import os
import re
import resource
import subprocess
import sys
import tempfile
from multiprocessing import Pool
from pathlib import Path

# ----------------------------------------------------------------- config
CXXFLAGS = ["-std=c++17", "-O3", "-fno-asynchronous-unwind-tables"]
MAX_SOURCE_BYTES = 50_000       # skip absurdly large submissions
COMPILE_TIMEOUT = 60            # seconds
RUN_TIMEOUT_FACTOR = 2.0        # multiplier on problem time_limit
MAX_OUTPUT_BYTES = 2_000_000    # truncate stdout beyond this

# ----------------------------------------------------------------- asm counting
LABEL_RE = re.compile(r"^\s*[A-Za-z_.$][\w.$@]*:\s*")


def count_instructions(asm_text):
    """
    Count real machine instructions in GCC assembly output.
    Excludes: labels, directives (lines starting with '.'), comments, blank lines.
    Includes: all emitted functions.
    """
    n = 0
    for line in asm_text.splitlines():
        line = line.split("#", 1)[0]            # strip comments
        while True:
            m = LABEL_RE.match(line)
            if not m:
                break
            line = line[m.end():]
        line = line.strip()
        if line and line[0] != ".":
            n += 1
    return n


# ----------------------------------------------------------------- toolchain check
def check_toolchain():
    """Verify g++ is GNU GCC, not Apple Clang. Exit if not."""
    try:
        ver = subprocess.run(
            ["g++", "--version"], capture_output=True, text=True, timeout=10
        ).stdout
        machine = subprocess.run(
            ["g++", "-dumpmachine"], capture_output=True, text=True, timeout=10
        ).stdout.strip()
    except FileNotFoundError:
        sys.exit("ERROR: g++ not found on PATH.")

    low = ver.lower()
    if "clang" in low or "apple" in low:
        sys.exit(
            f"ERROR: g++ is Apple Clang, not GNU GCC.\n"
            f"  Detected: {ver.splitlines()[0]}\n"
            f"  Target:   {machine}\n"
            f"GNU GCC is required for consistent instruction counts.\n"
            f"Please run on your Linux server with GCC."
        )

    info = {
        "compiler": ver.splitlines()[0],
        "target": machine,
        "flags": CXXFLAGS,
        "note": "Unweighted static instruction count (code-size proxy)",
    }
    print(f"Compiler: {info['compiler']}")
    print(f"Target:   {info['target']}")
    print(f"Flags:    {' '.join(CXXFLAGS)}")
    return info


# ----------------------------------------------------------------- execution sandbox
def _limiter(cpu_s):
    """Pre-exec function to set CPU time limit."""
    def f():
        try:
            resource.setrlimit(resource.RLIMIT_CPU, (cpu_s, cpu_s))
        except Exception:
            pass
    return f


def run_binary(exe_path, input_text, timeout_s, cwd):
    """Run a compiled binary with given input; return stdout or None on failure."""
    try:
        p = subprocess.run(
            [str(exe_path)],
            input=input_text.encode(),
            capture_output=True,
            timeout=timeout_s,
            cwd=cwd,
            preexec_fn=_limiter(int(timeout_s) + 2),
        )
    except (subprocess.TimeoutExpired, OSError):
        return None
    if p.returncode != 0 or len(p.stdout) > MAX_OUTPUT_BYTES:
        return None
    return p.stdout.decode(errors="replace")


def norm(s):
    """Normalize output for comparison: strip trailing whitespace per line."""
    return "\n".join(l.rstrip() for l in s.strip().splitlines())


# ----------------------------------------------------------------- worker globals
G = {}


def init_worker(cfg):
    G.update(cfg)


def process_submission(job):
    """
    Compile one .cpp submission, count instructions, and check correctness.
    """
    pid, sid, src_rel_path, tests, time_limit_ms = job
    root = Path(G["root"])
    src_path = root / src_rel_path

    result = {
        "problem_id": pid,
        "submission_id": sid,
        "source_path": str(src_rel_path),
        "assembly_path": None,
        "instruction_count": None,
        "compilation_status": "failure",
        "correctness_status": "untested",
        "tests_passed": 0,
        "tests_total": len(tests),
    }

    if not src_path.exists() or src_path.stat().st_size > MAX_SOURCE_BYTES:
        result["compilation_status"] = "skipped_too_large" if src_path.exists() else "source_missing"
        return result

    with tempfile.TemporaryDirectory() as td:
        work = Path(td)
        asm_file = work / f"{sid}.s"
        exe_file = work / sid

        # --- Compile to assembly ---
        try:
            r = subprocess.run(
                ["g++", *CXXFLAGS, "-S", str(src_path), "-o", str(asm_file)],
                capture_output=True, timeout=COMPILE_TIMEOUT,
            )
            if r.returncode != 0:
                result["compilation_status"] = "compile_error"
                return result
        except subprocess.TimeoutExpired:
            result["compilation_status"] = "compile_timeout"
            return result

        # --- Count instructions ---
        asm_text = asm_file.read_text(errors="replace")
        result["instruction_count"] = count_instructions(asm_text)

        # --- Link executable ---
        try:
            r = subprocess.run(
                ["g++", str(asm_file), "-o", str(exe_file)],
                capture_output=True, timeout=COMPILE_TIMEOUT,
            )
            if r.returncode != 0:
                result["compilation_status"] = "link_error"
                return result
        except subprocess.TimeoutExpired:
            result["compilation_status"] = "link_timeout"
            return result

        result["compilation_status"] = "success"

        # --- Check correctness against all test cases ---
        timeout_s = min(max(time_limit_ms / 1000 * RUN_TIMEOUT_FACTOR, 2.0), 15.0)
        passed = 0
        all_correct = True

        for test in tests:
            inp_path = root / test["input_path"]
            out_path = root / test["output_path"]
            if not inp_path.exists() or not out_path.exists():
                all_correct = False
                continue

            input_text = inp_path.read_text(errors="replace")
            expected = norm(out_path.read_text(errors="replace"))
            actual = run_binary(exe_file, input_text, timeout_s, work)

            if actual is not None and norm(actual) == expected:
                passed += 1
            else:
                all_correct = False

        result["tests_passed"] = passed
        if passed == len(tests) and len(tests) > 0:
            result["correctness_status"] = "correct"
        elif passed > 0:
            result["correctness_status"] = "partial"
        else:
            result["correctness_status"] = "incorrect"

    return result


# ----------------------------------------------------------------- main
def main():
    ap = argparse.ArgumentParser(description="Compile, verify, and audit instruction counts for manifest")
    ap.add_argument("--root", default=".", help="Project root (default: current dir)")
    ap.add_argument("--manifest", default="data/accepted_manifest.jsonl", help="Path to manifest JSONL")
    ap.add_argument("--workers", type=int, default=max(1, (os.cpu_count() or 2) - 1))
    ap.add_argument("--limit", type=int, default=0, help="Limit number of submissions (0=all)")
    ap.add_argument("--resume", action="store_true", help="Resume from existing partial output")
    a = ap.parse_args()

    root = Path(a.root).resolve()
    manifest_file = root / a.manifest
    index_file = root / "data" / "data_prep_index.jsonl"
    output_file = root / "data" / "asm_audit.jsonl"

    if not index_file.exists():
        sys.exit(f"ERROR: {index_file} not found.")

    if not manifest_file.exists():
        sys.exit(f"ERROR: Manifest file {manifest_file} not found. Run extract_accepted_manifest.py first.")

    # --- Verify toolchain ---
    toolchain = check_toolchain()

    # --- Load problem test cases index ---
    prob_tests = {}
    with open(index_file) as f:
        for line in f:
            if line.strip():
                prob = json.loads(line)
                prob_tests[prob["problem_id"]] = {
                    "tests": prob["public_tests"] + prob["private_tests"],
                    "time_limit": prob.get("time_limit", 2000),
                }

    print(f"Loaded test suites for {len(prob_tests)} problems from {index_file}")

    # --- Resume support ---
    done_keys = set()
    if a.resume and output_file.exists():
        with open(output_file) as f:
            for line in f:
                if line.strip():
                    r = json.loads(line)
                    done_keys.add((r["problem_id"], r["submission_id"]))
        print(f"Resuming: {len(done_keys)} submissions already processed")

    # --- Load jobs from manifest ---
    jobs = []
    with open(manifest_file) as f:
        for line in f:
            if not line.strip():
                continue
            rec = json.loads(line)
            pid = rec["problem_id"]
            sid = rec["submission_id"]
            src_path = rec["source_path"]

            if (pid, sid) in done_keys:
                continue

            if pid in prob_tests:
                pinfo = prob_tests[pid]
                jobs.append((pid, sid, src_path, pinfo["tests"], pinfo["time_limit"]))

    print(f"Submissions to process from manifest: {len(jobs)}")
    if a.limit > 0:
        jobs = jobs[:a.limit]
        print(f"Limited run to {len(jobs)} submissions")

    if not jobs:
        print("Nothing to do.")
        return

    # --- Save toolchain metadata ---
    meta_file = root / "data" / "asm_audit_meta.json"
    meta_file.write_text(json.dumps({
        "toolchain": toolchain,
        "total_submissions": len(jobs),
    }, indent=2))

    # --- Process with parallel pool ---
    cfg = {"root": str(root)}
    mode = "a" if a.resume else "w"
    completed = 0
    correct_count = 0

    with Pool(a.workers, initializer=init_worker, initargs=(cfg,)) as pool, \
         open(output_file, mode) as out:

        for result in pool.imap_unordered(process_submission, jobs):
            out.write(json.dumps(result) + "\n")
            out.flush()

            completed += 1
            if result["correctness_status"] == "correct":
                correct_count += 1

            if completed % 1000 == 0 or completed == len(jobs):
                print(f"  Processed {completed}/{len(jobs)} | Correct: {correct_count}")

    print(f"\nDone! Audited {completed} submissions.")
    print(f"  Passed all test cases: {correct_count}")
    print(f"  Output saved to: {output_file}")


if __name__ == "__main__":
    main()
