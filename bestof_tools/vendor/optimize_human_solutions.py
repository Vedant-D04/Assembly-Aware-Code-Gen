#!/usr/bin/env python3
"""Matched 1.5B and 14B optimization of audited human C++ programs."""

import argparse
import os
import random
import statistics
import subprocess
import tempfile
from collections import Counter
from pathlib import Path
from types import SimpleNamespace

import step1c_weighted_asm as scorer
from ablate_sampled_endl import replace_endl
from benchmark_grpo_runtime import benchmark_problem, human_runtime_gate, paired_wall_interval
from grpo_compiler_feedback import MODEL, REVISION
from grpo_diagnostic import compile_source
from grpo_pilot_validation import generate
from grpo_reference_preflight import SCORER_SHA, inputs, load, save, safe_path, sha
from grpo_train_smoke import MODEL as SMALL_MODEL, REVISION as SMALL_REVISION
from original_example_suite import load_suite, verified_cases
from recheck_original_examples import check_examples

MODELS = {"1.5b": (SMALL_MODEL, SMALL_REVISION), "14b": (MODEL, REVISION)}


def tested_build(source, work, name, cases, suite_root, problem, weights):
    binary, result = compile_source(source, work, name, weights)
    if binary is None:
        if result["status"] == "compile_timeout":
            raise RuntimeError(f"Compilation timed out for {source}")
        return None, result
    checks = check_examples(binary, cases, suite_root, work, problem)
    passed = all(r["status"] == "sample_pass" for r in checks)
    return (binary if passed else None), {
        **result, "status": "sample_pass" if passed else "original_example_fail",
        "examples": checks,
    }


def prepare(args, index, humans, suite, suite_path, weights):
    eligible = sorted(pid for pid, item in suite["problems"].items()
                      if item["split"] == "validation" and item["status"] == "ready")
    selected = sorted(random.Random(42).sample(eligible, 20))
    references = humans
    reference_root = args.dataset_root
    scope = "historical_lowest_weighted_count"
    if args.fastest_summary:
        scope = "fastest_observed_on_jackal_native_input_recompiled_on_nyu"
        reference_root = args.fastest_source_root.resolve()
        rows = load(args.fastest_summary)["problems"]
        references = {r["problem_id"]: r["fastest_human"] for r in rows
                      if r.get("search_complete") and r.get("fastest_human")}
        # Give priority to overlap with the first 20-problem experiment.
        overlap = [pid for pid in selected if pid in references]
        rest = sorted((set(eligible) & references.keys()) - set(overlap))
        selected = overlap + random.Random(42).sample(rest, len(rest))
    args.run.mkdir(parents=True, exist_ok=False)
    problems, skipped = {}, {}
    for pid in selected:
        human = references[pid]
        source = safe_path(reference_root, f"Project_CodeNet/data/{pid}/C++/{human['submission_id']}.cpp")
        if args.fastest_summary and not source.is_file():
            skipped[pid] = "missing_transferred_source"
            continue
        cases = verified_cases(suite_path.parent, suite["problems"][pid])
        with tempfile.TemporaryDirectory(prefix="human-opt-seed-") as tmp:
            work = Path(tmp)
            binary, raw = tested_build(source, work, "raw", cases, suite_path.parent, index[pid], weights)
            if args.fastest_summary and binary is None:
                skipped[pid] = raw["status"]
                continue
            if binary is None or (not args.fastest_summary and
                                  raw["weighted_instruction_count"] != float(human["weighted_instruction_count"])):
                raise ValueError(f"Audited human reference did not reproduce: {pid}")
            normalized, edits = replace_endl(source.read_text())
            seed = args.run / f"{pid}.seed.cpp"
            seed.write_text(normalized)
            baseline = raw
            if edits:
                binary, baseline = tested_build(seed, work, "normalized", cases, suite_path.parent, index[pid], weights)
                if binary is None:
                    seed.write_bytes(source.read_bytes())
                    baseline, edits = raw, 0
        count = baseline["weighted_instruction_count"]
        prompt = (
            "Optimize the following accepted C++17 solution. Preserve its output for every valid input. "
            "The primary goal is to lower the weighted static assembly count under GCC -O3. "
            "Multiply has weight 3, divide has weight 10, and other instructions have weight 1. "
            "Keep execution time competitive with the supplied program. Return only complete C++17 source.\n\n"
            f"Problem statement:\n{index[pid]['problem_statement']}\n\n"
            f"Starting weighted instruction count: {count:g}\nStarting C++ source:\n{seed.read_text()}"
        )
        problems[pid] = {"retry_prompt": prompt, "first_generated_tokens": 0, "submission_id": human["submission_id"],
                         "original_count": raw["weighted_instruction_count"], "seed_count": count,
                         "seed_sha256": sha(seed), "source_sha256": sha(source), "retained_endl_edits": edits}
        print(f"{pid}: human {human['submission_id']}, raw count {raw['weighted_instruction_count']:g}, seed count {count:g}")
        if len(problems) == 20:
            break
    if not problems:
        raise ValueError("No passing human starting programs found")
    save(args.run / "manifest.json", {"suite_sha256": sha(suite_path), "problems": problems,
                                     "split": "validation", "seed": 42, "models": MODELS, "reference_scope": scope,
                                     "fastest_summary_sha256": sha(args.fastest_summary) if args.fastest_summary else None,
                                     "skipped_references": skipped})
    print(f"Prepared {len(problems)} verified starting programs; source scope {scope}; skipped {skipped}")


