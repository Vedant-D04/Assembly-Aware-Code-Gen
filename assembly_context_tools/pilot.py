"""Compare source-only and source-plus-assembly prompts on the same 20 problems."""

import argparse
import gc
import os
import subprocess
import tempfile
from collections import Counter
from pathlib import Path
from statistics import median
from types import SimpleNamespace

import step1c_weighted_asm as scorer
from grpo_compiler_feedback import MODEL, REVISION
from grpo_pilot_validation import generate
from grpo_reference_preflight import SCORER_SHA, inputs, load, save, sha
from mine_local_optimization_patches import check_patch
from optimize_human_solutions import tested_build
from original_example_suite import load_suite, verified_cases

ARMS = ("source_only", "with_assembly")
CAP = 4096
FLAGS = ["-std=c++17", "-O3", "-fno-asynchronous-unwind-tables"]
WEIGHTS = {"default": 1, "multiply": 3, "divide": 10}
PROMPT = """Rewrite the accepted C++17 program to reduce its weighted static assembly instruction count
when both versions are compiled with the same x86-64 GCC settings:
g++ -std=c++17 -O3 -fno-asynchronous-unwind-tables.

The scorer weights multiplication instructions by 3, division instructions by 10, and other
instructions by 1. You may make multiple coordinated changes across the program. Preserve the
underlying algorithm and behavior on all valid inputs, including input parsing, output order,
tie handling, boundary cases, loop bounds, and state used by later iterations or recursion.

Keep measured execution time within 2.5% of the accepted program (candidate/seed runtime <= 1.025).
The evaluator will run the programs on the same original examples and use paired timings.
Static count measures instructions in the compiler listing. Runtime also depends on how often
instructions execute, memory access, branch behavior, allocation, and library work. Avoid
shrinking the listing by moving work into a hot loop, increasing allocations or function-call
overhead, or doing more work as the input grows. Keep the accepted program if you cannot identify
a behavior-preserving improvement that is likely to meet both constraints.

Return one complete runnable C++17 program in a cpp code block.
"""


def check_compiler(meta):
    compiler = subprocess.check_output(["g++", "--version"], text=True).splitlines()[0]
    target = subprocess.check_output(["g++", "-dumpmachine"], text=True).strip()
    if ((compiler, target) != (meta["compiler"]["version"], meta["compiler"]["target"])
            or sha(Path(scorer.__file__)) != SCORER_SHA or scorer.FLAGS != FLAGS
            or meta["assembly"]["weights"] != WEIGHTS):
        raise ValueError("Use the audited NYU host compiler, scorer, flags, and weights")


def prompts(statement, source, count, assembly, excerpt_mode=False):
    common = (f"{PROMPT}\nProblem statement:\n{statement}\n\n"
              f"Starting weighted static count: {count:g}\n\nAccepted C++17:\n{source}")
    assembly_title = ("Selected GCC -O3 assembly excerpts for the accepted C++17 program (other regions omitted):"
                      if excerpt_mode else "Full GCC -O3 assembly for the accepted C++17 program:")
    return {
        "source_only": common,
        "with_assembly": f"{common}\n\n{assembly_title}\n{assembly}",
    }


def prepare(args, selected, index, excerpt_builder=None):
    args.run.mkdir(parents=True, exist_ok=True)
    listing = args.run / "assembly"
    listing.mkdir(exist_ok=True)
    manifest = {"problems": {}, "prepared_sha256": sha(args.prepared), "example_suite_sha256": sha(args.suite)}
    for pid, row in selected.items():
        seed = args.seeds / f"{pid}.seed.cpp"
        if sha(seed) != row["seed_sha256"]:
            raise ValueError(f"Seed source changed: {pid}")
        path = listing / f"{pid}.s"
        subprocess.run(["g++", *FLAGS, "-S", str(seed), "-o", str(path)], check=True, timeout=60)
        assembly = path.read_text()
        _, count, _ = scorer.score_assembly(assembly, WEIGHTS)
        if count <= 0 or count != row["seed_count"]:
            raise ValueError(f"Seed count changed for {pid}: {count} vs {row['seed_count']}")
        excerpt = None
        if args.excerpt_mode:
            if excerpt_builder is None:
                from rewrite_assisted_full_tools.map_assembly import compile_candidates

                excerpt_builder = compile_candidates
            variants = excerpt_builder(seed, assembly)
            if not variants:
                raise ValueError(f"No verified assembly excerpt mapping: {pid}")
            excerpt = variants[0]
        manifest["problems"][pid] = {
            "seed_sha256": row["seed_sha256"], "seed_count": count, "assembly_sha256": sha(path),
            "prompts": prompts(index[pid]["problem_statement"], seed.read_text(), count,
                               excerpt["assembly"] if excerpt else assembly, args.excerpt_mode),
        }
        detail = f", {excerpt['instructions_shown']} instructions in excerpts" if excerpt else ""
        print(f"{pid}: {count:g} weighted instructions, {path.stat().st_size} assembly bytes{detail}", flush=True)
    save(args.run / "prompt_manifest.json", manifest)


