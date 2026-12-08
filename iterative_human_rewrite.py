#!/usr/bin/env python3
"""Compare three feedback-guided retries with three independent samples."""

import argparse
import os
import subprocess
import tempfile
from pathlib import Path
from types import SimpleNamespace

from best_of_four_human_rewrite import summarize, validate_generation, verify_candidate
from grpo_reference_preflight import SCORER_SHA, inputs, load, save, sha
from optimize_human_solutions import tested_build
from original_example_suite import load_suite, verified_cases
from sampled_rewrite_generation import generate_samples
from sft_human_rewrites_pilot import GEN_TOKENS, MODEL, REVISION, VALIDATION_PROBLEMS

ROUNDS = 3


def feedback(result, seed_count):
    status = result["status"]
    if status == "compile_error":
        return "The rewrite failed to compile. GCC reported:\n" + str(result.get("compiler_error", ""))[:1800]
    if status == "original_example_fail":
        failures = [f"example {case['number']} ({case['status']})"
                    for case in result.get("examples", []) if case["status"] != "sample_pass"]
        return "The rewrite failed the original examples. " + ", ".join(failures)
    if status == "response_truncated":
        return "The previous output reached the token limit. Return a complete program within the output budget."
    if status == "cleanup_failed":
        return "The candidate passed before newline cleanup, but the normalized program did not pass."
    if not result.get("passes_original_examples", False):
        return f"The verifier did not accept the previous rewrite ({status})."
    count = result.get("weighted_count", seed_count)
    message = f"The rewrite passed every original example. Weighted count: {count:g}; starting count: {seed_count:g}."
    gate = result.get("runtime_gate")
    if gate:
        message += f" Runtime gate: {gate}."
    return message


def previous_program(folder):
    record = load(folder / "generation.json")
    source = folder / "solution.cpp"
    if record["status"] == "generated":
        if sha(source) != record["source_sha256"]:
            raise ValueError(f"Previous rewrite changed: {folder}")
        return source.read_text()
    return None


