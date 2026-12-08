#!/usr/bin/env python3
"""Small host-side compiler reward worker for the GRPO smoke run (no Torch)."""

import argparse
import json
import math
import os
import platform
import subprocess
import tempfile
import time
from pathlib import Path

import step1c_weighted_asm as scorer
from grpo_reference_preflight import inputs, load, safe_path, save, sha, SCORER_SHA
from grpo_diagnostic import compile_source, run_once
from step1c_weighted_asm import FLAGS
from step2_qwen14b_baseline import extract_code
from original_example_suite import load_suite, training_selection, verified_cases


def instruction_reward(human, candidate, alpha=0.5):
    if not all(math.isfinite(v) and v > 0 for v in (human, candidate)):
        raise ValueError("Invalid positive instruction counts")
    return 1 + alpha * math.tanh(math.log(human / candidate))


def score_calibrated(candidate, source, seed_count, reference, work, problem, cases, suite_root, weights):
    from calibrate_human_rewrite_grpo import reward
    from mine_local_optimization_patches import check_patch

    if candidate.get("hit_token_limit"):
        return {"status": "response_truncated", "reward": -1}
    try:
        code = extract_code(candidate["text"])
    except ValueError as exc:
        return {"status": "invalid_output", "reward": -1, "error": str(exc)}
    path = work / "solution.cpp"
    path.write_text(code)
    save(work / "generation.json", {
        "status": "generated", "generated_tokens": candidate.get("generated_tokens"),
        "input_tokens": candidate["input_tokens"], "source_sha256": sha(path),
    })
    result, _ = check_patch(work, source, reference, seed_count, cases, suite_root, work, problem, weights)
    if result["status"] in ("no_patch", "cleanup_failed"):
        result["passes_original_examples"] = True
    result["reward"] = reward(result, seed_count)
    return result


