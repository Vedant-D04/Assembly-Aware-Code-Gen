#!/usr/bin/env python3
"""Compare diagnostic-only and reference-assisted repair of saved compile failures."""

import argparse
import json
import os
import re
import statistics
import subprocess
import tempfile
from collections import Counter
from pathlib import Path
from types import SimpleNamespace

from ablate_sampled_endl import CPP_TOKENS, replace_endl
from grpo_compiler_feedback import MODEL, REVISION, TOKEN_BUDGET
from grpo_diagnostic import compile_source, compact_compiler_error
from grpo_pilot_validation import generate
from grpo_reference_preflight import SCORER_SHA, inputs, load, safe_path, save, sha
from grpo_reward_worker import score_completion
from original_example_suite import load_suite, verified_cases
from recheck_original_examples import check_endl_cleanup, check_examples
from step1c_weighted_asm import MUL, DIV, score_assembly
from step2_qwen14b_baseline import PROMPT, normalize

ARMS = ("diagnostic", "reference")
GUIDED_ARMS = ("reference", "guided")
SPLITS = ("training", "validation")


def checked_reference(root, pid, human, work, cases, suite_root, problem, weights):
    source = safe_path(root, f"Project_CodeNet/data/{pid}/C++/{human['submission_id']}.cpp")
    binary, score = compile_source(source, work, "reference", weights)
    if binary is None or score["weighted_instruction_count"] != float(human["weighted_instruction_count"]):
        raise ValueError(f"Human source score does not reproduce: {pid}")
    if any(c["status"] != "sample_pass" for c in check_examples(binary, cases, suite_root, work, problem)):
        raise ValueError(f"Human source fails the original suite: {pid}")
    clean = check_endl_cleanup(source, score, cases, suite_root, work, problem, weights)
    if clean["status"] != "sample_pass":
        raise ValueError(f"Human cleanup failed: {pid}")
    text, edits = replace_endl(source.read_text())
    asm = work / ("cleaned.s" if edits else "reference.s")
    _, count, hist = score_assembly(asm.read_text(), weights)
    if count != clean["weighted_instruction_count"]:
        raise ValueError(f"Assembly hint count mismatch: {pid}")
    return binary, clean, text, sum(n for m, n in hist.items() if MUL.fullmatch(m)), sum(
        n for m, n in hist.items() if DIV.fullmatch(m))


def optimization_hint(reference, divisions):
    masked = CPP_TOKENS.sub(lambda match: match[0] if match["endl"] else
                            "".join("\n" if c == "\n" else " " for c in match[0]), reference)
    lines = reference.splitlines()
    patterns = [
        (r"\b(?:pow|sort|stable_sort)\s*\(",
         "Check whether this operation needs to be general-purpose for the stated constraints."),
        (r"\b(?:resize|reserve|push_back|emplace_back)\s*\(",
         "Check whether this container operation or stored intermediate data is necessary."),
    ]
    if divisions:
        patterns.insert(0, (r"(?<![*/])[/%](?![/*])",
                            "Check whether this arithmetic can be simplified while preserving integer semantics. "
                            "The emitted code contains division, though it may come from another line."))
    for pattern, suggestion in patterns:
        for number, line in enumerate(masked.splitlines(), 1):
            if not line.lstrip().startswith("#") and re.search(pattern, line):
                return f"Reference line {number}: {lines[number - 1].strip()[:160]}\n{suggestion}"
    return "Trace the reference's main computation and look for one redundant operation or temporary."


