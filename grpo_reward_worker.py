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

from grpo_reference_preflight import inputs, load, safe_path, save, sha, SCORER_SHA
from grpo_diagnostic import compile_source, run_once
from step1c_weighted_asm import FLAGS
from step2_qwen14b_baseline import extract_code
from original_example_suite import load_suite, training_selection, verified_cases


def instruction_reward(human, candidate, alpha=0.5):
    if not all(math.isfinite(v) and v > 0 for v in (human, candidate)):
        raise ValueError("Invalid positive instruction counts")
    return 1 + alpha * math.tanh(math.log(human / candidate))


def score_completion(pid, text, root, work, index, humans, weights, suite_path=None, suite=None):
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
    result.update(human_weighted_instruction_count=human,
                  reward=instruction_reward(human, score["weighted_instruction_count"]))
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--dataset-root", type=Path, required=True)
    parser.add_argument("--ipc", type=Path, required=True)
    parser.add_argument("--count", type=int, default=16)
    parser.add_argument("--seed", type=int, default=42)
    parser.add_argument("--example-suite", type=Path, required=True)
    args = parser.parse_args()
    root, ipc = args.dataset_root.resolve(), args.ipc.resolve()
    ipc.mkdir(parents=True, exist_ok=True)
    index, humans, selected, meta, audit = inputs(root, 1, args.seed)
    suite_path = args.example_suite.resolve()
    suite = load_suite(suite_path, audit)
    selected = training_selection(suite, args.count, args.seed)
    compiler = subprocess.run(["g++", "--version"], capture_output=True, text=True, check=True).stdout.splitlines()[0]
    target = subprocess.run(["g++", "-dumpmachine"], capture_output=True, text=True, check=True).stdout.strip()
    if compiler != meta["compiler"]["version"] or target != meta["compiler"]["target"]:
        raise ValueError("Reward worker must use the audited GCC 11.5 host compiler")
    if sha(Path(__file__).resolve().with_name("step1c_weighted_asm.py")) != SCORER_SHA:
        raise ValueError("Scorer hash mismatch")
    with tempfile.TemporaryDirectory(prefix="grpo-worker-") as temp:
        work = Path(temp)
        for number, pid in enumerate(selected, 1):
            human = humans[pid]
            source = safe_path(root, f"Project_CodeNet/data/{pid}/C++/{human['submission_id']}.cpp")
            binary, score = compile_source(source, work, "reference", meta["assembly"]["weights"])
            if binary is None or score["weighted_instruction_count"] != float(human["weighted_instruction_count"]):
                raise ValueError(f"Human score does not reproduce: {pid}")
            for case in verified_cases(suite_path.parent, suite['problems'][pid]):
                checked = run_once(binary, case, suite_path.parent, work,
                                   float(index[pid]["time_limit"]) / 1000,
                                   max(64, math.ceil(float(index[pid].get("memory_limit", 262144)) / 1024)))
                if checked["status"] != "sample_pass":
                    raise ValueError(f"Human reference fails an original example: {pid}")
            if number % 25 == 0 or number == len(selected):
                print(f'Checked human references: {number}/{len(selected)}; all original examples', flush=True)
        save(ipc / "ready.json", {"pid": os.getpid(), "host": platform.node(), "selected_training_ids": selected,
             "compiler": compiler, "target": target, "flags": FLAGS, "weights": meta["assembly"]["weights"],
             "audit_hashes": {n: sha(audit / n) for n in ["split_manifest.json", "human_references.csv", "original_sample_index.jsonl", "audit_metadata.json"]},
             "worker_sha256": sha(Path(__file__)), "scorer_sha256": SCORER_SHA,
             "example_suite_sha256": sha(suite_path), "correctness_scope": "all_original_examples_v2",
             "alpha": 0.5, "runtime_constraint": "dataset_stated_time_limit_not_human_speedup", "explicit_token_penalty": 0})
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
                        directory = work / (request["id"] + "-" + str(i))
                        # Request IDs must be generated UUID hex strings, never paths.
                        if len(request["id"]) != 32 or any(c not in "0123456789abcdef" for c in request["id"]):
                            raise ValueError("Invalid request ID")
                        directory.mkdir()
                        scored = score_completion(pid, text, root, directory, index, humans, meta["assembly"]["weights"], suite_path, suite)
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