def score_completion(pid, text, root, work, index, humans, weights, suite_path=None, suite=None, alpha=0.5,
                     *, token_penalty=0.0, generated_tokens=None, token_budget=None,
                     reference_binary=None, cleaned_human=None, optimization_seed=False):
    result = {"problem_id": pid, "correctness_scope": "all_original_examples_v2" if suite_path else "original_sample_only"}
    try:
        code = extract_code(text)
    except ValueError as exc:
        return {**result, "status": "invalid_output", "reward": -1, "error": str(exc)}
    source = work / "candidate.cpp"
    source.write_text(code)
    result["source_sha256"] = sha(source)
    binary, score = compile_source(source, work, "candidate", weights)
    result.update(score)
    if binary is None:
        if score["status"] == "compile_timeout":
            raise RuntimeError("Compilation timed out; abort instead of treating infrastructure uncertainty as a model error")
        return {**result, "reward": -1}
    row = index[pid]
    time_limit = float(row["time_limit"]) / 1000
    if not math.isfinite(time_limit) or time_limit <= 0:
        raise ValueError(f"Invalid dataset time limit: {pid}")
    memory_mb = max(64, math.ceil(float(row.get("memory_limit", 262144)) / 1024))
    cases = verified_cases(suite_path.parent, suite['problems'][pid]) if suite_path else [row['original_sample']]
    case_root = suite_path.parent if suite_path else root
    result['correctness_scope'] = 'all_original_examples_v2' if suite_path else 'original_sample_only'
    result['tests_total'] = len(cases)
    result['tests_passed'] = 0
    result['example_results'] = []
    for case in cases:
        checked = run_once(binary, case, case_root, work, time_limit, memory_mb)
        result['example_results'].append({'number': case.get('number', 1), **checked})
        if checked['status'] != 'sample_pass':
            return {**result, **checked, 'reward': -1}
        result['tests_passed'] += 1
    checked = {**checked, 'wall_ms': max(c['wall_ms'] for c in result['example_results'])}
    result.update(checked)
    result["dataset_time_limit_seconds"] = time_limit
    if checked["status"] != "sample_pass":
        return {**result, "reward": -1}
    if checked["wall_ms"] > time_limit * 1000:
        return {**result, "status": "runtime_constraint_failed", "reward": 0}
    human = float(humans[pid]["weighted_instruction_count"])
    candidate = score["weighted_instruction_count"]
    if optimization_seed:
        from ablate_sampled_endl import replace_endl
        from recheck_original_examples import check_examples

        normalized, edits = replace_endl(code)
        if edits:
            source.write_text(normalized)
            binary, cleaned = compile_source(source, work, "normalized", weights)
            if cleaned["status"] == "compile_timeout":
                raise RuntimeError(f"Normalized candidate compilation timed out: {pid}")
            if binary is None or any(r["status"] != "sample_pass" for r in
                                     check_examples(binary, cases, case_root, work, row)):
                return {**result, "status": "candidate_cleanup_failed", "reward": -1}
            candidate = cleaned["weighted_instruction_count"]
        result["assembly_reward_basis"] = "cleanup_adjusted"
    if reference_binary is not None:
        from benchmark_grpo_runtime import benchmark_problem, human_runtime_gate, paired_wall_interval

        _, failures, blocks, medians = benchmark_problem(
            {"human": reference_binary, "candidate": binary}, cases, case_root, work, row, 3, 25, 42)
        if "human" in failures:
            raise RuntimeError(f"Human reference failed the timing recheck for {pid}: {failures['human']}")
        if "candidate" in failures:
            return {**result, "status": failures["candidate"]["status"], "reward": -1,
                    "timing_recheck_failure": failures["candidate"]}
        ratio, interval = paired_wall_interval(blocks, "human", "candidate", 42)
        gate = human_runtime_gate(interval)
        result.update(runtime_gate=gate, runtime_ratio=ratio, runtime_interval_95=interval,
                      runtime_suite_median_sums_ms=medians)
        if gate == "rejected" or (optimization_seed and gate != "clears"):
            return {**result, "status": "runtime_constraint_failed", "reward": 0}
    if cleaned_human is not None:
        from recheck_original_examples import check_endl_cleanup

        cleanup = check_endl_cleanup(source, score, cases, case_root, work, row, weights)
        if cleanup["status"] == "compile_timeout":
            raise RuntimeError(f"Edited candidate compilation timed out: {pid}")
        if cleanup["status"] == cleaned_human["status"] == "sample_pass":
            human = cleaned_human["weighted_instruction_count"]
            candidate = cleanup["weighted_instruction_count"]
            result["assembly_reward_basis"] = "cleanup_adjusted"
        else:
            result["assembly_reward_basis"] = "raw_pair_fallback"
        result["candidate_cleanup_status"] = cleanup["status"]
        result["human_cleanup_status"] = cleaned_human["status"]
    assembly_reward = instruction_reward(human, candidate, alpha)
    length_cost = 0.0
    if token_penalty:
        if type(generated_tokens) is not int or type(token_budget) is not int or not 0 < generated_tokens <= token_budget:
            raise ValueError("Token penalty requires a measured completion length within the training budget")
        length_cost = token_penalty * generated_tokens / token_budget
    result.update(human_weighted_instruction_count=float(humans[pid]["weighted_instruction_count"]),
                  reward_human_weighted_count=human, reward_candidate_weighted_count=candidate,
                  reward_before_token_penalty=assembly_reward,
                  reward_token_cost=length_cost, reward=assembly_reward - length_cost)
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--dataset-root", type=Path, required=True)
    parser.add_argument("--ipc", type=Path, required=True)
    parser.add_argument("--count", type=int, default=16)
    parser.add_argument("--seed", type=int, default=42)
    parser.add_argument("--assembly-alpha", type=float, choices=[0.0, 0.5], default=0.5)
    parser.add_argument("--token-penalty", type=float, choices=[0.0, 0.1], default=0.0)
    parser.add_argument("--token-budget", type=int)
    parser.add_argument("--competitive-runtime", action="store_true")
    parser.add_argument("--example-suite", type=Path, required=True)
    parser.add_argument("--optimization-seeds", type=Path)
    parser.add_argument("--calibrated-optimization", action="store_true")
    args = parser.parse_args()
    if args.calibrated_optimization and not args.optimization_seeds:
        parser.error("Calibrated optimization requires a seed manifest")
    if args.token_penalty and (args.token_budget is None or args.token_budget < 1):
        parser.error("--token-penalty requires a positive --token-budget")
    root, ipc = args.dataset_root.resolve(), args.ipc.resolve()
    ipc.mkdir(parents=True, exist_ok=True)
    index, humans, selected, meta, audit = inputs(root, 1, args.seed)
    suite_path = args.example_suite.resolve()
    suite = load_suite(suite_path, audit)
    selected = training_selection(suite, args.count, args.seed)
    seeds = None
    if args.optimization_seeds:
        if args.count != 0 or not args.competitive_runtime or args.assembly_alpha != 0.5:
            parser.error("Optimization requires the full training split and competitive assembly rewards")
        manifest = load(args.optimization_seeds)
        seeds = manifest["problems"]
        if args.calibrated_optimization:
            if len(seeds) != 182 or not set(seeds) <= set(selected):
                raise ValueError("Expected exactly 182 eligible audited training problems")
            selected = sorted(seeds)
        if (manifest["split"] != "training" or manifest["suite_sha256"] != sha(suite_path)
                or set(seeds) != set(selected)):
            raise ValueError("Seed manifest does not match the full audited training split")
    compiler = subprocess.run(["g++", "--version"], capture_output=True, text=True, check=True).stdout.splitlines()[0]
    target = subprocess.run(["g++", "-dumpmachine"], capture_output=True, text=True, check=True).stdout.strip()
    if compiler != meta["compiler"]["version"] or target != meta["compiler"]["target"]:
        raise ValueError("Reward worker must use the audited GCC 11.5 host compiler")
    if sha(Path(scorer.__file__)) != SCORER_SHA:
        raise ValueError("Scorer hash mismatch")
    with tempfile.TemporaryDirectory(prefix="grpo-worker-") as temp:
        work = Path(temp)
        reference_binaries, cleaned_humans, seed_sources = {}, {}, {}
        for number, pid in enumerate(selected, 1):
            human = humans[pid]
            source = safe_path(root, f"Project_CodeNet/data/{pid}/C++/{human['submission_id']}.cpp")
            if seeds is not None:
                seed = seeds[pid]
                source = safe_path(args.optimization_seeds.parent, f"{pid}.seed.cpp")
                if sha(source) != seed["seed_sha256"]:
                    raise ValueError(f"Optimization seed changed: {pid}")
                human = {**human, "weighted_instruction_count": seed["seed_count"]}
                humans[pid] = human
                if args.calibrated_optimization:
                    seed_sources[pid] = source.read_text()
            name = f"reference_{pid}" if args.competitive_runtime else "reference"
            binary, score = compile_source(source, work, name, meta["assembly"]["weights"])
            if binary is None or score["weighted_instruction_count"] != float(human["weighted_instruction_count"]):
                raise ValueError(f"Human score does not reproduce: {pid}")
            cases = verified_cases(suite_path.parent, suite['problems'][pid])
            for case in cases:
                checked = run_once(binary, case, suite_path.parent, work,
                                   float(index[pid]["time_limit"]) / 1000,
                                   max(64, math.ceil(float(index[pid].get("memory_limit", 262144)) / 1024)))
                if checked["status"] != "sample_pass":
                    raise ValueError(f"Human reference fails an original example: {pid}")
            if args.competitive_runtime:
                reference_binaries[pid] = binary
                if args.assembly_alpha and seeds is None:
                    from recheck_original_examples import check_endl_cleanup

                    cleanup = check_endl_cleanup(source, score, cases, suite_path.parent, work,
                                                 index[pid], meta["assembly"]["weights"])
                    if cleanup["status"] == "compile_timeout":
                        raise RuntimeError(f"Edited human reference compilation timed out: {pid}")
                    cleaned_humans[pid] = cleanup
            if number % 25 == 0 or number == len(selected):
                print(f'Checked human references: {number}/{len(selected)}; all original examples', flush=True)
        save(ipc / "ready.json", {"pid": os.getpid(), "host": platform.node(), "selected_training_ids": selected,
             "compiler": compiler, "target": target, "flags": FLAGS, "weights": meta["assembly"]["weights"],
             "audit_hashes": {n: sha(audit / n) for n in ["split_manifest.json", "human_references.csv", "original_sample_index.jsonl", "audit_metadata.json"]},
             "worker_sha256": sha(Path(__file__)), "scorer_sha256": SCORER_SHA,
             "example_suite_sha256": sha(suite_path), "correctness_scope": "all_original_examples_v2",
             "alpha": args.assembly_alpha,
             "runtime_constraint": ("seed_1.025_paired_95" if seeds is not None else
                                    "human_1.025_paired_95_with_deadline_fallback" if args.competitive_runtime else
                                    "dataset_stated_time_limit_not_human_speedup"),
             "optimization_seeds_sha256": sha(args.optimization_seeds) if seeds is not None else None,
             "calibrated_optimization": args.calibrated_optimization,
             "assembly_cleanup": bool(args.competitive_runtime and args.assembly_alpha),
             "explicit_token_penalty": args.token_penalty, "token_budget": args.token_budget})
        print(f"Host reward worker ready; all original examples reproduced for {len(selected)} training references", flush=True)
        while not (ipc / "STOP").exists():
            for path in sorted(ipc.glob("*.request.json")):
                reply = path.with_name(path.name.replace(".request.json", ".reply.json"))
                if reply.exists():
                    continue
                try:
                    request = load(path)
                    batch = request["candidates"]
                    if not isinstance(batch, list) or not 1 <= len(batch) <= 64:
                        raise ValueError("Invalid request batch")
                    results = []
                    for i, candidate in enumerate(batch):
                        pid, text = candidate["problem_id"], candidate["text"]
                        if pid not in selected or not isinstance(text, str) or len(text) > 2_000_000:
                            raise ValueError("Invalid candidate or non-training problem requested")
                        # Request IDs must be generated UUID hex strings, never paths.
                        if len(request["id"]) != 32 or any(c not in "0123456789abcdef" for c in request["id"]):
                            raise ValueError("Invalid request ID")
                        with tempfile.TemporaryDirectory(prefix=f"{request['id']}-{i}-", dir=work) as directory:
                            if args.calibrated_optimization:
                                scored = score_calibrated(
                                    candidate, seed_sources[pid], seeds[pid]["seed_count"], reference_binaries[pid],
                                    Path(directory), index[pid], verified_cases(suite_path.parent, suite["problems"][pid]),
                                    suite_path.parent, meta["assembly"]["weights"])
                            else:
                                scored = score_completion(pid, text, root, Path(directory), index, humans,
                                                      meta["assembly"]["weights"], suite_path, suite, args.assembly_alpha,
                                                      token_penalty=args.token_penalty, generated_tokens=candidate.get("generated_tokens"),
                                                      token_budget=args.token_budget, reference_binary=reference_binaries.get(pid),
                                                      cleaned_human=cleaned_humans.get(pid),
                                                      optimization_seed=seeds is not None)
                        scored.update({k: candidate.get(k) for k in ["input_tokens", "generated_tokens", "hit_token_limit"]})
                        results.append(scored)
                    save(reply, {"id": request["id"], "status": "ok", "results": results})
                    print(f"Scored {len(results)} rollouts; rewards={[round(r['reward'], 4) for r in results]}", flush=True)
                except Exception as exc:
                    save(reply, {"status": "infrastructure_error", "error": repr(exc)})
                    raise
            time.sleep(0.1)


if __name__ == "__main__":
    main()
