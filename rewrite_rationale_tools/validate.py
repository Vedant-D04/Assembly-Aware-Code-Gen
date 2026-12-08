"""Run a matched greedy validation of the two rationale-pilot adapters."""

import argparse
import gc
import os
import subprocess
import tempfile
from collections import Counter
from pathlib import Path
from statistics import median
from types import SimpleNamespace

from grpo_pilot_validation import generate
from grpo_reference_preflight import SCORER_SHA, inputs, load, save, sha
from mine_local_optimization_patches import check_patch
from optimize_human_solutions import tested_build
from original_example_suite import load_suite, verified_cases
from pilot import CODE_ONLY, REVISION, STUDENT

ARMS = ("control", "rationale")
CAP = 4096
OUTPUT_INSTRUCTION = (
    "Return one complete runnable C++17 program. "
    "If you include a short explanation, put the program in a cpp code fence."
)


def find_adapter(pilot, arm, ids, plan_hash):
    folder = pilot / arm
    paths = [folder / "training", *sorted(folder.glob("retry-*/training")),
             *sorted(folder.glob("training-retry-*"))]
    matches = []
    for path in paths:
        metadata = path / "sft_metadata.json"
        if not metadata.is_file():
            continue
        row = load(metadata)
        if row["status"] != "completed":
            continue
        provenance = row["provenance"]
        if (not row["adapter_parameters_changed"] or not row["coverage"]["complete"]
                or row["coverage"]["unique_problems"] != len(ids)
                or row["epoch"] != 1 or row["optimizer_steps"] != 4
                or (row["model"], row["revision"]) != (STUDENT, REVISION)
                or (provenance["arm"], provenance["plan_sha256"]) != (arm, plan_hash)
                or sorted(provenance["selected_training_ids"]) != ids):
            raise ValueError(f"Incompatible completed training record: {metadata}")
        target = folder / "training_targets.jsonl"
        if sha(target) != provenance["targets_sha256"]:
            raise ValueError(f"Training target provenance mismatch: {target}")
        adapter = path / "adapter"
        if not all((adapter / name).is_file() for name in ("adapter_config.json", "adapter_model.safetensors")):
            raise ValueError(f"Incomplete adapter: {adapter}")
        matches.append(adapter)
    if len(matches) != 1:
        raise ValueError(f"Expected one completed {arm} adapter, found {len(matches)}")
    return matches[0]


def contexts_for(prepared, suite, plan):
    contexts = {}
    trained = {row["problem_id"] for row in plan["records"]}
    shared = prepared["validation"]
    if (len(shared) != 20 or set(shared) & trained
            or any(suite["problems"][pid]["split"] != "validation" for pid in shared)):
        raise ValueError("Expected the same disjoint 20-problem validation cohort")
    for pid, context in sorted(shared.items()):
        prompt = context["retry_prompt"]
        if CODE_ONLY not in prompt:
            raise ValueError(f"Unexpected validation prompt: {pid}")
        contexts[pid] = {**context, "retry_prompt": prompt.replace(CODE_ONLY, OUTPUT_INSTRUCTION, 1)}
    return contexts