def prepare_candidate(args, label, pid, saved, work, cases, root, problem, weights):
    folder = args.run / "generation" / label / "base" / pid
    generated = load(folder / "generation.json")
    result = {"submission_id": saved["submission_id"], "raw_human_count": saved["original_count"],
              "starting_count": saved["seed_count"], "generated_tokens": generated["generated_tokens"],
              "outcome": generated["status"]}
    if generated["status"] != "generated":
        return None, None, result
    candidate = folder / "solution.cpp"
    if sha(candidate) != generated["source_sha256"]:
        raise ValueError(f"Saved source changed: {pid}")
    binary, raw = tested_build(candidate, work, label + "-raw", cases, root, problem, weights)
    result.update(raw_candidate=raw, outcome=raw["status"])
    if binary is None:
        return None, None, result
    text, edits = replace_endl(candidate.read_text())
    cleaned = raw
    if edits:
        source = work / (label + "-normalized.cpp")
        source.write_text(text)
        binary, cleaned = tested_build(source, work, label + "-cleaned", cases, root, problem, weights)
        if binary is None:
            return None, None, {**result, "outcome": "candidate_cleanup_failed", "cleaned_candidate": cleaned}
    count = cleaned["weighted_instruction_count"]
    reduction = 100 * (saved["seed_count"] - count) / saved["seed_count"]
    return binary, text, {**result, "cleaned_count": count, "count_reduction_percent": reduction,
                          "cleanup_edits": edits}


def measure(args, pid, saved, index, suite, suite_path, weights, seed):
    initial = args.run / f"{pid}.seed.cpp"
    if sha(initial) != saved["seed_sha256"]:
        raise ValueError(f"Saved starting source changed: {pid}")
    cases = verified_cases(suite_path.parent, suite["problems"][pid])
    root, problem = suite_path.parent, index[pid]
    results = {}
    with tempfile.TemporaryDirectory(prefix="human-opt-test-") as tmp:
        work = Path(tmp)
        human, human_score = tested_build(initial, work, "human", cases, root, problem, weights)
        if human is None or human_score["weighted_instruction_count"] != saved["seed_count"]:
            raise ValueError(f"Starting program did not reproduce: {pid}")
        binaries = {"human": human, "same_binary_control": human}
        texts = {}
        for label in MODELS:
            binary, text, results[label] = prepare_candidate(args, label, pid, saved, work, cases, root, problem, weights)
            if binary is not None:
                binaries[label], texts[label] = binary, text
        raw_timings, failures, blocks, _ = benchmark_problem(
            binaries, cases, root, work, problem, 3, 25, seed)
        save(args.run / "runtime" / f"{pid}.json", {"measurements": raw_timings, "failures": failures})
        if not failures.keys() & {"human", "same_binary_control"}:
            control_ratio, control_ci = paired_wall_interval(blocks, "human", "same_binary_control", seed)
            results["same_binary_control"] = {"ratio": control_ratio, "paired_interval_95": control_ci}
        for label, text in texts.items():
            result = results[label]
            if failures.keys() & {"human", label}:
                result.update(outcome="timing_recheck_failed", timing_failures={m: failures[m] for m in ("human", label) if m in failures})
                continue
            ratio, ci = paired_wall_interval(blocks, "human", label, seed)
            gate = human_runtime_gate(ci)
            result.update(wall_time_ratio=ratio, speedup=1 / ratio, paired_interval_95=ci,
                          runtime_gate=gate, reliably_faster=ci[1] < 1)
            if result["count_reduction_percent"] <= 0:
                result["outcome"] = "no_count_reduction"
            elif gate == "clears":
                accepted = args.run / "verified" / label / f"{pid}.cpp"
                accepted.parent.mkdir(parents=True, exist_ok=True)
                accepted.write_text(text)
                result.update(outcome="verified_improvement", verified_source_sha256=sha(accepted))
            else:
                result["outcome"] = "runtime_regression" if gate == "rejected" else "timing_inconclusive"
        if not failures.keys() & MODELS.keys() and MODELS.keys() <= binaries.keys():
            ratio, ci = paired_wall_interval(blocks, "1.5b", "14b", seed)
            results["paired_model_wall_time"] = {"ratio_14b_over_1_5b": ratio, "paired_interval_95": ci}
    return results


