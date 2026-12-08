#!/usr/bin/env python3
"""Recompile saved rewrite candidates and report their original-example failures."""

import argparse
import difflib
import os
import subprocess
import tempfile
from collections import Counter
from pathlib import Path

from best_of_four_human_rewrite import validate_generation
from grpo_diagnostic import compile_source
from grpo_reference_preflight import SCORER_SHA, inputs, load, save, sha
from original_example_suite import load_suite, verified_cases
from recheck_original_examples import check_endl_cleanup, check_examples


def diagnose(folder, pid, prompt, cases, suite_root, work, problem, weights):
    generation = load(folder / "generation.json")
    if generation["problem_id"] != pid or (folder / "prompt.txt").read_text() != prompt:
        raise ValueError(f"Candidate prompt or ID changed: {folder}")
    result = {"generation_status": generation["status"], "generated_tokens": generation["generated_tokens"],
              "hit_token_limit": generation.get("hit_token_limit", False), "attempt_path": str(folder)}
    if generation["status"] != "generated":
        return dict(result, recheck_status=generation["status"], generation_error=generation.get("error")), None
    source = folder / "solution.cpp"
    if sha(source) != generation["source_sha256"]:
        raise ValueError(f"Candidate source hash mismatch: {source}")
    binary, build = compile_source(source, work, "candidate", weights)
    result.update(source_sha256=generation["source_sha256"], build=build)
    if binary is None:
        return dict(result, recheck_status=build["status"]), source.read_text()
    checks = check_examples(binary, cases, suite_root, work, problem)
    result["original_examples"] = checks
    failed = [case for case in checks if case["status"] != "sample_pass"]
    if failed:
        return dict(result, recheck_status="original_example_fail"), source.read_text()
    cleanup = check_endl_cleanup(source, build, cases, suite_root, work, problem, weights)
    result.update(recheck_status="sample_pass" if cleanup["status"] == "sample_pass" else "cleanup_failed",
                  cleanup=cleanup)
    return result, source.read_text()