def verify(args, contexts, adapters, index, meta, suite, suite_path, context_hash):
    compiler = subprocess.check_output(["g++", "--version"], text=True).splitlines()[0]
    target = subprocess.check_output(["g++", "-dumpmachine"], text=True).strip()
    from step1c_weighted_asm import __file__ as scorer_file
    if ((compiler, target) != (meta["compiler"]["version"], meta["compiler"]["target"])
            or sha(Path(scorer_file)) != SCORER_SHA):
        raise ValueError("Use the audited NYU host compiler and assembly scorer")
    os.sched_setaffinity(0, {min(os.sched_getaffinity(0))})
    for arm, adapter in adapters.items():
        expected = {"method": arm, "model": STUDENT, "revision": REVISION, "max_new_tokens": CAP,
                    "validation_ids": list(contexts), "revision_contexts_sha256": context_hash,
                    "adapter_weights_sha256": sha(adapter / "adapter_model.safetensors"), "do_sample": False}
        saved = load(args.output / arm / "run_meta.json")
        if any(saved.get(key) != value for key, value in expected.items()):
            raise ValueError(f"Generation provenance mismatch: {arm}")
    weights = meta["assembly"]["weights"]
    seeds = args.work / "grpo/human-optimization-training/seeds-56067/validation"
    rows = {}
    for pid, context in contexts.items():
        source = seeds / f"{pid}.seed.cpp"
        if sha(source) != context["seed_sha256"]:
            raise ValueError(f"Validation seed changed: {pid}")
        text = source.read_text()
        cases = verified_cases(suite_path.parent, suite["problems"][pid])
        rows[pid] = {}
        with tempfile.TemporaryDirectory(prefix="rationale-val-") as tmp:
            work = Path(tmp)
            binary, score = tested_build(source, work, "seed", cases, suite_path.parent, index[pid], weights)
            if binary is None or score["weighted_instruction_count"] != context["seed_count"]:
                raise ValueError(f"Validation seed did not reproduce: {pid}")
            for arm in ARMS:
                folder = args.output / arm / pid
                generated = load(folder / "generation.json")
                if (generated["problem_id"] != pid or generated["method"] != arm
                        or (folder / "prompt.txt").read_text() != context["retry_prompt"]):
                    raise ValueError(f"Candidate context mismatch: {folder}")
                if generated.get("hit_token_limit"):
                    result = {**generated, "status": "response_truncated", "passes_original_examples": False}
                else:
                    arm_work = work / arm
                    arm_work.mkdir()
                    result, _ = check_patch(folder, text, binary, context["seed_count"], cases,
                                            suite_path.parent, arm_work, index[pid], weights)
                    if result["status"] == "no_patch":
                        result.update(passes_original_examples=True, weighted_count=context["seed_count"],
                                      count_reduction_percent=0.0)
                    if result["status"] == "cleanup_failed":
                        result["raw_passes_original_examples"] = True
                rows[pid][arm] = result
        print(pid, {arm: rows[pid][arm]["status"] for arm in ARMS}, flush=True)
    models, winners = {}, {}
    for arm in ARMS:
        results = [row[arm] for row in rows.values()]
        winners[arm] = {pid for pid, row in rows.items() if row[arm]["status"] == "verified_improvement"}
        reductions = [rows[pid][arm]["count_reduction_percent"] for pid in winners[arm]]
        models[arm] = {
            "attempts": len(results),
            "all_original_examples_pass": sum(bool(r.get("passes_original_examples")
                                                   or r.get("raw_passes_original_examples")) for r in results),
            "verified_improvements": len(reductions),
            "median_reduction_on_wins_percent": median(reductions) if reductions else None,
            "generated_tokens": sum(r["generated_tokens"] for r in results),
            "statuses": dict(Counter(r["status"] for r in results)),
        }
    report = {"models": models, "control_only_wins": sorted(winners["control"] - winners["rationale"]),
              "rationale_only_wins": sorted(winners["rationale"] - winners["control"]),
              "shared_wins": sorted(winners["control"] & winners["rationale"]),
              "contexts_sha256": context_hash, "problems": rows}
    path = args.output / "comparison_summary.json"
    save(path, report)
    print({key: value for key, value in report.items() if key != "problems"}, flush=True)
    print(f"Validation saved: {path}", flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("phase", choices=("generate", "evaluate"))
    for name in ("work", "project", "pilot", "output"):
        parser.add_argument("--" + name, required=True, type=Path)
    args = parser.parse_args()
    root = args.project / "grpo_inputs"
    index, _, _, meta, audit = inputs(root, 1, 42)
    suite_path = args.work / "grpo/original-examples-v2/manifest.json"
    suite = load_suite(suite_path, audit)
    plan_file = args.pilot / "plan.json"
    plan = load(plan_file)
    prepared = load(args.work / "sft/runs/human-rewrite-sft182-59249/prepared.json")
    for key, path in (("example_suite_sha256", suite_path), ("split_manifest_sha256", audit / "split_manifest.json")):
        if sha(path) != plan[key] or plan[key] != prepared[key]:
            raise ValueError(f"Suite provenance mismatch: {key}")
    ids = sorted(row["problem_id"] for row in plan["records"])
    if len(set(ids)) != 16 or any(suite["problems"][pid]["split"] != "training" for pid in ids):
        raise ValueError("Expected the 16 original pilot training pairs")
    adapters = {arm: find_adapter(args.pilot, arm, ids, sha(plan_file)) for arm in ARMS}
    contexts = contexts_for(prepared, suite, plan)
    context_file = args.output / "contexts.json"

    if args.phase == "generate":
        import torch

        args.output.mkdir(parents=True, exist_ok=True)
        if context_file.is_file() and load(context_file) != contexts:
            raise ValueError("Saved generation contexts have changed")
        save(context_file, contexts)
        for arm, adapter in adapters.items():
            print(f"{arm} adapter: {adapter}", flush=True)
            cfg = SimpleNamespace(method=arm, adapter=adapter, model=STUDENT, revision=REVISION,
                                  max_new_tokens=CAP, compiler_feedback=False, revision_contexts=contexts,
                                  revision_contexts_sha256=sha(context_file))
            generate(cfg, index, list(contexts), audit, args.output)
            gc.collect()
            torch.cuda.empty_cache()
        return
    if load(context_file) != contexts:
        raise ValueError("Evaluation contexts differ from saved generation")
    verify(args, contexts, adapters, index, meta, suite, suite_path, sha(context_file))


if __name__ == "__main__":
    main()
