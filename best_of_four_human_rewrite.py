#!/usr/bin/env python3
"""Compare a frozen Qwen baseline and LoRA using one greedy and three sampled rewrites."""

import argparse
import gc
import os
import subprocess
import tempfile
from pathlib import Path
from statistics import median
from types import SimpleNamespace

from grpo_reference_preflight import SCORER_SHA, inputs, load, save, sha
from mine_local_optimization_patches import check_patch
from optimize_human_solutions import tested_build
from original_example_suite import load_suite, verified_cases
from sampled_rewrite_generation import generate_samples
from sft_human_rewrites_pilot import GEN_TOKENS, MODEL, REVISION, VALIDATION_PROBLEMS

ARMS = ("base", "trained")
DRAWS = 3


def validate_generation(folder, arm, adapter_sha, prepared_sha, ids, sampled):
    config = load(folder / "run_meta.json")
    expected = {
        "method": arm, "model": MODEL, "revision": REVISION, "max_new_tokens": GEN_TOKENS,
        "validation_ids": ids, "adapter_weights_sha256": adapter_sha,
        "revision_contexts_sha256": prepared_sha, "do_sample": sampled,
    }
    if sampled:
        expected.update(draws=DRAWS, temperature=0.7, top_p=0.95)
    if any(config.get(key) != value for key, value in expected.items()):
        raise ValueError(f"Candidate generation metadata mismatch: {folder}")


def verify_candidate(folder, pid, draw, seed, source, binary, cases, work, problem, suite_root, weights):
    generation = load(folder / "generation.json")
    if (generation["problem_id"] != pid or (folder / "prompt.txt").read_text() != seed["retry_prompt"]
            or (draw and generation["sample_seed"] != 42 + int(pid[1:]) + draw * 100000)):
        raise ValueError(f"Candidate ID, seed, or prompt changed: {folder}")
    if generation.get("hit_token_limit"):
        return {"status": "response_truncated", "generated_tokens": generation["generated_tokens"]}
    result, _ = check_patch(folder, source.read_text(), binary, seed["seed_count"], cases,
                            suite_root, work, problem, weights)
    if generation["status"] == "generated" and result["status"] in ("no_patch", "cleanup_failed"):
        result["passes_original_examples"] = True
    return result


