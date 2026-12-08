#!/usr/bin/env python3
"""Generate and verify one local patch per shortlisted training region."""

import argparse
import os
import re
import subprocess
import tempfile
from collections import Counter
from pathlib import Path
from statistics import median
from types import SimpleNamespace

from ablate_sampled_endl import replace_endl
from benchmark_grpo_runtime import benchmark_problem, human_runtime_gate, paired_wall_interval
from grpo_compiler_feedback import MODEL, REVISION
from grpo_pilot_validation import generate
from grpo_reference_preflight import SCORER_SHA, inputs, load, safe_path, save, sha
from optimize_human_solutions import tested_build
from original_example_suite import load_suite, training_selection, verified_cases


def apply_replacement(source, region, response, edit_format="window"):
    """Apply a single edit inside the preselected source window."""
    lines = source.splitlines(keepends=True)
    start, end = region["start_line"] - 1, region["end_line"]
    original = "".join(lines[start:end])
    if "\n".join(original.splitlines()) != region["source_excerpt"]:
        raise ValueError("Source window differs from the verified scan")
    response = response.strip()
    fence = re.fullmatch(r"```(?:cpp|c\+\+|text)?[ \t]*\n(.*?)```", response, re.S)
    content = fence[1] if fence else response
    if content.strip() == "NO_CHANGE":
        return None
    if edit_format in {"exact", "exact-candidate"}:
        markers = re.findall(r"^(?:<<<<<<< SEARCH|=======|>>>>>>> REPLACE)$", content, re.M)
        match = re.fullmatch(r"<<<<<<< SEARCH\n(.*?)\n=======\n(.*?)\n>>>>>>> REPLACE",
                             content.strip("\n"), re.S)
        if not match or markers != ["<<<<<<< SEARCH", "=======", ">>>>>>> REPLACE"]:
            raise ValueError("Expected a single SEARCH/REPLACE block or NO_CHANGE")
        old, new = match.groups()
        if not old.strip() or original.find(old) == -1 or original.find(old, original.find(old) + 1) != -1:
            raise ValueError("SEARCH must match exactly once within the selected source window")
        replacement = original.replace(old, new, 1)
    else:
        if not fence:
            raise ValueError("Expected one fenced C++ replacement or NO_CHANGE")
        replacement = content.rstrip("\r\n")
        if replacement == original.rstrip("\r\n"):
            return None
        if replacement and (end < len(lines) or original.endswith("\n")):
            replacement += "\n"
    if replacement == original:
        return None
    return "".join(lines[:start]) + replacement + "".join(lines[end:])


def make_prompt(statement, source, region, edit_format):
    remarks = "\n".join(f"Line {r['line']}: {r['message']}" for r in region["gcc_remarks"])
    assembly = "\n".join(region["anchor_assembly_excerpt"])
    instruction = (
        "Return exactly one SEARCH/REPLACE block. Copy a short, unique snippet from the selected range "
        "including exact spaces and indentation, then give its replacement. "
        "Keep the edit as small as possible. Use this format:\n"
        "<<<<<<< SEARCH\noriginal snippet\n=======\nreplacement snippet\n>>>>>>> REPLACE\n"
        if edit_format in {"exact", "exact-candidate"} else
        "Return only one fenced cpp block containing the replacement for the ENTIRE selected range, "
        "including any lines in the range that need to stay. "
    )
    decision = (
        "Propose one plausible behavior-preserving edit for the evaluator to test. "
        "The evaluator will compile and test the edit and measure the result, so submit a candidate "
        "even if you are unsure whether GCC will emit fewer instructions."
        if edit_format == "exact-candidate" else "Return NO_CHANGE if you cannot find a safe edit."
    )
    return (
        "Optimize this accepted C++17 program for lower weighted static assembly count under GCC -O3. "
        "Keep the algorithm, input/output, and behavior for every valid input. Make one local change. "
        "Everything outside the selected line range will remain exactly as given. "
        f"{instruction}{decision}\n\n"
        f"Problem statement:\n{statement}\n\nFull source for context:\n{source}\n"
        f"Replace lines {region['start_line']} through {region['end_line']}, inclusive:\n{region['source_excerpt']}\n\n"
        f"GCC remarks:\n{remarks or '(none)'}\nAssembly near line {region['anchor_line']}:\n{assembly or '(none)'}"
    )