def revision_prompt(original, previous, result, seed_count):
    history = f"Previous C++ rewrite:\n{previous}" if previous else "The previous attempt yielded no complete C++ rewrite."
    return (original.rstrip() + "\n\n" + history + "\n\nVerifier feedback:\n" + feedback(result, seed_count)
            + "\n\nRevise your previous attempt or start from the accepted C++ seed. "
            "Preserve the required behavior and implement the instruction-count objective and runtime constraint. "
            "Return only one complete C++17 program.")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("phase", choices=("prepare", "generate", "evaluate"))
    parser.add_argument("--round", type=int, choices=range(1, ROUNDS + 1), required=True)
    for name in ("dataset-root", "example-suite", "seeds", "sft", "run"):
        parser.add_argument("--" + name, type=Path, required=True)
    args = parser.parse_args()
    index, _, _, metadata, audit = inputs(args.dataset_root, 1, 42)
    suite_path = args.example_suite
    suite = load_suite(suite_path, audit)
    prepared_file = args.sft / "prepared.json"
    prepared = load(prepared_file)
    prepared_sha = sha(prepared_file)
    contexts = prepared["validation"]
    ids = sorted(contexts)
    adapter = args.sft / "training/adapter"
    adapter_sha = sha(adapter / "adapter_model.safetensors")
    if (prepared["example_suite_sha256"] != sha(suite_path) or len(ids) != VALIDATION_PROBLEMS
            or prepared["split_manifest_sha256"] != sha(audit / "split_manifest.json")
            or any(suite["problems"][pid]["split"] != "validation" for pid in ids)):
        raise ValueError("Expected the original validation cohort")
    validate_generation(args.sft / "trained", "trained", adapter_sha, prepared_sha, ids, False)
    validate_generation(args.sft / "sampled/trained", "trained", adapter_sha, prepared_sha, ids, True)
    control_file = args.sft / "sampled/best_of_four_summary.json"
    control = load(control_file)
    if control["prepared_sha256"] != prepared_sha or set(control["problems"]) != set(ids):
        raise ValueError("Independent-sample control does not match the cohort")
    if any(len(row["trained"]) != ROUNDS + 1 for row in control["problems"].values()):
        raise ValueError("Expected four independent-sampling candidates per problem")

    round_dir = args.run / f"round-{args.round}"
    plan_file = round_dir / "prompts.json"
    fingerprints = {"prepared_sha256": prepared_sha, "adapter_sha256": adapter_sha,
                    "control_sha256": sha(control_file), "round": args.round}
    if args.phase == "prepare":
        round_dir.mkdir(parents=True, exist_ok=True)
        prior = args.run / f"round-{args.round - 1}"
        rows = None if args.round == 1 else load(prior / "evaluation.json")
        prompts = {}
        for pid in ids:
            if rows is None:
                result = control["problems"][pid]["trained"][0]
                folder = args.sft / "trained" / pid
            else:
                result = rows[pid]
                folder = prior / "trained" / pid / f"sample-{args.round - 1}"
            seed = contexts[pid]
            text = revision_prompt(seed["retry_prompt"], previous_program(folder), result, seed["seed_count"])
            prompts[pid] = {**seed, "retry_prompt": text}
        plan = {**fingerprints, "prompts": prompts}
        if plan_file.exists() and load(plan_file) != plan:
            raise ValueError(f"Saved refinement plan differs: {round_dir}")
        save(plan_file, plan)
        return
    plan = load(plan_file)
    if any(plan[key] != value for key, value in fingerprints.items()) or sorted(plan["prompts"]) != ids:
        raise ValueError("Refinement plan no longer matches the frozen experiment")
    if args.phase == "generate":
        config = SimpleNamespace(method="trained", model=MODEL, revision=REVISION, adapter=adapter,
                                 draws=1, first_draw=args.round, max_new_tokens=GEN_TOKENS,
                                 revision_contexts=plan["prompts"], revision_contexts_sha256=sha(plan_file))
        generate_samples(config, ids, audit, round_dir)
        return

    generation = load(round_dir / "trained/run_meta.json")
    if (generation["revision_contexts_sha256"] != sha(plan_file)
            or generation["adapter_weights_sha256"] != adapter_sha
            or generation["validation_ids"] != ids or generation["draws"] != 1
            or generation.get("first_draw", 1) != args.round):
        raise ValueError("Generated revision does not match its plan")
    compiler = subprocess.check_output(["g++", "--version"], text=True).splitlines()[0]
    target = subprocess.check_output(["g++", "-dumpmachine"], text=True).strip()
    if ((compiler, target) != (metadata["compiler"]["version"], metadata["compiler"]["target"])
            or sha(Path(__file__).with_name("step1c_weighted_asm.py")) != SCORER_SHA):
        raise ValueError("Use the audited NYU host compiler and assembly scorer")
    os.sched_setaffinity(0, {min(os.sched_getaffinity(0))})
    weights = metadata["assembly"]["weights"]
    results = {}
    for pid in ids:
        seed = plan["prompts"][pid]
        source = args.seeds / f"{pid}.seed.cpp"
        if sha(source) != seed["seed_sha256"]:
            raise ValueError(f"Validation seed changed: {pid}")
        cases = verified_cases(suite_path.parent, suite["problems"][pid])
        folder = round_dir / "trained" / pid / f"sample-{args.round}"
        with tempfile.TemporaryDirectory(prefix="rewrite-refinement-") as tmp:
            work = Path(tmp)
            binary, score = tested_build(source, work, "seed", cases, suite_path.parent, index[pid], weights)
            if binary is None or score["weighted_instruction_count"] != seed["seed_count"]:
                raise ValueError(f"Validation seed did not reproduce: {pid}")
            results[pid] = verify_candidate(folder, pid, args.round, seed, source, binary, cases, work,
                                            index[pid], suite_path.parent, weights)
    save(round_dir / "evaluation.json", results)
    prior_rounds = [load(args.run / f"round-{i}" / "evaluation.json") for i in range(1, args.round + 1)]
    independent = {pid: {"independent": control["problems"][pid]["trained"]} for pid in ids}
    refined = {pid: {"refinement": [independent[pid]["independent"][0], *[rows[pid] for rows in prior_rounds]]}
               for pid in ids}
    budget = args.round + 1
    wins = {arm: {pid for pid in ids if any(row["status"] == "verified_improvement" for row in own[pid][arm][:budget])}
            for arm, own in (("independent", independent), ("refinement", refined))}
    summary = {"attempts_per_problem": budget, "independent": summarize(independent, "independent", budget),
               "refinement": summarize(refined, "refinement", budget), "refinement_only_wins": sorted(wins["refinement"] - wins["independent"]),
               "independent_only_wins": sorted(wins["independent"] - wins["refinement"]),
               "common_wins": sorted(wins["independent"] & wins["refinement"])}
    save(args.run / "refinement_summary.json", summary)
    print(summary, flush=True)


if __name__ == "__main__":
    main()
