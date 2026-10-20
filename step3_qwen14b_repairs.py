#!/usr/bin/env python3
"""Analyze original failures and test conservative compilation repairs on copies.

Use --prepare-only on any machine to inspect diffs. Run without that option on
the original Linux/GCC server to compile, test, and score repaired solutions.
No model or GPU is loaded. Original baseline files are never modified.
"""

import argparse
import csv
import difflib
import fcntl
import hashlib
import json
import re
import subprocess
import sys
from collections import Counter
from concurrent.futures import ProcessPoolExecutor, as_completed
from pathlib import Path

from step2_qwen14b_baseline import atomic_json, comparison_stats, digest, evaluate
from step1c_weighted_asm import FLAGS, records

# These edits match the inspected 14B outputs. They supply declarations or
# resolve C++ typing/syntax; they do not add missing algorithmic helpers.
SPECIFIC_EDITS = {
    "p00784": [("vector<vector<char>> reservation(5, vector<char>(n));", "vector<string> reservation(5, string(n, ' '));")],
    "p01293": [("determineWinner(trick, trump);", "determineWinner(trick, trump[0]);")],
    "p01682": [("int parseTerm(const string& str, int& pos) {", "int parseExpr(const string& str, int& pos);\n\nint parseTerm(const string& str, int& pos) {")],
    "p02361": [("graph[s].emplace_back(t, d);", "graph[s].push_back(Edge{t, d});")],
    "p02366": [("int time = 0;", "int dfs_time = 0;"), ("++time;", "++dfs_time;")],
    "p02683": [("vector<array<int, M>> dp(MAX_MASK, array<int, M>{0});", "vector<vector<int>> dp(MAX_MASK, vector<int>(M, 0));")],
    "p02738": [("long long modInverse(long long a, int p) {", "long long power(long long base, int exp, int mod);\n\nlong long modInverse(long long a, int p) {")],
    "p02971": [("*max_element(A.begin(), A.end())", "*std::max_element(A.begin(), A.end())")],
    "p03588": [("max(current_score, score)", "max<long long>(current_score, score)")],
    "p03649": [("*max_element(a.begin(), a.end())", "*std::max_element(a.begin(), a.end())")],
    "p03654": [("    size[node] = 1;", "    ::size[node] = 1;"),
               ("            size[node] += size[child.first];", "            ::size[node] += ::size[child.first];"),
               ("            if (size[child.first] > maxChildSize) {", "            if (::size[child.first] > maxChildSize) {"),
               ("                maxChildSize = size[child.first];", "                maxChildSize = ::size[child.first];")],
    "p03775": [("std::min(min_digits, std::max(digits_A, digits_B))", "std::min<long long>(min_digits, std::max(digits_A, digits_B))")],
    "p03837": [("graph[a].emplace_back(b, c);", "graph[a].push_back(Edge{b, c});"),
               ("graph[b].emplace_back(a, c);", "graph[b].push_back(Edge{a, c});")],
    "p03955": [("if (grid[0][j] != grid[2][N - 1 - j]) ||", "if (grid[0][j] != grid[2][N - 1 - j] ||")],
}
RECURSIVE_FIND = {"p00392", "p03452", "p03508", "p03921", "p04034"}
MISSING_HEADERS = {
    "accumulate": "numeric", "iota": "numeric", "lcm": "numeric", "gcd": "numeric",
    "INT_MAX": "climits", "INT_MIN": "climits", "LLONG_MAX": "climits",
    "memset": "cstring", "stack": "stack", "priority_queue": "queue",
    "function": "functional", "reverse": "algorithm", "sort": "algorithm",
    "max_element": "algorithm", "count": "algorithm", "istringstream": "sstream",
}
UNRESOLVED = {
    "p02005": "Compares numeric density with a string; intended state/logic is unclear.",
    "p02932": "Modular inverse calls nonexistent three-argument pow; needs a new modular-power implementation, not just a declaration.",
    "p03332": "Calls nCr with no implementation; adding algorithmic code exceeds mechanical repair.",
    "p03414": "Missing comp snapshot/state; intended before/after SCC comparison needs review.",
    "p03458": "Uses y after discarding it from stored coordinates; needs data-flow changes.",
    "p03460": "Uses y after discarding it from stored coordinates; needs data-flow changes.",
    "p03702": "Uses an undefined loop index while altering health values; intended update semantics are unclear.",
    "p03824": "Uses undeclared centroid_depth state; initialization and algorithm need review.",
    "p03993": "Uses an undefined index inside a different loop; substituting a variable would guess intended logic.",
}