def summarize(rows, arm, budget):
    attempts = [row[arm][:budget] for row in rows.values()]
    winners = [
        min((candidate for candidate in candidates if candidate["status"] == "verified_improvement"),
            key=lambda candidate: candidate["weighted_count"], default=None)
        for candidates in attempts
    ]
    reductions = [row["count_reduction_percent"] for row in winners if row is not None]
    return {
        "problems": len(attempts),
        "any_correct": sum(any(row.get("passes_original_examples", False) for row in own) for own in attempts),
        "any_verified_improvement": len(reductions),
        "median_best_count_reduction_percent": median(reductions) if reductions else None,
        "generated_tokens": sum(row["generated_tokens"] for own in attempts for row in own),
    }


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("phase", choices=("generate", "evaluate"))
    for name in ("dataset-root", "example-suite", "seeds", "pilot", "run"):
        parser.add_argument("--" + name, type=Path, required=True)
    args = parser.parse_args()
    index, _, _, meta, audit = inputs(args.dataset_root, 1, 42)
    suite = load_suite(args.example_suite, audit)
    prepared_file = args.pilot / "prepared.json"
    prepared = load(prepared_file)
    prepared_sha = sha(prepared_file)
    contexts = prepared["validation"]
    ids = sorted(contexts)
    if (prepared["example_suite_sha256"] != sha(args.example_suite)
            or prepared["split_manifest_sha256"] != sha(audit / "split_manifest.json")
            or len(ids) != VALIDATION_PROBLEMS
            or any(suite["problems"][pid]["split"] != "validation" for pid in ids)):
        raise ValueError("Expected the original 20-problem validation cohort")
    training = load(args.pilot / "training/sft_metadata.json")
    if (training["status"] != "completed" or not training["adapter_parameters_changed"]
            or not training["coverage"]["complete"] or (training["model"], training["revision"]) != (MODEL, REVISION)):
        raise ValueError("Expected the completed pilot adapter")
    adapter = args.pilot / "training/adapter"
    adapter_shas = {"base": None, "trained": sha(adapter / "adapter_model.safetensors")}
    for arm in ARMS:
        validate_generation(args.pilot / arm, arm, adapter_shas[arm], prepared_sha, ids, False)

    if args.phase == "generate":
        import torch

        for arm in ARMS:
            config = SimpleNamespace(method=arm, adapter=adapter if arm == "trained" else None, draws=DRAWS,
                                     model=MODEL, revision=REVISION, max_new_tokens=GEN_TOKENS,
                                     revision_contexts=contexts,
                                     revision_contexts_sha256=prepared_sha)
            generate_samples(config, ids, audit, args.run)
            gc.collect()
            torch.cuda.empty_cache()
        return

    compiler = subprocess.check_output(["g++", "--version"], text=True).splitlines()[0]
    target = subprocess.check_output(["g++", "-dumpmachine"], text=True).strip()
    if ((compiler, target) != (meta["compiler"]["version"], meta["compiler"]["target"])
            or sha(Path(__file__).with_name("step1c_weighted_asm.py")) != SCORER_SHA):
        raise ValueError("Use the audited NYU host compiler and assembly scorer")
    os.sched_setaffinity(0, {min(os.sched_getaffinity(0))})
    for arm in ARMS:
        validate_generation(args.run / arm, arm, adapter_shas[arm], prepared_sha, ids, True)
    rows = {}
    weights = meta["assembly"]["weights"]
    suite_root = args.example_suite.parent
    for pid in ids:
        seed = contexts[pid]
        source = args.seeds / f"{pid}.seed.cpp"
        if sha(source) != seed["seed_sha256"]:
            raise ValueError(f"Validation seed changed: {pid}")
        cases = verified_cases(suite_root, suite["problems"][pid])
        rows[pid] = {arm: [] for arm in ARMS}
        with tempfile.TemporaryDirectory(prefix="rewrite-best4-") as tmp:
            scratch = Path(tmp)
            binary, score = tested_build(source, scratch, "seed", cases, suite_root, index[pid], weights)
            if binary is None or score["weighted_instruction_count"] != seed["seed_count"]:
                raise ValueError(f"Validation seed did not reproduce: {pid}")
            for draw in range(DRAWS + 1):
                for arm in ARMS:
                    folder = args.run / arm / pid / f"sample-{draw}" if draw else args.pilot / arm / pid
                    work = scratch / f"{arm}-{draw}"
                    work.mkdir()
                    rows[pid][arm].append(verify_candidate(folder, pid, draw, seed, source, binary, cases,
                                                          work, index[pid], suite_root, weights))
        print(f"{pid}: verified {2 * (DRAWS + 1)} candidates", flush=True)
    summary = {arm: {"greedy": summarize(rows, arm, 1), "best_of_four": summarize(rows, arm, DRAWS + 1)}
               for arm in ARMS}
    improvements = {arm: {pid for pid in ids if any(c["status"] == "verified_improvement" for c in rows[pid][arm])}
                    for arm in ARMS}
    report = {"models": summary, "base_only_wins": sorted(improvements["base"] - improvements["trained"]),
              "trained_only_wins": sorted(improvements["trained"] - improvements["base"]),
              "common_wins": sorted(improvements["base"] & improvements["trained"]),
              "prepared_sha256": prepared_sha, "problems": rows}
    save(args.run / "best_of_four_summary.json", report)
    print({key: value for key, value in report.items() if key != "problems"}, flush=True)


if __name__ == "__main__":
    main()
