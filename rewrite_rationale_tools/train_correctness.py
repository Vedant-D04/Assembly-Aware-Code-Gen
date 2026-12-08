"""Compare generated correctness on the 16 rationale-pilot training problems."""

import argparse
import gc
import subprocess
import tempfile
from collections import Counter
from pathlib import Path
from types import SimpleNamespace

import step1c_weighted_asm as scorer
from grpo_diagnostic import compile_source
from recheck_original_examples import check_examples
from validate import (
    ARMS, CAP, CODE_ONLY, OUTPUT_INSTRUCTION, REVISION, SCORER_SHA, STUDENT,
    find_adapter, generate, inputs, load, load_suite, save, sha, verified_cases,
)

METHODS = ("base", *ARMS)


def make_contexts(plan, suite):
    contexts = {}
    for row in sorted(plan["records"], key=lambda row: row["problem_id"]):
        pid = row["problem_id"]
        prompt = row["prompt"]
        if pid in contexts or suite["problems"][pid]["split"] != "training":
            raise ValueError(f"Expected a unique training problem: {pid}")
        if CODE_ONLY not in prompt:
            raise ValueError(f"Expected the audited seed prompt: {pid}")
        contexts[pid] = {"retry_prompt": prompt.replace(CODE_ONLY, OUTPUT_INSTRUCTION, 1),
                         "first_generated_tokens": 0}
    if len(contexts) != 16:
        raise ValueError("Expected the original 16 training problems")
    return contexts


def check_candidate(folder, pid, method, context, cases, suite_root, problem, weights):
    row = load(folder / "generation.json")
    if (row["problem_id"] != pid or row["method"] != method
            or (folder / "prompt.txt").read_text() != context["retry_prompt"]):
        raise ValueError(f"Candidate provenance mismatch: {folder}")
    result = {"status": row["status"], "generated_tokens": row["generated_tokens"]}
    if row.get("hit_token_limit"):
        return {**result, "status": "response_truncated"}
    if row["status"] != "generated":
        return result
    source = folder / "solution.cpp"
    if sha(source) != row["source_sha256"]:
        raise ValueError(f"Candidate source changed: {source}")
    with tempfile.TemporaryDirectory(prefix="rationale-train-check-") as tmp:
        work = Path(tmp)
        binary, build = compile_source(source, work, "candidate", weights)
        if binary is None:
            return {**result, **build}
        checks = check_examples(binary, cases, suite_root, work, problem)
    passed = all(check["status"] == "sample_pass" for check in checks)
    return {**result, **build, "status": "sample_pass" if passed else "original_example_fail",
            "examples": checks}


def evaluate(output, contexts, adapters, index, meta, suite, suite_path, context_hash):
    compiler = subprocess.check_output(["g++", "--version"], text=True).splitlines()[0]
    target = subprocess.check_output(["g++", "-dumpmachine"], text=True).strip()
    if ((compiler, target) != (meta["compiler"]["version"], meta["compiler"]["target"])
            or sha(Path(scorer.__file__)) != SCORER_SHA):
        raise ValueError("Use the audited NYU host compiler and scorer")
    for method, adapter in adapters.items():
        expected = {
            "method": method, "model": STUDENT, "revision": REVISION, "max_new_tokens": CAP,
            "validation_ids": list(contexts), "revision_contexts_sha256": context_hash, "do_sample": False,
            "adapter_weights_sha256": sha(adapter / "adapter_model.safetensors") if adapter else None,
        }
        saved = load(output / method / "run_meta.json")
        if any(saved.get(key) != value for key, value in expected.items()):
            raise ValueError(f"Generation metadata mismatch: {method}")
    rows = {}
    for pid, context in contexts.items():
        cases = verified_cases(suite_path.parent, suite["problems"][pid])
        rows[pid] = {method: check_candidate(output / method / pid, pid, method, context, cases,
                                              suite_path.parent, index[pid], meta["assembly"]["weights"])
                     for method in METHODS}
        print(pid, {method: row["status"] for method, row in rows[pid].items()}, flush=True)
    passing = {method: {pid for pid in rows if rows[pid][method]["status"] == "sample_pass"}
               for method in METHODS}
    summary = {}
    for method in METHODS:
        summary[method] = {
            "passed_all_original_examples": len(passing[method]),
            "attempts": len(rows),
            "statuses": dict(Counter(row[method]["status"] for row in rows.values())),
            "gained_vs_base": sorted(passing[method] - passing["base"]),
            "lost_vs_base": sorted(passing["base"] - passing[method]),
        }
    report = {"split": "training", "methods": summary,
              "rationale_only_passes": sorted(passing["rationale"] - passing["control"]),
              "control_only_passes": sorted(passing["control"] - passing["rationale"]),
              "problems": rows}
    path = output / "training_correctness_summary.json"
    save(path, report)
    print({key: value for key, value in report.items() if key != "problems"}, flush=True)
    print(f"Saved {path}", flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("phase", choices=("generate", "evaluate"))
    for name in ("work", "project", "pilot", "output"):
        parser.add_argument("--" + name, required=True, type=Path)
    args = parser.parse_args()
    index, _, _, meta, audit = inputs(args.project / "grpo_inputs", 1, 42)
    suite_path = args.work / "grpo/original-examples-v2/manifest.json"
    suite = load_suite(suite_path, audit)
    plan_file = args.pilot / "plan.json"
    plan = load(plan_file)
    for key, path in (("example_suite_sha256", suite_path), ("split_manifest_sha256", audit / "split_manifest.json")):
        if sha(path) != plan[key]:
            raise ValueError(f"Pilot provenance mismatch: {key}")
    contexts = make_contexts(plan, suite)
    ids = list(contexts)
    adapters = {"base": None, **{arm: find_adapter(args.pilot, arm, ids, sha(plan_file)) for arm in ARMS}}
    context_file = args.output / "contexts.json"
    if args.phase == "evaluate":
        if load(context_file) != contexts:
            raise ValueError("Evaluation contexts differ from saved generation")
        evaluate(args.output, contexts, adapters, index, meta, suite, suite_path, sha(context_file))
        return

    import torch

    args.output.mkdir(parents=True, exist_ok=True)
    if context_file.is_file() and load(context_file) != contexts:
        raise ValueError("Saved generation contexts have changed")
    save(context_file, contexts)
    for method, adapter in adapters.items():
        print(f"{method}: {adapter or STUDENT}", flush=True)
        cfg = SimpleNamespace(method=method, adapter=adapter, model=STUDENT, revision=REVISION,
                              max_new_tokens=CAP, compiler_feedback=False, revision_contexts=contexts,
                              revision_contexts_sha256=sha(context_file), revision_variant="training_correctness")
        generate(cfg, index, ids, audit, args.output)
        gc.collect()
        torch.cuda.empty_cache()


if __name__ == "__main__":
    main()
