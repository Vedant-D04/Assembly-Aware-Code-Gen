#!/usr/bin/env python3
"""Prepare matched first attempts and one-revision prompts for 14B GRPO."""

import argparse
import os
import subprocess
import tempfile
from pathlib import Path
from types import SimpleNamespace

from grpo_diagnostic import compile_source, compact_compiler_error
from grpo_pilot_validation import generate
from grpo_reference_preflight import SCORER_SHA, inputs, load, safe_path, save, sha
from grpo_reward_worker import score_completion
from original_example_suite import load_suite, training_selection, verified_cases
from step2_qwen14b_baseline import PROMPT

MODEL = "Qwen/Qwen2.5-Coder-14B-Instruct"
REVISION = "aedcc2d42b622764e023cf882b6652e646b95671"
TOKEN_BUDGET = 1536


def revision_prompts(statement, first, feedback):
    prompt = (PROMPT.format(statement=statement) + "\n\nPrevious attempt:\n" + first
              + "\n\nReview the previous attempt. Return the complete C++17 solution only. "
                "Preserve correctness and avoid unnecessary instructions.")
    return {"retry_prompt": prompt, "feedback_prompt": prompt + "\n\nEvaluator feedback:\n" + feedback}


def feedback_text(result, cases, suite_root, work):
    status = result["status"]
    if status == "invalid_output":
        return "The previous response did not contain a complete C++ program."
    if status == "compile_error":
        error = compact_compiler_error(result.get("compiler_error", ""), 1600).replace(str(work) + "/", "")
        return "Compilation failed:\n" + error
    failures = [c for c in result.get("example_results", []) if c["status"] != "sample_pass"]
    if failures:
        failed = failures[0]
        case = next(c for c in cases if c["number"] == failed["number"])
        text = safe_path(suite_root, case["input_path"]).read_text(errors="replace")[:700]
        return (f"Original example {failed['number']} failed ({failed['status']}).\nInput:\n{text}\n"
                f"Expected:\n{failed.get('expected_excerpt', '')[:700]}\n"
                f"Observed:\n{failed.get('actual_excerpt', '')[:700]}")
    if status == "sample_pass" or "runtime_gate" in result:
        return (f"The previous answer passed {result['tests_passed']}/{result['tests_total']} original examples. "
                f"Raw weighted assembly count: {result['weighted_instruction_count']:g}. "
                f"Runtime gate: {result.get('runtime_gate', status)}.")
    return f"Evaluation result: {status}."


def prepare_contexts(args, index, humans, selected, meta, suite_path, suite):
    compiler = subprocess.check_output(["g++", "--version"], text=True).splitlines()[0]
    target = subprocess.check_output(["g++", "-dumpmachine"], text=True).strip()
    if ((compiler, target) != (meta["compiler"]["version"], meta["compiler"]["target"])
            or sha(Path(__file__).with_name("step1c_weighted_asm.py")) != SCORER_SHA):
        raise ValueError("Use the audited NYU host compiler and assembly scorer")
    first = args.first / "base"
    generation = load(first / "run_meta.json")
    if (generation["model"], generation["revision"], generation["max_new_tokens"], generation["validation_ids"]) != (
            MODEL, REVISION, TOKEN_BUDGET, selected):
        raise ValueError("First attempts differ from the planned cohort or pinned model")
    cpu = min(os.sched_getaffinity(0))
    os.sched_setaffinity(0, {cpu})
    weights = meta["assembly"]["weights"]
    contexts = {}
    for number, pid in enumerate(selected, 1):
        folder = first / pid
        record = load(folder / "generation.json")
        if record["status"] not in {"generated", "invalid_output"}:
            raise ValueError(f"First-attempt generation failed for {pid}: {record['status']}")
        text = (folder / "raw_response.txt").read_text()
        if record["status"] == "generated" and sha(folder / "solution.cpp") != record["source_sha256"]:
            raise ValueError(f"Saved first-attempt source changed: {pid}")
        cases = verified_cases(suite_path.parent, suite["problems"][pid])
        with tempfile.TemporaryDirectory(prefix="feedback-first-") as tmp:
            work = Path(tmp)
            human = humans[pid]
            source = safe_path(args.dataset_root, f"Project_CodeNet/data/{pid}/C++/{human['submission_id']}.cpp")
            binary, score = compile_source(source, work, "human", weights)
            if binary is None or score["weighted_instruction_count"] != float(human["weighted_instruction_count"]):
                raise ValueError(f"Human reference count does not reproduce: {pid}")
            result = score_completion(pid, text, args.dataset_root, work, index, humans, weights,
                                      suite_path, suite, alpha=0.0, reference_binary=binary)
            if record["status"] == "generated" and result.get("source_sha256") != record["source_sha256"]:
                raise ValueError(f"First-attempt text and source differ: {pid}")
            feedback = feedback_text(result, cases, suite_path.parent, work)
        contexts[pid] = {**revision_prompts(index[pid]["problem_statement"], text, feedback),
                         "first_generated_tokens": record["generated_tokens"], "first_evaluation": result}
        print(f"First attempt {number}/{len(selected)} {pid}: {result['status']}", flush=True)
    args.output.parent.mkdir(parents=True, exist_ok=True)
    save(args.output, {"split": args.split, "first_budget": TOKEN_BUDGET, "suite_sha256": sha(suite_path),
                       "model": MODEL, "revision": REVISION, "problems": contexts})


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("phase", choices=["first", "prepare", "retry", "feedback"])
    parser.add_argument("--split", choices=["training", "validation"], required=True)
    for flag in ("dataset-root", "example-suite", "output"):
        parser.add_argument("--" + flag, type=Path, required=True)
    parser.add_argument("--first", type=Path)
    parser.add_argument("--contexts", type=Path)
    parser.add_argument("--adapter", type=Path)
    args = parser.parse_args()
    if args.phase == "prepare" and not args.first:
        parser.error("prepare requires --first")
    if args.phase in {"retry", "feedback"} and (args.split != "validation" or not args.contexts):
        parser.error("Revision generation requires validation contexts")
    if args.adapter and args.phase != "feedback":
        parser.error("The revision adapter requires the feedback condition")
    args.dataset_root = args.dataset_root.resolve()
    index, humans, _, meta, audit = inputs(args.dataset_root, 1, 42)
    suite_path = args.example_suite.resolve()
    suite = load_suite(suite_path, audit)
    selected = (training_selection(suite, 64, 42) if args.split == "training"
                else sorted(load(audit / "split_manifest.json")["validation"]["problems"]))
    if args.phase == "prepare":
        prepare_contexts(args, index, humans, selected, meta, suite_path, suite)
        return
    cfg = SimpleNamespace(method="trained" if args.adapter else "base", adapter=args.adapter,
                          model=MODEL, revision=REVISION, max_new_tokens=TOKEN_BUDGET)
    if args.contexts:
        contexts = load(args.contexts)
        if (contexts["split"] != args.split or set(contexts["problems"]) != set(selected)
                or contexts["suite_sha256"] != sha(suite_path) or contexts["first_budget"] != TOKEN_BUDGET
                or (contexts["model"], contexts["revision"]) != (MODEL, REVISION)):
            raise ValueError("Revision contexts differ from the audited configuration")
        cfg.revision_contexts = contexts["problems"]
        cfg.revision_contexts_sha256 = sha(args.contexts)
        cfg.compiler_feedback = args.phase == "feedback"
    generate(cfg, index, selected, audit, args.output)


if __name__ == "__main__":
    main()
