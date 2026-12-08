#!/usr/bin/env python3
"""Rank accepted human seeds on NYU and evaluate a 14B optimization adapter."""

import argparse
import os
import re
import subprocess
import tempfile
from pathlib import Path
from types import SimpleNamespace

from ablate_sampled_endl import replace_endl
from benchmark_grpo_runtime import benchmark_problem
from grpo_compiler_feedback import MODEL, REVISION
from grpo_pilot_validation import generate
from grpo_reference_preflight import SCORER_SHA, inputs, load, safe_path, save, sha
from grpo_reward_worker import score_completion
from optimize_human_solutions import tested_build
from original_example_suite import load_suite, training_selection, verified_cases


def rank(args, index, humans, suite, suite_path, weights):
    shortlist = load(args.shortlist / "manifest.json")
    for split in ("training", "validation"):
        ids = (training_selection(suite, 0, 42) if split == "training" else
               sorted(pid for pid, row in suite["problems"].items()
                      if row["split"] == split and row["status"] == "ready"))
        directory = args.run / split
        directory.mkdir(parents=True)
        problems = {}
        for number, pid in enumerate(ids, 1):
            cases = verified_cases(suite_path.parent, suite["problems"][pid])
            problem = index[pid]
            audited = humans[pid]["submission_id"]
            options = {audited: safe_path(args.dataset_root, f"Project_CodeNet/data/{pid}/C++/{audited}.cpp")}
            for sid, digest in shortlist[pid].items():
                if not re.fullmatch(r"s\d+", sid):
                    raise ValueError(f"Invalid submission ID for {pid}")
                source = safe_path(args.shortlist, f"{pid}/{sid}.cpp")
                if sha(source) != digest:
                    raise ValueError(f"Shortlist source changed: {pid}/{sid}")
                options[sid] = source
            with tempfile.TemporaryDirectory(prefix="optimization-seed-") as tmp:
                work = Path(tmp)
                binaries, counts, texts, statuses = {}, {}, {}, {}
                for sid, source in options.items():
                    binary, raw = tested_build(source, work, sid, cases, suite_path.parent, problem, weights)
                    statuses[sid] = raw["status"]
                    if binary is None:
                        continue
                    text = source.read_text()
                    normalized, edits = replace_endl(text)
                    score = raw
                    if edits:
                        cleaned = work / f"{sid}-normalized.cpp"
                        cleaned.write_text(normalized)
                        edited_binary, edited = tested_build(cleaned, work, sid + "-normalized", cases,
                                                             suite_path.parent, problem, weights)
                        if edited_binary is not None:
                            binary, score, text = edited_binary, edited, normalized
                    binaries[sid], counts[sid], texts[sid] = binary, score["weighted_instruction_count"], text
                if not binaries:
                    raise ValueError(f"No passing human seed: {pid}")
                _, failures, _, medians = benchmark_problem(binaries, cases, suite_path.parent, work,
                                                             problem, 3, 25, 42)
                winner = min(medians, key=lambda sid: (medians[sid]["wall_ms"], sid))
            source = directory / f"{pid}.seed.cpp"
            source.write_text(texts[winner])
            count = counts[winner]
            prompt = ("Optimize the following accepted C++17 solution. Preserve its output for every valid input. "
                      "Lower the weighted static assembly count under GCC -O3. Multiply has weight 3, "
                      "divide has weight 10, and other instructions have weight 1. "
                      "Keep runtime within 2.5% of the supplied program. Return only complete C++17 source.\n\n"
                      f"Problem statement:\n{problem['problem_statement']}\n\n"
                      f"Starting weighted instruction count: {count:g}\nStarting C++ source:\n{texts[winner]}")
            problems[pid] = {"submission_id": winner, "seed_count": count, "seed_sha256": sha(source),
                             "first_generated_tokens": 0, "retry_prompt": prompt,
                             "candidate_checks": statuses, "candidate_timings": medians,
                             "timing_failures": failures}
            if number % 20 == 0 or number == len(ids):
                print(f"{split}: ranked {number}/{len(ids)} seed groups", flush=True)
        save(directory / "manifest.json", {"split": split, "suite_sha256": sha(suite_path),
                                           "shortlist_sha256": sha(args.shortlist / "manifest.json"),
                                           "problems": problems})


