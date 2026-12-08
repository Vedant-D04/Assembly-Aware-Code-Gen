"""Generate one greedy rewrite per saved calibration prompt and compare scores."""

import argparse
import os
import subprocess
import tempfile
from pathlib import Path
from types import SimpleNamespace

import step1c_weighted_asm as scorer
from best_of_four_human_rewrite import verify_candidate
from grpo_pilot_validation import generate
from grpo_reference_preflight import SCORER_SHA, inputs, load, save, sha
from optimize_human_solutions import tested_build
from original_example_suite import load_suite, verified_cases


def comparison(greedy, sampled, passes):
    first = {pid for pid, group in sampled.items() if passes(group[0])}
    best_four = {pid for pid, group in sampled.items() if any(map(passes, group))}
    greedy_ids = {pid for pid, row in greedy.items() if passes(row)}
    return {
        "greedy": len(greedy_ids), "first_sample": len(first), "any_of_four_samples": len(best_four),
        "greedy_only_vs_first_sample": sorted(greedy_ids - first),
        "first_sample_only_vs_greedy": sorted(first - greedy_ids),
        "greedy_passed_when_all_four_samples_failed": sorted(greedy_ids - best_four),
    }


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("phase", choices=("generate", "evaluate"))
    for name in ("project", "work", "calibration", "output"):
        parser.add_argument("--" + name, type=Path, required=True)
    args = parser.parse_args()
    index, _, _, metadata, audit = inputs(args.project / "grpo_inputs", 1, 42)
    suite_path = args.work / "grpo/original-examples-v2/manifest.json"
    suite = load_suite(suite_path, audit)
    plan_file = args.calibration / "calibration_plan.json"
    plan, digest = load(plan_file), sha(plan_file)
    seeds = plan["seeds"]
    ids = sorted(seeds)
    parent = args.work / "sft/runs/rewrite-ordered167-62577/training"
    training = load(parent / "sft_metadata.json")
    adapter = parent / "adapter"
    adapter_hash = sha(adapter / "adapter_model.safetensors")
    cutoff = load(args.calibration / "trained/run_meta.json")
    model, revision = training["model"], training["revision"]
    cap = cutoff["max_new_tokens"]
    if (len(ids) != 16 or any(suite["problems"][pid]["split"] != "training" for pid in ids)
            or training["status"] != "completed"
            or plan["example_suite_sha256"] != sha(suite_path)
            or plan["adapter_sha256"] != adapter_hash
            or cutoff["adapter_weights_sha256"] != adapter_hash
            or cutoff["revision_contexts_sha256"] != digest
            or cutoff["validation_ids"] != ids or cutoff["draws"] != 4 or cutoff["do_sample"] is not True
            or (cutoff["model"], cutoff["revision"]) != (model, revision)):
        raise ValueError("Expected the same adapter, suite, prompts, and 16 problems as the sampled calibration")

    if args.phase == "generate":
        config = SimpleNamespace(method="greedy", model=model, revision=revision, adapter=adapter,
                                 max_new_tokens=cap, compiler_feedback=False, revision_contexts=seeds,
                                 revision_contexts_sha256=digest, revision_variant="matched_calibration_greedy")
        generate(config, index, ids, audit, args.output)
        return

    sampled = load(args.calibration / "reward_calibration.json")
    if (sampled["plan_sha256"] != digest or set(sampled["problems"]) != set(ids)
            or any(len(group) != 4 for group in sampled["problems"].values())):
        raise ValueError("Saved sample scores do not match the calibration prompts")
    greedy_meta = load(args.output / "greedy/run_meta.json")
    expected = {
        "method": "greedy", "model": model, "revision": revision, "max_new_tokens": cap,
        "adapter_weights_sha256": adapter_hash, "revision_contexts_sha256": digest,
        "validation_ids": ids, "do_sample": False,
    }
    if any(greedy_meta.get(key) != value for key, value in expected.items()):
        raise ValueError("Greedy generations do not match the calibration settings")
    version = subprocess.check_output(["g++", "--version"], text=True).splitlines()[0]
    target = subprocess.check_output(["g++", "-dumpmachine"], text=True).strip()
    if ((version, target) != (metadata["compiler"]["version"], metadata["compiler"]["target"])
            or sha(Path(scorer.__file__)) != SCORER_SHA):
        raise ValueError("Use the audited NYU host compiler and instruction scorer")
    os.sched_setaffinity(0, {min(os.sched_getaffinity(0))})
    weights = metadata["assembly"]["weights"]
    greedy = {}
    for pid in ids:
        seed = seeds[pid]
        source = args.calibration / "seeds" / f"{pid}.cpp"
        if sha(source) != seed["seed_sha256"]:
            raise ValueError(f"Seed changed: {pid}")
        cases = verified_cases(suite_path.parent, suite["problems"][pid])
        with tempfile.TemporaryDirectory(prefix="greedy-calibration-") as tmp:
            work = Path(tmp)
            baseline, score = tested_build(source, work, "seed", cases, suite_path.parent, index[pid], weights)
            if baseline is None or score["weighted_instruction_count"] != seed["seed_count"]:
                raise ValueError(f"Calibration seed did not reproduce: {pid}")
            cand = work / "candidate"
            cand.mkdir()
            greedy[pid] = verify_candidate(args.output / "greedy" / pid, pid, 0, seed, source, baseline,
                                           cases, cand, index[pid], suite_path.parent, weights)
        print(f"{pid}: {greedy[pid]['status']}", flush=True)
    report = {
        "problems": len(ids),
        "correctness": comparison(greedy, sampled["problems"],
                                  lambda row: row.get("passes_original_examples", False)),
        "verified_wins": comparison(greedy, sampled["problems"],
                                    lambda row: row["status"] == "verified_improvement"),
        "calibration_plan_sha256": digest, "greedy_results": greedy,
    }
    output = args.output / "greedy_comparison.json"
    save(output, report)
    print({key: value for key, value in report.items() if key != "greedy_results"}, flush=True)
    print(f"Saved {output}", flush=True)


if __name__ == "__main__":
    main()