def propose_repair(pid, source, error):
    if pid in UNRESOLVED:
        return source, [], UNRESOLVED[pid]
    categories = []
    headers = set()
    for symbol, header in MISSING_HEADERS.items():
        # Require a diagnostic about this exact symbol, rather than its presence
        # in source snippets or generic compiler text such as 'In function'.
        mentioned = re.search(r"[\u2018'](?:std::)?" + re.escape(symbol) + r"[\u2019'][^\n]*(?:not declared|not a member)", error)
        if symbol == "istringstream" and "istringstream" in error and "incomplete type" in error:
            mentioned = True
        if mentioned and not re.search(r"#\s*include\s*[<\"]" + header + r"[>\"]", source):
            headers.add(header)
    if pid in RECURSIVE_FIND:
        pattern = r"auto find\s*=\s*\[&\]\(int ([a-z]+)\)(?:\s*->\s*int)?\s*\{"
        source, count = re.subn(pattern, lambda m: "std::function<int(int)> find = [&](int " + m[1] + ") -> int {", source)
        if count != 1:
            raise ValueError(f"{pid}: recursive-lambda repair does not match exactly once")
        headers.add("functional")
        categories.append("recursive_lambda_declaration")
    for old, new in SPECIFIC_EDITS.get(pid, []):
        if source.count(old) != 1:
            raise ValueError(f"{pid}: inspected repair no longer matches exactly once: {old}")
        source = source.replace(old, new, 1)
    if pid in SPECIFIC_EDITS:
        categories.append("local_declaration_type_or_syntax")
    if pid == "p00784":
        headers.add("string")
    if pid == "p03221":
        headers.add("sstream")
    missing = [h for h in sorted(headers) if not re.search(r"#\s*include\s*[<\"]" + h + r"[>\"]", source)]
    if missing:
        source = "".join(f"#include <{h}>\n" for h in missing) + source
        categories.append("missing_headers:" + ",".join(missing))
    return source, categories, "" if categories else "No conservative matching repair rule; manual review required."


def load_baseline(baseline):
    result = {}
    for path in sorted((baseline / "problems").glob("*/result.json")):
        row = json.loads(path.read_text())
        if row["problem_id"] in result:
            raise ValueError(f"Duplicate problem: {row['problem_id']}")
        result[row["problem_id"]] = row
    if not result:
        raise ValueError(f"No baseline results found: {baseline}")
    return result