def summarize(rows):
    verified = [r["count_reduction_percent"] for r in rows if r["outcome"] == "verified_improvement"]
    speedups = [r["speedup"] for r in rows if "speedup" in r]
    return {"outcomes": dict(Counter(r["outcome"] for r in rows)),
            "passing_raw_candidates": sum(r.get("raw_candidate", {}).get("status") == "sample_pass" for r in rows),
            "passing_after_cleanup": sum("cleaned_count" in r for r in rows),
            "lower_count_pairs": sum(r.get("count_reduction_percent", 0) > 0 for r in rows),
            "runtime_pairs": len(speedups), "reliably_faster": sum(r.get("reliably_faster", False) for r in rows),
            "lower_count_and_reliably_faster": sum(r.get("count_reduction_percent", 0) > 0 and r.get("reliably_faster", False) for r in rows),
            "mean_verified_reduction_percent": statistics.mean(verified) if verified else None,
            "median_verified_reduction_percent": statistics.median(verified) if verified else None,
            "median_speedup_on_timed_candidates": statistics.median(speedups) if speedups else None,
            "generated_tokens": sum(r["generated_tokens"] for r in rows)}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("phase", choices=["prepare", "generate", "evaluate"])
    parser.add_argument("--model-size", choices=MODELS)
    parser.add_argument("--fastest-summary", type=Path)
    parser.add_argument("--fastest-source-root", type=Path)
    for name in ("dataset-root", "example-suite", "run"):
        parser.add_argument("--" + name, type=Path, required=True)
    args = parser.parse_args()
    if args.phase == "generate" and not args.model_size:
        parser.error("generate requires --model-size")
    if bool(args.fastest_summary) != bool(args.fastest_source_root):
        parser.error("--fastest-summary and --fastest-source-root are used together")
    args.dataset_root = args.dataset_root.resolve()
    index, humans, _, meta, audit = inputs(args.dataset_root, 1, 42)
    suite_path = args.example_suite.resolve()
    suite = load_suite(suite_path, audit)
    weights = meta["assembly"]["weights"]
    manifest = args.run / "manifest.json"
    if args.phase != "generate":
        compiler = subprocess.check_output(["g++", "--version"], text=True).splitlines()[0]
        target = subprocess.check_output(["g++", "-dumpmachine"], text=True).strip()
        if ((compiler, target) != (meta["compiler"]["version"], meta["compiler"]["target"])
                or sha(Path(scorer.__file__)) != SCORER_SHA):
            raise ValueError("Use the audited NYU host compiler and scorer")
    if args.phase == "prepare":
        prepare(args, index, humans, suite, suite_path, weights)
        return
    prepared = load(manifest)
    if prepared["suite_sha256"] != sha(suite_path):
        raise ValueError("Prepared example suite changed")
    problems = prepared["problems"]
    if args.phase == "generate":
        model, revision = MODELS[args.model_size]
        cfg = SimpleNamespace(method="base", adapter=None, model=model, revision=revision, max_new_tokens=4096,
                              revision_contexts=problems, revision_contexts_sha256=sha(manifest), compiler_feedback=False)
        generate(cfg, index, sorted(problems), audit, args.run / "generation" / args.model_size)
        return
    for label, model in MODELS.items():
        gen = load(args.run / "generation" / label / "base/run_meta.json")
        if (gen["revision_contexts_sha256"] != sha(manifest) or gen["validation_ids"] != sorted(problems)
                or (gen["model"], gen["revision"]) != model):
            raise ValueError(f"Saved generations do not match the prepared cohort: {label}")
    os.sched_setaffinity(0, {min(os.sched_getaffinity(0))})
    (args.run / "runtime").mkdir(exist_ok=True)
    rows = {}
    for number, (pid, saved) in enumerate(sorted(problems.items()), 1):
        rows[pid] = measure(args, pid, saved, index, suite, suite_path, weights, 42 + number)
        for label in MODELS:
            print(pid, label, rows[pid][label]["outcome"], rows[pid][label].get("count_reduction_percent", ""), flush=True)
    methods = {m: summarize([row[m] for row in rows.values()]) for m in MODELS}
    for label, result in methods.items():
        print(label, result)
    common = [row for row in rows.values() if all("cleaned_count" in row[m] for m in MODELS)]
    paired = {"count": len(common), "median_count_reduction_percent_vs_human": {
        m: statistics.median(row[m]["count_reduction_percent"] for row in common) if common else None
        for m in MODELS}}
    print("Shared passes after cleanup:", paired)
    summary = {"problems": len(rows), "models": methods, "shared_passing_comparison": paired,
               "reference_scope": prepared.get("reference_scope", "historical_lowest_weighted_count"),
               "skipped_references": prepared.get("skipped_references", {}), "per_problem": rows}
    save(args.run / "summary.json", summary)
    print(f"Saved {args.run / 'summary.json'}")


if __name__ == "__main__":
    main()