def validated_manifest(args, selected):
    path = args.run / "prompt_manifest.json"
    manifest = load(path)
    rows = manifest["problems"]
    if (set(rows) != set(selected) or manifest["prepared_sha256"] != sha(args.prepared)
            or manifest["example_suite_sha256"] != sha(args.suite)):
        raise ValueError("Saved prompts do not match the audited cohort")
    for pid, row in rows.items():
        listing = args.run / "assembly" / f"{pid}.s"
        if row["assembly_sha256"] != sha(listing):
            raise ValueError(f"Compiler listing changed: {pid}")
        if (row["seed_sha256"], row["seed_count"]) != (selected[pid]["seed_sha256"], selected[pid]["seed_count"]):
            raise ValueError(f"Prepared seed changed: {pid}")
    return rows, sha(path)


def generate_pair(args, rows, digest, index, audit):
    import torch
    from transformers import AutoConfig, AutoTokenizer

    tokenizer = AutoTokenizer.from_pretrained(MODEL, revision=REVISION, use_fast=True)
    limit = AutoConfig.from_pretrained(MODEL, revision=REVISION).max_position_embeddings
    lengths = {}
    for arm in ARMS:
        lengths[arm] = {}
        for pid, row in rows.items():
            chat = tokenizer.apply_chat_template([{"role": "user", "content": row["prompts"][arm]}],
                                                 tokenize=False, add_generation_prompt=True)
            tokens = len(tokenizer(chat)["input_ids"])
            if tokens + CAP > limit:
                raise ValueError(f"{arm}/{pid}: {tokens} input tokens exceed context with {CAP} output tokens")
            lengths[arm][pid] = tokens
    save(args.run / "input_lengths.json", lengths)
    print("Longest inputs:", {arm: max(counts.values()) for arm, counts in lengths.items()}, flush=True)
    del tokenizer

    for arm in ARMS:
        cfg = SimpleNamespace(method=arm, adapter=None, model=MODEL, revision=REVISION,
                              max_new_tokens=CAP, compiler_feedback=False,
                              revision_contexts_sha256=digest, revision_variant="assembly_context_pilot",
                              revision_contexts={pid: {"retry_prompt": row["prompts"][arm],
                                                       "first_generated_tokens": 0}
                                                 for pid, row in rows.items()})
        generate(cfg, index, list(rows), audit, args.run)
        gc.collect()
        torch.cuda.empty_cache()


def candidate(args, pid, arm, row, source, seed_binary, cases, work, problem):
    folder = args.run / arm / pid
    gen = load(folder / "generation.json")
    if (gen["method"], gen["problem_id"], (folder / "prompt.txt").read_text()) != (arm, pid, row["prompts"][arm]):
        raise ValueError(f"Candidate prompt or ID mismatch: {folder}")
    if gen.get("hit_token_limit"):
        return {**gen, "status": "response_truncated", "passes_original_examples": False}
    result, _ = check_patch(folder, source, seed_binary, row["seed_count"], cases,
                            args.suite.parent, work, problem, WEIGHTS)
    if gen["status"] == "generated" and result["status"] in {"no_patch", "cleanup_failed"}:
        result["passes_original_examples"] = True
    return result