def write_reports(output, rows, plans):
    statuses = Counter(r["status"] for r in rows.values())
    test_kinds = Counter()
    for row in rows.values():
        test_kinds.update({t["status"] for t in row.get("test_results", []) if t["status"] != "passed"})
    repaired = []
    for plan in plans:
        path = output / "problems" / plan["problem_id"] / "result.json"
        if path.exists():
            repaired.append(json.loads(path.read_text()))
    fixed_compilation = sum(r["status"] in {"correct", "incorrect"} for r in repaired)
    fixed_correct = sum(r["status"] == "correct" for r in repaired)
    correct = statuses.get("correct", 0)
    repaired_by_id = {r["problem_id"]: r for r in repaired}
    combined = [repaired_by_id.get(pid, row) for pid, row in rows.items()]
    report = {
        "original_total": len(rows), "original_status_counts": dict(statuses),
        "original_correctness_percent": 100 * correct / len(rows),
        "test_failure_problem_counts_overlapping": dict(test_kinds),
        "compile_errors": statuses.get("compile_error", 0),
        "repair_candidates": sum(bool(p["changed"]) for p in plans),
        "unresolved_compile_errors": sum(not p["changed"] for p in plans),
        "repair_attempts_completed": len(repaired),
        "repair_status_counts": dict(Counter(r["status"] for r in repaired)),
        "compile_errors_resolved": fixed_compilation, "new_correct_after_repair": fixed_correct,
        "correct_total_after_tested_repairs": correct + fixed_correct,
        "correctness_percent_after_tested_repairs": 100 * (correct + fixed_correct) / len(rows),
        "all_compile_errors_fixed_and_correct_upper_bound_percent": 100 * (correct + statuses.get("compile_error", 0)) / len(rows),
        "original_correct_efficiency": comparison_stats(list(rows.values())),
        "after_repair_correct_efficiency": comparison_stats(combined),
        "note": "Original results unchanged. Only committed repair retests contribute to results after repair. Failure-type counts overlap by problem.",
    }
    atomic_json(output / "summary.json", report)
    with (output / "compilation_failures.csv").open("w", newline="") as handle:
        fields = ["problem_id", "repair_proposed", "categories", "unresolved_reason", "repair_status", "tests_passed", "tests_total"]
        writer = csv.DictWriter(handle, fieldnames=fields)
        writer.writeheader()
        lookup = {r["problem_id"]: r for r in repaired}
        for plan in plans:
            row = lookup.get(plan["problem_id"], {})
            writer.writerow({"problem_id": plan["problem_id"], "repair_proposed": plan["changed"],
                             "categories": ";".join(plan["categories"]), "unresolved_reason": plan["unresolved_reason"],
                             "repair_status": row.get("status", "not_tested"),
                             "tests_passed": row.get("tests_passed", ""), "tests_total": row.get("tests_total", "")})
    print(json.dumps(report, indent=2), flush=True)


