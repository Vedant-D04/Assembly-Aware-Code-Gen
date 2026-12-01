#!/usr/bin/env python3
"""Compare four sampled solutions per validation problem for base and SFT."""
import argparse
import math
import random
import subprocess
import tempfile
from collections import Counter
from pathlib import Path

from grpo_diagnostic import candidate_dir, compile_source, config_for, generate, run_once
from grpo_reference_preflight import SCORER_SHA, inputs, load, save, sha
from original_example_suite import load_suite, verified_cases
import step1c_weighted_asm as scorer

ATTEMPTS = 4
PROBLEMS = 20
SEED = 42
METHODS = ("base", "sft_epoch3")


def summarize(groups):
    counts = [sum(row["status"] == "sample_pass" for row in attempts) for attempts in groups.values()]
    return {
        "problems": len(groups),
        "attempts": sum(map(len, groups.values())),
        "passing_attempts": sum(counts),
        "at_least_one_pass": sum(n > 0 for n in counts),
        "mixed_pass_fail": sum(0 < n < ATTEMPTS for n in counts),
        "all_four_pass": sum(n == ATTEMPTS for n in counts),
        "none_pass": sum(n == 0 for n in counts),
        "statuses": dict(Counter(r["status"] for attempts in groups.values() for r in attempts)),
    }


def evaluate(args, index, selected, meta, suite, config, methods=METHODS, saved_base=None):
    compiler = subprocess.check_output(["g++", "--version"], text=True).splitlines()[0]
    target = subprocess.check_output(["g++", "-dumpmachine"], text=True).strip()
    if (compiler, target) != (meta["compiler"]["version"], meta["compiler"]["target"]):
        raise ValueError("Use the audited NYU host compiler")
    if sha(Path(scorer.__file__)) != SCORER_SHA:
        raise ValueError("Weighted scorer hash mismatch")
    results = {} if saved_base is None else {"base": saved_base}
    for method in methods:
        if method in results:
            continue
        folder = args.output / method
        if load(folder / "pilot_config.json") != {**config, "method": method}:
            raise ValueError(f"Generation settings mismatch for {method}")
        groups = {}
        with tempfile.TemporaryDirectory(prefix="sft-sampled-eval-") as temp:
            work = Path(temp)
            for pid in selected:
                cases = verified_cases(args.example_suite.parent, suite["problems"][pid])
                timeout = float(index[pid]["time_limit"]) / 1000
                memory = max(64, math.ceil(float(index[pid].get("memory_limit", 262144)) / 1024))
                attempts = []
                for number in range(ATTEMPTS):
                    directory = candidate_dir(folder, pid, number)
                    row = load(directory / "generation.json")
                    if (row["problem_id"], row["candidate"]) != (pid, number):
                        raise ValueError(f"Generation identity mismatch for {method}/{pid}/{number}")
                    if row["status"] == "generated":
                        source = directory / "solution.cpp"
                        if sha(source) != row["source_sha256"]:
                            raise ValueError(f"Source changed for {method}/{pid}/{number}")
                        binary, score = compile_source(source, work, "candidate", meta["assembly"]["weights"])
                        row.update(score)
                        if binary is not None:
                            checks = [dict(number=case["number"], **run_once(
                                binary, case, args.example_suite.parent, work, timeout, memory)) for case in cases]
                            row.update(example_results=checks, status="sample_pass" if all(
                                c["status"] == "sample_pass" for c in checks) else "original_example_fail")
                    attempts.append(row)
                groups[pid] = attempts
                print(f"{method}/{pid}: {sum(r['status'] == 'sample_pass' for r in attempts)}/4 passed", flush=True)
        results[method] = {"metrics": summarize(groups), "problems": groups}
    passing = {method: {pid for pid, attempts in result["problems"].items()
                        if any(r["status"] == "sample_pass" for r in attempts)}
               for method, result in results.items()}
    base, trained = (passing[method] for method in methods)
    other_only = "sft_only" if methods == METHODS else f"{methods[1]}_only"
    paired = {"both": sorted(base & trained), "base_only": sorted(base - trained),
              other_only: sorted(trained - base), "neither": sorted(set(selected) - (base | trained))}
    save(args.output / "summary.json", {"configuration": config, "results": results, "paired": paired})
    for method in methods:
        print(method, results[method]["metrics"], flush=True)
    print("Paired coverage", paired, flush=True)
    print(f"Saved {args.output / 'summary.json'}", flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("phase", choices=(*METHODS, "evaluate"))
    for name in ("dataset-root", "example-suite", "output", "adapter"):
        parser.add_argument("--" + name, required=True, type=Path)
    args = parser.parse_args()
    for name in ("dataset_root", "example_suite", "output", "adapter"):
        setattr(args, name, getattr(args, name).resolve())
    index, _, _, meta, audit = inputs(args.dataset_root, 1, SEED)
    suite = load_suite(args.example_suite, audit)
    validation = sorted(load(audit / "split_manifest.json")["validation"]["problems"])
    selected = sorted(random.Random(SEED).sample(validation, PROBLEMS))
    for pid in selected:
        verified_cases(args.example_suite.parent, suite["problems"][pid])
    args.candidates, args.seed, args.max_new_tokens = ATTEMPTS, SEED, 4096
    config = config_for(args, selected, audit)
    del config["selected_training_ids"]
    config.update(validation_ids=selected, example_suite_sha256=sha(args.example_suite),
                  sft_adapter_sha256=sha(args.adapter / "adapter_model.safetensors"),
                  sft_adapter_config_sha256=sha(args.adapter / "adapter_config.json"))
    if args.phase == "evaluate":
        evaluate(args, index, selected, meta, suite, config)
        return
    folder = args.output / args.phase
    folder.mkdir(parents=True, exist_ok=True)
    config_path = folder / "pilot_config.json"
    method_config = {**config, "method": args.phase}
    if config_path.exists() and load(config_path) != method_config:
        raise ValueError("Use a fresh output directory after changing configuration")
    save(config_path, method_config)
    if args.phase == "base":
        args.adapter = None
    print(f"{args.phase}: {PROBLEMS} validation problems, {ATTEMPTS} attempts each", flush=True)
    generate(args, args.dataset_root, folder, index, selected, config)


if __name__ == "__main__":
    main()
