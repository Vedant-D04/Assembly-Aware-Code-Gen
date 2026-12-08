#!/usr/bin/env python3
"""Retry four recurring compiler failures with corrected diagnostics and a narrow edit request."""

import argparse
import subprocess
import tempfile
from collections import Counter
from pathlib import Path
from types import SimpleNamespace

from grpo_compiler_feedback import MODEL, REVISION, TOKEN_BUDGET
from grpo_diagnostic import compact_compiler_error, compile_source
from grpo_pilot_validation import generate
from grpo_reference_preflight import SCORER_SHA, inputs, load, save, sha
from grpo_reward_worker import score_completion
from original_example_suite import load_suite, verified_cases
from recheck_original_examples import check_endl_cleanup
from step2_qwen14b_baseline import PROMPT

CASES = {"p00807": "training", "p00968": "validation", "p03452": "validation", "p03517": "validation"}


def minimal_repair_prompt(statement, code, diagnostic):
    return (PROMPT.format(statement=statement) + "\nPrevious source:\n" + code
            + "\nGCC reported the following errors:\n" + diagnostic
            + "\nMake only the source changes needed to resolve these compiler errors. "
              "Keep the current algorithm and input/output behavior. Check any related declarations "
              "or types affected by each change. Return the full repaired C++17 source only.")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("phase", choices=("prepare", "generate", "evaluate"))
    for name in ("dataset-root", "example-suite", "previous", "guided-run", "run"):
        parser.add_argument("--" + name, type=Path, required=True)
    args = parser.parse_args()
    root, suite_path = args.dataset_root.resolve(), args.example_suite.resolve()
    index, humans, _, metadata, audit = inputs(root, 1, 42)
    suite = load_suite(suite_path, audit)
    weights = metadata["assembly"]["weights"]
    manifest = args.run / "contexts.json"
    if args.phase != "generate":
        compiler = subprocess.check_output(["g++", "--version"], text=True).splitlines()[0]
        target = subprocess.check_output(["g++", "-dumpmachine"], text=True).strip()
        if ((compiler, target) != (metadata["compiler"]["version"], metadata["compiler"]["target"])
                or sha(Path(__file__).with_name("step1c_weighted_asm.py")) != SCORER_SHA):
            raise ValueError("Use the audited NYU compiler and scorer")
    if args.phase == "prepare":
        args.run.mkdir(parents=True, exist_ok=False)
        contexts = {}
        prior = load(args.guided_run / "summary.json")["cases"]
        for pid, split in CASES.items():
            if suite["problems"][pid]["split"] != split or prior[pid]["split"] != split:
                raise ValueError(f"Unexpected dataset split for {pid}")
            folder = args.previous / f"first-{split}" / "base" / pid
            source = (folder / "solution.cpp").resolve()
            generation = load(folder / "generation.json")
            if generation["source_sha256"] != sha(source):
                raise ValueError(f"Saved first answer changed: {pid}")
            with tempfile.TemporaryDirectory() as temp:
                _, result = compile_source(source, Path(temp), "candidate", weights)
            if result["status"] != "compile_error":
                raise ValueError(f"Original compile error did not reproduce: {pid}")
            error = compact_compiler_error(result["compiler_error"].replace(str(source), "solution.cpp"), 1600)
            contexts[pid] = {"retry_prompt": minimal_repair_prompt(index[pid]["problem_statement"], source.read_text(), error),
                             "first_generated_tokens": generation["generated_tokens"],
                             "source_sha256": generation["source_sha256"], "prior_error": error,
                             "prior_outcomes": {arm: row["status"] for arm, row in prior[pid]["conditions"].items()}}
        save(manifest, {"suite_sha256": sha(suite_path), "problems": contexts})
        return
    saved = load(manifest)
    contexts = saved["problems"]
    if set(contexts) != set(CASES) or saved["suite_sha256"] != sha(suite_path):
        raise ValueError("The original examples or repair cohort changed")
    if args.phase == "generate":
        cfg = SimpleNamespace(method="base", adapter=None, model=MODEL, revision=REVISION,
                              max_new_tokens=TOKEN_BUDGET, revision_contexts=contexts,
                              revision_contexts_sha256=sha(manifest), compiler_feedback=False,
                              revision_variant="minimal_compiler_repair")
        generate(cfg, index, sorted(contexts), audit, args.run / "generation")
        return

    gen = load(args.run / "generation/base/run_meta.json")
    if (gen["revision_contexts_sha256"] != sha(manifest) or gen["validation_ids"] != sorted(contexts)
            or (gen["model"], gen["revision"]) != (MODEL, REVISION)):
        raise ValueError("Saved repairs do not match the pinned experiment")
    rows = {}
    for pid, context in contexts.items():
        folder = args.run / "generation/base" / pid
        record = load(folder / "generation.json")
        row = {"status": record["status"], "prior_outcomes": context["prior_outcomes"],
               "original_diagnostic": context["prior_error"], "generated_tokens": record["generated_tokens"]}
        if record["status"] in {"generated", "invalid_output"}:
            with tempfile.TemporaryDirectory() as temp:
                work = Path(temp)
                scored = score_completion(pid, (folder / "raw_response.txt").read_text(), root, work, index,
                                          humans, weights, suite_path, suite, alpha=0.0)
                row.update(scored)
                if record["status"] == "generated" and scored["source_sha256"] != record["source_sha256"]:
                    raise ValueError(f"Saved repaired source changed: {pid}")
                if scored["status"] == "sample_pass":
                    cases = verified_cases(suite_path.parent, suite["problems"][pid])
                    row["cleanup_check"] = check_endl_cleanup(folder / "solution.cpp", scored, cases,
                                                               suite_path.parent, work, index[pid], weights)
        row["same_source_as_first"] = row.get("source_sha256") == context["source_sha256"]
        rows[pid] = row
        print(pid, row["status"], "prior retries", row["prior_outcomes"], "same source", row["same_source_as_first"],
              "cleaned count", row.get("cleanup_check", {}).get("weighted_instruction_count"), flush=True)
    summary = {"cohort": "four recurring compiler failures", "outcomes": dict(Counter(r["status"] for r in rows.values())),
               "per_problem": rows}
    save(args.run / "summary.json", summary)
    print(f"Saved {args.run / 'summary.json'}")


if __name__ == "__main__":
    main()
