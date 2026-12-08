#!/usr/bin/env python3
"""Replay the human-relative runtime gate on job 53120's saved passing rollouts."""

import argparse
import os
import platform
import subprocess
import tempfile
from collections import Counter
from pathlib import Path

import step1c_weighted_asm as scorer
from benchmark_grpo_runtime import (
    HUMAN_RUNTIME_THRESHOLD as THRESHOLD, benchmark_problem,
    human_runtime_gate as gate, paired_wall_interval,
)
from grpo_diagnostic import compile_source
from grpo_reference_preflight import SCORER_SHA, inputs, load, safe_path, save, sha
from original_example_suite import load_suite, verified_cases
from step2_qwen14b_baseline import extract_code

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ("run", "dataset-root", "example-suite", "assembly-audit", "output"):
        parser.add_argument("--" + name, type=Path, required=True)
    args = parser.parse_args()
    root, suite_path, run = args.dataset_root.resolve(), args.example_suite.resolve(), args.run.resolve()
    index, humans, _, meta, data_audit = inputs(root, 1, 42)
    suite = load_suite(suite_path, data_audit)
    assembly = load(args.assembly_audit)
    compiler = subprocess.check_output(["g++", "--version"], text=True).splitlines()[0]
    target = subprocess.check_output(["g++", "-dumpmachine"], text=True).strip()
    weights = meta["assembly"]["weights"]
    ipc = run / "full_reward/ipc"
    worker = load(ipc / "ready.json")
    if ((compiler, target) != (meta["compiler"]["version"], meta["compiler"]["target"])
            or compiler != assembly["compiler"] or weights != worker["weights"]
            or sha(Path(scorer.__file__)) != SCORER_SHA or worker["scorer_sha256"] != SCORER_SHA
            or sha(suite_path) != worker["example_suite_sha256"]
            or sha(suite_path) != assembly["example_suite_sha256"] or run != Path(assembly["run"]).resolve()):
        raise ValueError("Compiler, scorer or saved audit provenance mismatch")
    audited = {g["problem_id"]: g for g in assembly["arms"]["full_reward"]["per_problem"]}
    requests, seen = [], set()
    for path in sorted(ipc.glob("*.reply.json")):
        reply = load(path)
        request = load(path.with_name(path.name.replace(".reply.json", ".request.json")))
        pid = request["candidates"][0]["problem_id"]
        if (reply["status"] != "ok" or reply["id"] != request["id"] or pid in seen
                or len(request["candidates"]) != 4 or len(reply["results"]) != 4
                or any(row["problem_id"] != pid for row in request["candidates"] + reply["results"])):
            raise ValueError(f"Malformed or duplicate rollout group: {path}")
        requests.append((pid, request, reply))
        seen.add(pid)
    if seen != set(worker["selected_training_ids"]) or seen != set(audited):
        raise ValueError("Saved groups do not cover the audited training cohort")

    cpu = min(os.sched_getaffinity(0))
    os.sched_setaffinity(0, {cpu})
    args.output.mkdir(parents=True, exist_ok=False)
    counts = Counter()
    groups = []
    for n, (pid, request, reply) in enumerate(sorted(requests), 1):
        rollout_counts = {r["rollout"]: r for r in audited[pid]["passing_rollouts"]}
        passing = {i: row for i, row in enumerate(reply["results"]) if row["status"] == "sample_pass"}
        if passing.keys() != rollout_counts.keys():
            raise ValueError(f"Assembly audit and IPC disagree for {pid}")
        scored = []
        if passing:
            with tempfile.TemporaryDirectory(prefix="runtime-replay-") as tmp:
                work = Path(tmp)
                human = humans[pid]
                human_source = safe_path(root, f"Project_CodeNet/data/{pid}/C++/{human['submission_id']}.cpp")
                human_binary, human_score = compile_source(human_source, work, "human", weights)
                if human_binary is None or human_score["weighted_instruction_count"] != float(human["weighted_instruction_count"]):
                    raise ValueError(f"Human count did not reproduce: {pid}")
                binaries = {"human": human_binary, "same_binary_control": human_binary}
                for i, row in passing.items():
                    name = f"rollout_{i}"
                    source = work / (name + ".cpp")
                    source.write_text(extract_code(request["candidates"][i]["text"]))
                    if sha(source) != row["source_sha256"]:
                        raise ValueError(f"Candidate hash differs: {pid}/{name}")
                    binary, score = compile_source(source, work, name, weights)
                    if binary is None or score["weighted_instruction_count"] != row["weighted_instruction_count"]:
                        raise ValueError(f"Candidate count did not reproduce: {pid}/{name}")
                    binaries[name] = binary
                cases = verified_cases(suite_path.parent, suite["problems"][pid])
                raw, failures, blocks, methods = benchmark_problem(
                    binaries, cases, suite_path.parent, work, index[pid], 3, 25, 42 + n)
                for i in passing:
                    name = f"rollout_{i}"
                    record = dict(rollout_counts[i])
                    if name in failures:
                        record.update(gate="candidate_failed_recheck", failed_check=failures[name])
                    elif "human" not in methods:
                        record.update(gate="reference_failed_recheck", failed_check=failures["human"])
                    else:
                        ratio, ci = paired_wall_interval(blocks, "human", name, 42 + n)
                        record.update(gate=gate(ci), wall_time_ratio=ratio, paired_interval_95=ci)
                    counts[record["gate"]] += 1
                    scored.append(record)
                control = None
                if {"human", "same_binary_control"} <= methods.keys():
                    ratio, ci = paired_wall_interval(blocks, "human", "same_binary_control", 42 + n)
                    control = {"ratio": ratio, "interval": ci, "gate": gate(ci)}
                save(args.output / f"{pid}.json", {"measurements": raw, "failures": failures,
                                                   "same_binary_control": control, "rollouts": scored})
        groups.append({"problem_id": pid, "rollouts": scored})
        print(f"[{n}/{len(requests)}] {pid}: {dict(Counter(r['gate'] for r in scored))}", flush=True)

    def diverse(accepted):
        return sum(len({r["cleaned_count"] for r in g["rollouts"]
                        if r["gate"] in accepted and r["cleaned_count"] is not None}) > 1 for g in groups)

    summary = {"run": str(run), "node": platform.node(), "cpu": cpu, "threshold": THRESHOLD,
               "warmups": 3, "repeats": 25, "timed_source": "original_generated_code",
               "saved_passing_rollouts": sum(counts.values()), "gate_outcomes": dict(counts),
               "groups": len(groups), "groups_varied_before_gate": assembly["arms"]["full_reward"]["cleaned_varied_groups"],
               "groups_varied_clearly_eligible": diverse({"clears"}),
               "groups_varied_including_deadline_fallback": diverse({"clears", "inconclusive_deadline_fallback"}),
               "uncalibrated_groups_with_reference_failure": sum(any(
                   r["gate"] == "reference_failed_recheck" for r in g["rollouts"]) for g in groups),
               "compiler": compiler, "target": target, "assembly_audit_sha256": sha(args.assembly_audit)}
    save(args.output / "summary.json", summary)
    for key in ("gate_outcomes", "groups_varied_before_gate", "groups_varied_clearly_eligible",
                "groups_varied_including_deadline_fallback", "uncalibrated_groups_with_reference_failure"):
        print(key, summary[key])
    print(f"Saved {args.output / 'summary.json'}")


if __name__ == "__main__":
    main()