def test_one(job):
    source, row, root, weights, original = job
    result = evaluate(Path(source), row, Path(root), weights)
    result.update(problem_id=row["problem_id"], original_status="compile_error", repair_evaluation=True)
    if result["status"] == "correct":
        qwen = result["weighted_instruction_count"]
        human = original["human_best_weighted_count"]
        result.update(human_best_weighted_count=human, qwen_minus_human=qwen - human,
                      headroom_percent=100 * (qwen - human) / qwen if qwen else None)
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--root", type=Path, default=Path(__file__).resolve().parent)
    parser.add_argument("--baseline", type=Path, default=Path("data/qwen14b_baseline"))
    parser.add_argument("--output", type=Path, default=Path("data/qwen14b_repairs"))
    parser.add_argument("--prepare-only", action="store_true")
    parser.add_argument("--workers", type=int, default=4)
    args = parser.parse_args()
    root = args.root.resolve()
    baseline, output = [(root / path).resolve() for path in (args.baseline, args.output)]
    if baseline == output or baseline in output.parents or output in baseline.parents:
        parser.error("Baseline and repair output must be separate, non-nested directories")
    if args.workers < 1:
        parser.error("workers must be positive")
    rows = load_baseline(baseline)
    meta_path = baseline / "run_meta.json"
    metadata = json.loads(meta_path.read_text())
    output.mkdir(parents=True, exist_ok=True)
    lock = (output / ".lock").open("w")
    try:
        fcntl.flock(lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
    except BlockingIOError:
        parser.error("Another repair run is already using this output")
    input_hashes = {pid: digest(baseline / "problems" / pid / "result.json") for pid in rows}
    source_hashes = {pid: digest(baseline / "problems" / pid / "solution.cpp")
                     for pid, row in rows.items() if row["status"] == "compile_error"}
    repair_meta = {"baseline_metadata_sha256": digest(meta_path), "results_sha256": input_hashes,
                   "compile_failure_sources_sha256": source_hashes, "repair_script_sha256": digest(Path(__file__)),
                   "evaluator_sha256": digest(Path(__file__).with_name("step2_qwen14b_baseline.py")),
                   "scorer_sha256": digest(Path(__file__).with_name("step1c_weighted_asm.py"))}
    saved_meta = output / "repair_meta.json"
    if saved_meta.exists() and json.loads(saved_meta.read_text()) != repair_meta:
        parser.error("Repair inputs or code changed; use a new --output")
    atomic_json(saved_meta, repair_meta)
    plans = []
    for pid, row in rows.items():
        if row["status"] != "compile_error":
            continue
        original = (baseline / "problems" / pid / "solution.cpp").read_text()
        repaired, categories, reason = propose_repair(pid, original, row.get("compiler_error", ""))
        directory = output / "problems" / pid
        directory.mkdir(parents=True, exist_ok=True)
        changed = repaired != original
        plan = {"problem_id": pid, "changed": changed, "categories": categories, "unresolved_reason": reason,
                "original_sha256": source_hashes[pid]}
        plans.append(plan)
        atomic_json(directory / "plan.json", plan)
        if changed:
            (directory / "solution.cpp").write_text(repaired)
            (directory / "repair.diff").write_text("".join(difflib.unified_diff(
                original.splitlines(True), repaired.splitlines(True), fromfile="original.cpp", tofile="repaired.cpp")))
    write_reports(output, rows, plans)
    if args.prepare_only:
        print("Prepared copies and diffs only. No compilation or correctness retest performed.")
        return
    compiler = subprocess.run(["g++", "--version"], capture_output=True, text=True, timeout=10, check=True).stdout.splitlines()[0]
    target = subprocess.run(["g++", "-dumpmachine"], capture_output=True, text=True, timeout=10, check=True).stdout.strip()
    if compiler != metadata["compiler"] or target != metadata["target"] or FLAGS != metadata["flags"]:
        parser.error("Run on the original GNU GCC server; compiler/version/target/flags must match baseline")
    index_path = root / "data/data_prep_index.jsonl"
    if digest(index_path) != metadata["index_sha256"] or repair_meta["scorer_sha256"] != metadata["scorer_sha256"]:
        parser.error("Problem index or weighted scorer differs from baseline")
    index = {row["problem_id"]: row for row in records(index_path)}
    tests_hash = hashlib.sha256()
    for pid in sorted(rows):
        for test in index[pid]["public_tests"] + index[pid]["private_tests"]:
            for key in ("input_path", "output_path"):
                tests_hash.update(test[key].encode())
                tests_hash.update(digest(root / test[key]).encode())
    if tests_hash.hexdigest() != metadata["tests_sha256"]:
        parser.error("Test files differ from baseline; use the original suite for this repair comparison")
    jobs = []
    for plan in plans:
        pid = plan["problem_id"]
        directory = output / "problems" / pid
        if plan["changed"] and not (directory / "result.json").exists():
            jobs.append((str(directory / "solution.cpp"), index[pid], str(root), metadata["weights"], rows[pid]))
    with ProcessPoolExecutor(max_workers=args.workers) as executor:
        for future in as_completed([executor.submit(test_one, job) for job in jobs]):
            result = future.result()
            atomic_json(output / "problems" / result["problem_id"] / "result.json", result)
            print(f"{result['problem_id']}: {result['status']} ({result['tests_passed']}/{result['tests_total']})", flush=True)
    write_reports(output, rows, plans)


if __name__ == "__main__":
    try:
        main()
    except (OSError, ValueError, KeyError, subprocess.SubprocessError) as exc:
        sys.exit(f"ERROR: {exc}")