def summarize(results, arms=ARMS):
    method_summary, paired = {}, {}
    for arm in arms:
        rows = [pair[arm] for pair in results.values()]
        wins = [r for r in rows if r["status"] == "verified_improvement"]
        method_summary[arm] = {
            "attempts": len(rows),
            "passed_all_original_examples": sum(row.get("passes_original_examples", False) for row in rows),
            "lower_weighted_count": sum(row.get("count_reduction_percent", 0) > 0 for row in rows),
            "verified_wins": len(wins),
            "median_reduction_on_wins_percent": median(r["count_reduction_percent"] for r in wins) if wins else None,
            "generated_tokens": sum(row["generated_tokens"] for row in rows),
            "statuses": dict(Counter(row["status"] for row in rows)),
        }
    for label, passes in (("correctness", lambda row: row.get("passes_original_examples", False)),
                          ("verified_wins", lambda row: row["status"] == "verified_improvement")):
        left, right = ({pid for pid, pair in results.items() if passes(pair[arm])} for arm in arms)
        left_key, right_key = ("source_only", "assembly_only") if arms == ARMS else (
            f"{arms[0]}_only", f"{arms[1]}_only")
        paired[label] = {right_key: sorted(right - left), left_key: sorted(left - right),
                         "both": sorted(left & right)}
    return {"methods": method_summary, "paired": paired, "problems": results}


def evaluate(args, rows, digest, index, suite, adapter_hashes=None):
    os.sched_setaffinity(0, {min(os.sched_getaffinity(0))})
    adapter_hashes = dict.fromkeys(ARMS) if adapter_hashes is None else adapter_hashes
    arms = tuple(adapter_hashes)
    for arm in arms:
        config = load(args.run / arm / "run_meta.json")
        expected = {"method": arm, "model": MODEL, "revision": REVISION, "max_new_tokens": CAP,
                    "validation_ids": list(rows), "revision_contexts_sha256": digest,
                    "adapter_weights_sha256": adapter_hashes[arm], "do_sample": False}
        if any(config.get(key) != value for key, value in expected.items()):
            raise ValueError(f"Generation provenance mismatch: {arm}")
    results = {}
    for pid, row in rows.items():
        cases = verified_cases(args.suite.parent, suite["problems"][pid])
        seed = args.seeds / f"{pid}.seed.cpp"
        if sha(seed) != row["seed_sha256"]:
            raise ValueError(f"Seed changed: {pid}")
        source = seed.read_text()
        with tempfile.TemporaryDirectory(prefix="asm-context-eval-") as tmp:
            tmp = Path(tmp)
            baseline, score = tested_build(seed, tmp, "seed", cases, args.suite.parent, index[pid], WEIGHTS)
            if baseline is None or score["weighted_instruction_count"] != row["seed_count"]:
                raise ValueError(f"Seed did not reproduce: {pid}")
            results[pid] = {}
            for arm in arms:
                work = tmp / arm
                work.mkdir()
                results[pid][arm] = candidate(args, pid, arm, row, source, baseline, cases, work, index[pid])
        print(pid, {arm: result["status"] for arm, result in results[pid].items()}, flush=True)
    report = {**summarize(results, arms), "prompt_manifest_sha256": digest, "runtime_margin": 0.025,
              "evaluation_split": "validation", "uses_endl_cleanup": True,
              "assembly_input": "excerpts" if args.excerpt_mode else "full",
              "adapter_weights_sha256": adapter_hashes}
    path = args.run / "comparison_summary.json"
    save(path, report)
    print({k: v for k, v in report.items() if k != "problems"}, flush=True)
    print(f"Saved: {path}", flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("phase", choices=("prepare", "generate", "evaluate"))
    parser.add_argument("--excerpt-mode", action="store_true")
    for name in ("work", "project", "run"):
        parser.add_argument("--" + name, required=True, type=Path)
    args = parser.parse_args()
    args.prepared = args.work / "sft/runs/human-rewrite-sft182-59249/prepared.json"
    args.suite = args.work / "grpo/original-examples-v2/manifest.json"
    args.seeds = args.work / "grpo/human-optimization-training/seeds-56067/validation"
    index, _, _, meta, audit = inputs(args.project / "grpo_inputs", 1, 42)
    suite = load_suite(args.suite, audit)
    prepared = load(args.prepared)
    selected = dict(sorted(prepared["validation"].items()))
    if (len(selected) != 20 or any(suite["problems"][pid]["split"] != "validation" for pid in selected)
            or prepared["example_suite_sha256"] != sha(args.suite)
            or prepared["split_manifest_sha256"] != sha(audit / "split_manifest.json")):
        raise ValueError("Expected the same 20 audited validation problems")
    if args.phase != "generate":
        check_compiler(meta)
    if args.phase == "prepare":
        prepare(args, selected, index)
    else:
        rows, digest = validated_manifest(args, selected)
        if args.phase == "generate":
            generate_pair(args, rows, digest, index, audit)
        else:
            evaluate(args, rows, digest, index, suite)


if __name__ == "__main__":
    main()