def check_patch(folder, source, seed_binary, seed_count, cases, suite_root, work, problem, weights):
    generation = load(folder / "generation.json")
    result = {"status": generation["status"], "generated_tokens": generation["generated_tokens"],
              "input_tokens": generation.get("input_tokens", 0),
              "source_changed": False, "passes_original_examples": False}
    if generation["status"] != "generated":
        return result, None
    path = folder / "solution.cpp"
    if sha(path) != generation["source_sha256"]:
        raise ValueError(f"Generated patch source changed: {path}")
    text = path.read_text()
    if text == source:
        return {**result, "status": "no_patch"}, None
    result["source_changed"] = True
    binary, score = tested_build(path, work, "raw", cases, suite_root, problem, weights)
    if binary is None:
        return {**result, **score}, None
    cleaned, edits = replace_endl(text)
    if edits:
        normalized = work / "normalized.cpp"
        normalized.write_text(cleaned)
        binary, score = tested_build(normalized, work, "normalized", cases, suite_root, problem, weights)
        if binary is None:
            return {**result, "status": "cleanup_failed", "checks": score}, None
    count = score["weighted_instruction_count"]
    result.update(weighted_count=count, count_reduction_percent=100 * (seed_count - count) / seed_count,
                  passes_original_examples=True)
    if count == seed_count:
        return {**result, "status": "weighted_count_unchanged"}, None
    if count > seed_count:
        return {**result, "status": "weighted_count_increased"}, None
    _, failures, blocks, _ = benchmark_problem({"seed": seed_binary, "patch": binary}, cases, suite_root,
                                                work, problem, 3, 25, 42)
    if failures:
        return {**result, "status": "timing_recheck_failed", "timing_failures": failures}, None
    ratio, interval = paired_wall_interval(blocks, "seed", "patch", 42)
    gate = human_runtime_gate(interval)
    result.update(runtime_gate=gate, wall_time_ratio=ratio, paired_interval_95=interval)
    if gate != "clears":
        return {**result, "status": gate}, None
    return {**result, "status": "verified_improvement"}, cleaned


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("phase", choices=("generate", "evaluate"))
    for flag in ("dataset-root", "example-suite", "seed-manifest", "regions", "run"):
        parser.add_argument("--" + flag, required=True, type=Path)
    parser.add_argument("--count", type=int, default=0,
                        help="Number of seeds sampled with seed 42 (0 scans the entire training cohort)")
    parser.add_argument("--edit-format", choices=("window", "exact", "exact-candidate"), default="window")
    parser.add_argument("--groq-reference", type=Path, help="Reuse prompts from the completed 14B pilot directory")
    parser.add_argument("--repair-from", type=Path, help="Retry failed Groq patches once using evaluator feedback")
    args = parser.parse_args()
    if args.groq_reference and (args.count != 20 or args.edit_format != "exact-candidate"):
        parser.error("The Groq pilot requires --count 20 and --edit-format exact-candidate")
    if args.repair_from and not args.groq_reference:
        parser.error("--repair-from requires --groq-reference")
    index, _, _, metadata, audit = inputs(args.dataset_root.resolve(), 1, 42)
    suite_path = args.example_suite.resolve()
    suite = load_suite(suite_path, audit)
    eligible = set(training_selection(suite, 0, 42))
    selected = training_selection(suite, args.count, 42)
    manifest = load(args.seed_manifest)
    scanned = load(args.regions)
    seeds = manifest["problems"]
    suite_hash, seed_hash = sha(suite_path), sha(args.seed_manifest)
    if (manifest["split"] != "training" or scanned["split"] != "training"
            or scanned["seed_manifest_sha256"] != seed_hash
            or manifest["suite_sha256"] != suite_hash or scanned["example_suite_sha256"] != suite_hash
            or set(seeds) != eligible or set(scanned["problems"]) != eligible):
        raise ValueError("The scan and seeds must cover the same audited training split")

    sources, candidates = {}, {}
    for pid in selected:
        path = safe_path(args.seed_manifest.parent, f"{pid}.seed.cpp")
        if sha(path) != seeds[pid]["seed_sha256"] or scanned["problems"][pid]["seed_sha256"] != seeds[pid]["seed_sha256"]:
            raise ValueError(f"Ranked training seed changed: {pid}")
        sources[pid] = path
        for ordinal, region in enumerate(scanned["problems"][pid]["regions"], 1):
            candidates[f"{pid}-r{ordinal}"] = (pid, region)
    region_hash = sha(args.regions)
    variant = f"{args.edit_format}:{sha(Path(__file__))}"
    model, revision = MODEL, REVISION
    reference_prompts = {}
    if args.groq_reference:
        from groq_patch_generation import MODEL as GROQ_MODEL, REVISION as GROQ_REVISION

        model, revision = GROQ_MODEL, GROQ_REVISION
        reference = args.groq_reference.resolve() / "patches"
        baseline = load(reference / "run_meta.json")
        if ((baseline["model"], baseline["revision"]) != (MODEL, REVISION)
                or baseline["revision_contexts_sha256"] != region_hash
                or not baseline["revision_variant"].startswith("exact-candidate:")
                or baseline["validation_ids"] != sorted(candidates)):
            raise ValueError("Reference prompts must come from the matched Qwen candidate-first pilot")
        for key, (pid, region) in candidates.items():
            prompt = (reference / key / "prompt.txt").read_text()
            if prompt != make_prompt(index[pid]["problem_statement"], sources[pid].read_text(), region, args.edit_format):
                raise ValueError(f"Saved Qwen prompt differs from the reconstructed prompt: {key}")
            reference_prompts[key] = prompt
        variant = "groq:" + variant + ":" + sha(reference / "run_meta.json")
        if args.repair_from:
            mining_path = args.repair_from / "mining_summary.json"
            first = load(mining_path)["results"]
            first_meta = load(args.repair_from / "patches" / "run_meta.json")
            if (first_meta["validation_ids"] != sorted(candidates)
                    or first_meta["revision_variant"] != variant or set(first) != set(candidates)):
                raise ValueError("Repair requires the completed, matched Groq first pass")
            variant += ":repair:" + sha(mining_path)
            repairable = {"compile_error", "invalid_output", "original_example_fail"}
            candidates = {key: value for key, value in candidates.items() if first[key]["status"] in repairable}
            repair_prompts = {}
            for key in candidates:
                previous = args.repair_from / "patches" / key
                row = first[key]
                failed = next((r for r in row.get("examples", []) if r["status"] != "sample_pass"), {})
                diagnostic = (row.get("compiler_error") or load(previous / "generation.json").get("error")
                              or f"Original example {failed.get('number')} failed. "
                                 f"Expected: {failed.get('expected_excerpt', '')} "
                                 f"Observed: {failed.get('actual_excerpt', '')}")
                repair_prompts[key] = (
                    reference_prompts[key] + "\n\nYour previous patch:\n"
                    + (previous / "raw_response.txt").read_text()[:12000]
                    + "\n\nEvaluator feedback:\n" + diagnostic[:3000]
                    + "\nRevise the patch against the ORIGINAL human source. Return one exact SEARCH/REPLACE block."
                )
            reference_prompts = repair_prompts
    if args.phase == "generate":
        texts = {pid: path.read_text() for pid, path in sources.items()}
        prompts = {key: {"retry_prompt": make_prompt(index[pid]["problem_statement"], texts[pid], region,
                                                    args.edit_format),
                         "first_generated_tokens": 0} for key, (pid, region) in candidates.items()}

        def transform(key, text):
            pid, region = candidates[key]
            return apply_replacement(texts[pid], region, text, args.edit_format)

        if args.groq_reference:
            from groq_patch_generation import generate_patches

            generate_patches(reference_prompts, transform, args.run / "patches", region_hash, variant)
            return
        cfg = SimpleNamespace(method="patches", adapter=None, model=MODEL, revision=REVISION, max_new_tokens=1024,
                              revision_contexts=prompts, compiler_feedback=False, revision_contexts_sha256=region_hash,
                              revision_variant=variant, completion_transform=transform)
        generate(cfg, index, sorted(candidates), audit, args.run)
        return

    compiler = subprocess.check_output(["g++", "--version"], text=True).splitlines()[0]
    target = subprocess.check_output(["g++", "-dumpmachine"], text=True).strip()
    if ((compiler, target) != (metadata["compiler"]["version"], metadata["compiler"]["target"])
            or sha(Path(__file__).with_name("step1c_weighted_asm.py")) != SCORER_SHA):
        raise ValueError("Use the audited NYU host compiler and assembly scorer")
    os.sched_setaffinity(0, {min(os.sched_getaffinity(0))})
    generation_dir = args.run / "patches"
    run_meta = load(generation_dir / "run_meta.json")
    if ((run_meta["model"], run_meta["revision"]) != (model, revision)
            or run_meta["revision_contexts_sha256"] != region_hash
            or run_meta["revision_variant"] != variant
            or run_meta["validation_ids"] != sorted(candidates)):
        raise ValueError("Saved generations do not match the opportunity scan")
    verified_dir = args.run / "verified"
    verified_dir.mkdir(exist_ok=False)
    all_results, positives = {}, {}
    weights = metadata["assembly"]["weights"]
    for number, pid in enumerate(selected, 1):
        problem, source = index[pid], sources[pid]
        text = source.read_text()
        regions = scanned["problems"][pid]["regions"]
        regions = [(f"{pid}-r{i}", region) for i, region in enumerate(regions, 1)
                   if f"{pid}-r{i}" in candidates]
        if not regions:
            continue
        cases = verified_cases(suite_path.parent, suite["problems"][pid])
        with tempfile.TemporaryDirectory(prefix="local-patch-") as tmp:
            work = Path(tmp)
            seed, score = tested_build(source, work, "seed", cases, suite_path.parent, problem, weights)
            count = seeds[pid]["seed_count"]
            if seed is None or score["weighted_instruction_count"] != count:
                raise ValueError(f"Ranked training seed did not reproduce: {pid}")
            for key, region in regions:
                candidate_work = work / key
                candidate_work.mkdir()
                result, verified = check_patch(generation_dir / key, text, seed, count, cases, suite_path.parent,
                                               candidate_work, problem, weights)
                if verified is not None:
                    path = verified_dir / f"{key}.cpp"
                    path.write_text(verified)
                    positives[key] = {"problem_id": pid, "region": region, "seed_sha256": seeds[pid]["seed_sha256"],
                                      "source_sha256": sha(path), "source_path": f"verified/{key}.cpp", **result}
                all_results[key] = {"problem_id": pid, "selection_evidence": region["selection_evidence"], **result}
        if number % 20 == 0 or number == len(selected):
            print(f"Checked {number}/{len(selected)} training seeds; verified patches: {len(positives)}", flush=True)
    reductions = [row["count_reduction_percent"] for row in positives.values()]
    summary = {"edit_format": args.edit_format, "training_seeds": len(selected),
               "selected_training_ids": selected, "attempts": len(all_results),
               "model": model, "input_tokens": sum(row["input_tokens"] for row in all_results.values()),
               "generated_tokens": sum(row["generated_tokens"] for row in all_results.values()),
               "source_changes": sum(row["source_changed"] for row in all_results.values()),
               "seeds_with_source_changes": len({row["problem_id"] for row in all_results.values()
                                                 if row["source_changed"]}),
               "passing_changes": sum(row["passes_original_examples"] for row in all_results.values()),
               "lower_weighted_count": sum(row.get("count_reduction_percent", 0) > 0 for row in all_results.values()),
               "verified_patches": len(positives),
               "seeds_with_verified_patch": len({record["problem_id"] for record in positives.values()}),
               "median_verified_reduction_percent": median(reductions) if reductions else None,
               "outcomes": dict(Counter(row["status"] for row in all_results.values()))}
    save(args.run / "verified_patches.json", {"split": "training", "scan_sha256": region_hash,
                                             "seed_manifest_sha256": seed_hash, "patches": positives})
    save(args.run / "mining_summary.json", {**summary, "results": all_results})
    print(summary)


if __name__ == "__main__":
    main()