def discrepancy(row):
    tests = row.get("original_examples", [])
    failures = [case for case in tests if case["status"] != "sample_pass"]
    if failures:
        return ", ".join(f"{case['number']} ({case['status']})" for case in failures)
    diagnostic = row.get("build", {}).get("compiler_error", "")
    if diagnostic:
        line = next((line for line in diagnostic.splitlines() if "error:" in line), diagnostic.splitlines()[0])
        return line.rsplit("/", 1)[-1].replace("|", "\\|")
    return ""


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ("dataset-root", "example-suite", "seeds", "sft", "refinement", "output"):
        parser.add_argument("--" + name, type=Path, required=True)
    args = parser.parse_args()
    index, _, _, metadata, audit = inputs(args.dataset_root, 1, 42)
    suite = load_suite(args.example_suite, audit)
    compiler = subprocess.check_output(["g++", "--version"], text=True).splitlines()[0]
    target = subprocess.check_output(["g++", "-dumpmachine"], text=True).strip()
    if ((compiler, target) != (metadata["compiler"]["version"], metadata["compiler"]["target"])
            or sha(Path(__file__).with_name("step1c_weighted_asm.py")) != SCORER_SHA):
        raise ValueError("Use the audited NYU host compiler and assembly scorer")
    os.sched_setaffinity(0, {min(os.sched_getaffinity(0))})
    prepared_file = args.sft / "prepared.json"
    prepared = load(prepared_file)
    contexts = prepared["validation"]
    ids = sorted(contexts)
    prepared_sha = sha(prepared_file)
    if (len(ids) != 20 or any(suite["problems"][pid]["split"] != "validation" for pid in ids)
            or prepared["example_suite_sha256"] != sha(args.example_suite)):
        raise ValueError("Expected the original 20-program validation cohort")
    adapter_sha = sha(args.sft / "training/adapter/adapter_model.safetensors")
    validate_generation(args.sft / "trained", "trained", adapter_sha, prepared_sha, ids, False)
    validate_generation(args.sft / "sampled/trained", "trained", adapter_sha, prepared_sha, ids, True)
    control_file = args.sft / "sampled/best_of_four_summary.json"
    control = load(control_file)
    if control["prepared_sha256"] != prepared_sha or sorted(control["problems"]) != ids:
        raise ValueError("Independent summary belongs to a different cohort")
    rounds = []
    for number in range(1, 4):
        folder = args.refinement / f"round-{number}"
        plan_file = folder / "prompts.json"
        plan = load(plan_file)
        run = load(folder / "trained/run_meta.json")
        report = load(folder / "evaluation.json")
        if (plan["prepared_sha256"] != prepared_sha or plan["adapter_sha256"] != adapter_sha
                or plan["control_sha256"] != sha(control_file) or plan["round"] != number
                or sorted(plan["prompts"]) != ids or sorted(report) != ids
                or run["revision_contexts_sha256"] != sha(plan_file)
                or run["adapter_weights_sha256"] != adapter_sha):
            raise ValueError(f"Refinement round {number} artifacts do not match")
        rounds.append((folder, plan["prompts"], report))

    args.output.mkdir(parents=True, exist_ok=False)
    patches = args.output / "diffs"
    patches.mkdir()
    results = {}
    headings = ["# Rewrite verification audit", "", "The runtime gates are from the original runs. "
                "The audit recompiles saved candidates and runs every original example.", ""]
    comparison = ["| Problem | Greedy | Independent 1 | Independent 2 | Independent 3 | Refinement 1 | Refinement 2 | Refinement 3 |",
                  "| --- | --- | --- | --- | --- | --- | --- | --- |"]
    details = ["", "## Per-attempt diagnostics", "",
               "| Problem | Attempt | Recorded result | CPU recheck | Failure or compiler error |",
               "| --- | --- | --- | --- | --- |"]
    for pid in ids:
        seed = contexts[pid]
        baseline = args.seeds / f"{pid}.seed.cpp"
        if sha(baseline) != seed["seed_sha256"]:
            raise ValueError(f"Seed source hash mismatch: {pid}")
        seed_text = baseline.read_text()
        cases = verified_cases(args.example_suite.parent, suite["problems"][pid])
        independent = control["problems"][pid]["trained"]
        if len(independent) != 4:
            raise ValueError(f"Missing independent candidate: {pid}")
        candidates = [("greedy", args.sft / "trained" / pid, seed["retry_prompt"], independent[0])]
        for n, (folder, plan, report) in enumerate(rounds, 1):
            candidates.append((f"independent-{n}", args.sft / "sampled/trained" / pid / f"sample-{n}",
                               seed["retry_prompt"], independent[n]))
        candidates.extend((f"refinement-{n}", folder / "trained" / pid / f"sample-{n}",
                           plan[pid]["retry_prompt"], report[pid])
                          for n, (folder, plan, report) in enumerate(rounds, 1))
        results[pid] = {}
        previous = None
        for label, folder, prompt, recorded in candidates:
            with tempfile.TemporaryDirectory(prefix="rewrite-audit-") as tmp:
                check, code = diagnose(folder, pid, prompt, cases, args.example_suite.parent, Path(tmp),
                                       index[pid], metadata["assembly"]["weights"])
            results[pid][label] = {**check, "original_result": recorded}
            if code is not None:
                against = previous if label.startswith("refinement") and previous is not None else seed_text
                diff = difflib.unified_diff(against.splitlines(keepends=True), code.splitlines(keepends=True),
                                            fromfile="previous-or-seed.cpp", tofile=f"{label}.cpp")
                (patches / f"{pid}-{label}.diff").write_text("".join(diff))
            if label == "greedy" or label.startswith("refinement"):
                previous = code
            details.append(f"| {pid} | {label} | {recorded['status']} | {check['recheck_status']} | {discrepancy(check)} |")
        comparison.append("| " + " | ".join([pid, *[item["recheck_status"] for item in results[pid].values()]]) + " |")
        print(f"{pid}: checked {len(results[pid])} saved attempts", flush=True)
    counts = Counter(row["recheck_status"] for group in results.values() for row in group.values())
    save(args.output / "rewrite_audit.json", {"candidate_count": sum(counts.values()), "counts": dict(counts),
                                            "problems": results, "example_suite_sha256": sha(args.example_suite)})
    (args.output / "rewrite_audit.md").write_text("\n".join(headings + comparison + details) + "\n")
    print(f"Audit complete: {sum(counts.values())} attempts; {dict(counts)}", flush=True)


if __name__ == "__main__":
    main()