def make_prompts(statement, current, error, reference, count, mul, div):
    diagnostic = (PROMPT.format(statement=statement) + "\nPrevious attempt:\n" + current
                  + "\nCompiler diagnostic:\n" + error
                  + "\nProduce a complete C++17 program that passes the examples. "
                    "When possible, use fewer weighted assembly instructions while preserving runtime.")
    assisted = (diagnostic + "\n\nAudited working reference:\n" + reference
                + f"\nThe reference compiles to {count:g} weighted instructions, including {mul} multiplies "
                  f"and {div} divides. Multiply costs 3, divide costs 10, other instructions cost 1. "
                   "Use the reference to understand the algorithm and seek a verified improvement.")
    guided = (assisted.replace("Return only the complete C++17 source code.",
                               "Use the output format specified at the end of this prompt.", 1)
              + "\n\nOptimization hint:\n" + optimization_hint(reference, div)
              + "\nBefore writing code, state one small change you intend to try and what behavior it must preserve. "
                "Keep the plan to two short sentences. Then put the entire C++17 program in one fenced cpp block. "
                "If you cannot justify a safe change, favor a correct repair.")
    return {"retry_prompt": diagnostic, "feedback_prompt": assisted, "guided_prompt": guided}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("phase", choices=("prepare", "generate", "evaluate"))
    for name in ("dataset-root", "example-suite", "previous", "run"):
        parser.add_argument("--" + name, type=Path, required=True)
    parser.add_argument("--arm", choices=("diagnostic", "reference", "guided"))
    parser.add_argument("--compare-guided", action="store_true")
    args = parser.parse_args()
    arms = GUIDED_ARMS if args.compare_guided else ARMS
    if args.phase == "generate" and args.arm not in arms:
        parser.error(f"generate requires --arm from {arms}")
    root, suite_path = args.dataset_root.resolve(), args.example_suite.resolve()
    index, humans, _, metadata, audit = inputs(root, 1, 42)
    suite = load_suite(suite_path, audit)
    weights = metadata["assembly"]["weights"]
    if args.phase != "generate":
        compiler = subprocess.check_output(["g++", "--version"], text=True).splitlines()[0]
        target = subprocess.check_output(["g++", "-dumpmachine"], text=True).strip()
        if ((compiler, target) != (metadata["compiler"]["version"], metadata["compiler"]["target"])
                or sha(Path(__file__).with_name("step1c_weighted_asm.py")) != SCORER_SHA):
            raise ValueError("Use the audited compiler and scorer on the NYU host")
        os.sched_setaffinity(0, {min(os.sched_getaffinity(0))})
    manifest = args.run / "repair-contexts.json"
    if args.phase == "prepare":
        args.run.mkdir(parents=True, exist_ok=False)
        contexts = {}
        for split in SPLITS:
            prior = load(args.previous / f"{split}-contexts.json")
            if (prior["split"] != split or prior["suite_sha256"] != sha(suite_path)
                    or (prior["model"], prior["revision"]) != (MODEL, REVISION)):
                raise ValueError(f"Unexpected prior cohort: {split}")
            for pid, value in sorted(prior["problems"].items()):
                if value["first_evaluation"]["status"] != "compile_error":
                    continue
                if pid in contexts or suite["problems"][pid]["split"] != split:
                    raise ValueError(f"Unexpected split for {pid}")
                folder = args.previous / f"first-{split}" / "base" / pid
                first = load(folder / "generation.json")
                source = folder / "solution.cpp"
                if sha(source) != first["source_sha256"] or sha(source) != value["first_evaluation"]["source_sha256"]:
                    raise ValueError(f"Saved first attempt changed: {pid}")
                cases = verified_cases(suite_path.parent, suite["problems"][pid])
                with tempfile.TemporaryDirectory() as tmp:
                    _, clean, human_code, mul, div = checked_reference(root, pid, humans[pid], Path(tmp),
                                                                      cases, suite_path.parent, index[pid], weights)
                diagnostic = value["first_evaluation"]["compiler_error"]
                if not any(": error:" in line or ": fatal error:" in line for line in diagnostic.splitlines()):
                    with tempfile.TemporaryDirectory() as tmp:
                        _, refreshed = compile_source(source, Path(tmp), "failed_attempt", weights)
                    if refreshed["status"] != "compile_error":
                        raise ValueError(f"Recorded compile failure did not reproduce: {pid}")
                    diagnostic = refreshed["compiler_error"]
                error = compact_compiler_error(diagnostic, 1600)
                contexts[pid] = {**make_prompts(index[pid]["problem_statement"], source.read_text(), error,
                                                human_code, clean["weighted_instruction_count"], mul, div),
                                 "split": split, "first_generated_tokens": first["generated_tokens"]}
        if not contexts:
            raise ValueError("No saved compile failures found")
        save(manifest, {"suite_sha256": sha(suite_path), "problems": contexts, "arms": list(arms)})
        print("Compile failures selected:", dict(Counter(row["split"] for row in contexts.values())))
        return
    saved = load(manifest)
    contexts = saved["problems"]
    if saved["suite_sha256"] != sha(suite_path) or tuple(saved.get("arms", ARMS)) != arms:
        raise ValueError("The example suite or repair comparison changed after preparation")
    if args.phase == "generate":
        prompts = ({pid: {**row, "feedback_prompt": row["guided_prompt"]} for pid, row in contexts.items()}
                   if args.arm == "guided" else contexts)
        config = SimpleNamespace(method="base", adapter=None, model=MODEL, revision=REVISION,
                                 max_new_tokens=TOKEN_BUDGET, revision_contexts=prompts,
                                 revision_contexts_sha256=sha(manifest), compiler_feedback=args.arm != "diagnostic",
                                 revision_variant=args.arm)
        generate(config, index, sorted(contexts), audit, args.run / args.arm)
        return
    targets = []
    summary = {"scope": "assisted_compile_failure_subset_original_examples", "cases": {}}
    for arm in arms:
        meta = load(args.run / arm / "base/run_meta.json")
        if (meta["validation_ids"] != sorted(contexts) or meta["revision_contexts_sha256"] != sha(manifest)
                or meta["compiler_feedback"] != (arm != "diagnostic") or meta.get("revision_variant", arm) != arm
                or (meta["model"], meta["revision"]) != (MODEL, REVISION)):
            raise ValueError(f"Generation configuration differs for {arm}")
    for pid, context in sorted(contexts.items()):
        cases = verified_cases(suite_path.parent, suite["problems"][pid])
        results = {}
        with tempfile.TemporaryDirectory() as temp:
            work = Path(temp)
            human_binary, clean, human_code, _, _ = checked_reference(root, pid, humans[pid], work, cases,
                                                                      suite_path.parent, index[pid], weights)
            for arm in arms:
                folder = args.run / arm / "base" / pid
                generation = load(folder / "generation.json")
                result = {"status": generation["status"], "exact_cleanup_adjusted_copy": False,
                          "fewer_weighted_instructions": False, "eligible_training_target": False}
                if generation["status"] in {"generated", "invalid_output"}:
                    text = (folder / "raw_response.txt").read_text()
                    result.update(score_completion(pid, text, root, work, index, humans, weights, suite_path, suite,
                                                   reference_binary=human_binary, cleaned_human=clean))
                    if generation["status"] == "generated" and result["source_sha256"] != generation["source_sha256"]:
                        raise ValueError(f"Revision changed: {pid}/{arm}")
                result["total_generated_tokens"] = generation["total_generated_tokens"]
                if result["status"] == "sample_pass" and result["assembly_reward_basis"] == "cleanup_adjusted":
                    rewritten, _ = replace_endl((folder / "solution.cpp").read_text())
                    result["exact_cleanup_adjusted_copy"] = normalize(rewritten) == normalize(human_code)
                    result["fewer_weighted_instructions"] = result["reward_candidate_weighted_count"] < result["reward_human_weighted_count"]
                    result["weighted_reduction_percent"] = 100 * (
                        1 - result["reward_candidate_weighted_count"] / result["reward_human_weighted_count"])
                    if context["split"] == "training" and arm != "diagnostic" and not result["exact_cleanup_adjusted_copy"] and result["runtime_gate"] == "clears":
                        result["eligible_training_target"] = True
                        targets.append({"problem_id": pid, "arm": arm, "prompt": PROMPT.format(statement=index[pid]["problem_statement"]),
                                        "solution": rewritten, "lower_weighted_count": result["fewer_weighted_instructions"]})
                results[arm] = result
                print(context["split"], pid, arm, result["status"], flush=True)
        summary["cases"][pid] = {"split": context["split"], "conditions": results}
    summary["per_split"] = {}
    for split in SPLITS:
        selected = [r["conditions"] for r in summary["cases"].values() if r["split"] == split]
        summary["per_split"][split] = {}
        for arm in arms:
            rows = [r[arm] for r in selected]
            wins = [r["weighted_reduction_percent"] for r in rows
                    if r["fewer_weighted_instructions"] and r.get("runtime_gate") == "clears"]
            stats = {"outcomes": dict(Counter(r["status"] for r in rows)),
                     "exact_cleanup_adjusted_copies": sum(r["exact_cleanup_adjusted_copy"] for r in rows),
                     "lower_weighted_count_and_runtime_clears": len(wins),
                     "median_reduction_on_verified_wins_percent": statistics.median(wins) if wins else None,
                     "total_generated_tokens": sum(r["total_generated_tokens"] for r in rows),
                     "training_targets": sum(r["eligible_training_target"] for r in rows)}
            summary["per_split"][split][arm] = stats
            print(split, arm, stats)
    save(args.run / "summary.json", summary)
    (args.run / "training_targets.jsonl").write_text("".join(json.dumps(row) + "\n" for row in targets))
    print(f"Saved {args.run / 'summary.json'}")


if __name__ == "__main__":
    main()