def evaluate(args, index, suite, suite_path, weights):
    from collections import Counter
    from statistics import mean, median

    directory = args.seeds / "validation"
    manifest = directory / "manifest.json"
    problems = load(manifest)["problems"]
    rows = {}
    for pid, seed in problems.items():
        cases = verified_cases(suite_path.parent, suite["problems"][pid])
        source = directory / f"{pid}.seed.cpp"
        if sha(source) != seed["seed_sha256"]:
            raise ValueError(f"Validation seed changed: {pid}")
        rows[pid] = {}
        for arm in ("base", "trained"):
            folder = args.run / arm / arm / pid
            generation = load(folder / "generation.json")
            if generation["status"] != "generated":
                rows[pid][arm] = generation
                continue
            with tempfile.TemporaryDirectory(prefix="optimization-val-") as tmp:
                work = Path(tmp)
                binary, score = tested_build(source, work, "seed", cases, suite_path.parent, index[pid], weights)
                if binary is None or score["weighted_instruction_count"] != seed["seed_count"]:
                    raise ValueError(f"Validation seed did not reproduce: {pid}")
                raw = (folder / "raw_response.txt").read_text()
                result = score_completion(pid, raw, args.seeds, work, index,
                                          {pid: {"weighted_instruction_count": seed["seed_count"]}},
                                          weights, suite_path, suite, reference_binary=binary, optimization_seed=True)
                if result.get("source_sha256") != generation["source_sha256"]:
                    raise ValueError(f"Validation generation source changed: {arm}/{pid}")
                result["generated_tokens"] = generation["generated_tokens"]
                if "reward_candidate_weighted_count" in result:
                    result["count_reduction_percent"] = (
                        100 * (1 - result["reward_candidate_weighted_count"] / seed["seed_count"]))
                rows[pid][arm] = result
    summary = {}
    for arm in ("base", "trained"):
        values = [row[arm] for row in rows.values()]
        wins = [r["count_reduction_percent"] for r in values if r.get("count_reduction_percent", 0) > 0]
        summary[arm] = {"tested": len(values), "statuses": dict(Counter(r["status"] for r in values)),
                        "original_example_passes": sum(r.get("tests_total", 0) > 0 and
                                                       r.get("tests_passed") == r["tests_total"] and
                                                       r["status"] != "candidate_cleanup_failed" for r in values),
                        "verified_improvements": len(wins), "mean_reduction_on_wins": mean(wins) if wins else None,
                        "median_reduction_on_wins": median(wins) if wins else None,
                        "generated_tokens": sum(r["generated_tokens"] for r in values)}
    save(args.run / "summary.json", {"models": summary, "validation_seeds_sha256": sha(manifest), "problems": rows})
    print(summary, flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("phase", choices=["rank", "generate", "evaluate"])
    for name in ("dataset-root", "example-suite", "run"):
        parser.add_argument("--" + name, type=Path, required=True)
    for name in ("shortlist", "seeds", "adapter"):
        parser.add_argument("--" + name, type=Path)
    args = parser.parse_args()
    if args.phase == "rank" and args.shortlist is None:
        parser.error("rank requires --shortlist")
    if args.phase != "rank" and args.seeds is None:
        parser.error("generate and evaluate require --seeds")
    if args.phase == "generate" and args.adapter is None:
        parser.error("generate requires the trained --adapter")
    index, humans, _, meta, audit = inputs(args.dataset_root, 1, 42)
    suite_path = args.example_suite.resolve()
    suite = load_suite(suite_path, audit)
    if args.phase != "generate":
        compiler = subprocess.check_output(["g++", "--version"], text=True).splitlines()[0]
        target = subprocess.check_output(["g++", "-dumpmachine"], text=True).strip()
        if ((compiler, target) != (meta["compiler"]["version"], meta["compiler"]["target"])
                or sha(Path(__file__).with_name("step1c_weighted_asm.py")) != SCORER_SHA):
            raise ValueError("Use the audited NYU host compiler and assembly scorer")
        os.sched_setaffinity(0, {min(os.sched_getaffinity(0))})
    weights = meta["assembly"]["weights"]
    if args.phase == "rank":
        rank(args, index, humans, suite, suite_path, weights)
        return
    manifest_path = args.seeds / "validation" / "manifest.json"
    manifest = load(manifest_path)
    if manifest["split"] != "validation" or manifest["suite_sha256"] != sha(suite_path):
        raise ValueError("Validation seeds differ from the audited example suite")
    if args.phase == "generate":
        problems = manifest["problems"]
        for adapter in (None, args.adapter):
            method = "trained" if adapter else "base"
            cfg = SimpleNamespace(method=method, adapter=adapter, model=MODEL, revision=REVISION,
                                  max_new_tokens=4096, revision_contexts=problems, compiler_feedback=False,
                                  revision_contexts_sha256=sha(manifest_path))
            generate(cfg, index, sorted(problems), audit, args.run / method)
        return
    for arm in ("base", "trained"):
        metadata = load(args.run / arm / arm / "run_meta.json")
        if (metadata["revision_contexts_sha256"] != sha(manifest_path)
                or metadata["validation_ids"] != sorted(manifest["problems"])
                or (metadata["model"], metadata["revision"]) != (MODEL, REVISION)):
            raise ValueError(f"Validation generations changed: {arm}")
    evaluate(args, index, suite, suite_path, weights)


if __name__ == "__main__":
    main()
