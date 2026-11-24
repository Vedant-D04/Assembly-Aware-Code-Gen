#!/usr/bin/env python3
"""Iteratively optimize Qwen2.5-Coder-1.5B with original-sample-only feedback.

The standard-prompting baseline (from audited dataset) is immutable input.
Refinement and acceptance use original samples only. The selected final
solution is re-evaluated once with the full test suite after refinement; that
full evaluation never affects selection but documents feasibility.

Requires:
  - Completed audited dataset in data/dataset_audit_nyu/
  - Completed standard-prompting baseline in data/qwen15b_prompting/standard
"""

import argparse
import copy
import fcntl
import hashlib
import importlib.metadata
import json
import math
import os
import random
import shutil
import statistics
import subprocess
import sys
from collections import Counter
from pathlib import Path

import step2_qwen15b_baseline as baseline
import step2_qwen15b_prompting as prompting


REFINEMENT_TEMPLATE = """Improve the following C++17 solution.

Refinement attempt: {iteration}
Original problem statement:
{statement}

Best accepted solution status: {best_status}
Best accepted public-test feedback:
{best_feedback}
Best accepted weighted static assembly count: {best_score}

Latest attempted solution status: {latest_status}
Latest attempted public-test feedback:
{latest_feedback}
Latest attempted weighted static assembly count: {latest_score}
Latest attempt rejection reason: {rejection_reason}
Compiler diagnostics, if any:
{compiler_feedback}

Latest attempted C++17 solution:
```cpp
{source}
```

Return a complete C++17 source code solution only. Preserve correctness for
all valid inputs and the required input/output format. Reduce the weighted
static assembly instruction count after GCC -O3 where possible. Try a
different approach from the latest rejected candidate when a rejection reason
is present. Do not include explanations or markdown.
"""


def atomic_json(path, value):
    temporary = path.with_suffix(path.suffix + ".tmp")
    with temporary.open("w") as handle:
        json.dump(value, handle, indent=2, allow_nan=False)
        handle.write("\n")
        handle.flush()
        os.fsync(handle.fileno())
    temporary.replace(path)


def digest(path):
    checksum = hashlib.sha256()
    with path.open("rb") as handle:
        for chunk in iter(lambda: handle.read(1024 * 1024), b""):
            checksum.update(chunk)
    return checksum.hexdigest()


def numeric_score(value):
    return value if isinstance(value, (int, float)) and math.isfinite(value) else None


def source_hash(source):
    return hashlib.sha256(source.encode()).hexdigest()


def public_problem_row(row):
    """Return a shallow row copy with private tests removed."""
    public = copy.copy(row)
    public["public_tests"] = list(row["public_tests"])
    public["private_tests"] = []
    return public


def evaluate_public(source, row, root, weights, evaluator=baseline.evaluate):
    """Evaluate only original sample test without mutating the dataset row.

    The audited dataset contains exactly 1 original sample (public test) and 0 private tests.
    This function evaluates the original sample only.
    """
    result = evaluator(source, public_problem_row(row), root, weights)
    result["evaluation_scope"] = "original_sample"
    return result


def evaluate_full(source, row, root, weights, evaluator=baseline.evaluate):
    """Evaluate all tests: original sample + all private tests (from audited dataset: 1 original only).

    This is a re-evaluation for feasibility checking only; never affects acceptance.
    """
    result = evaluator(source, row, root, weights)
    result["evaluation_scope"] = "full"
    return result


def decide_acceptance(current_status, current_score, candidate_status, candidate_score):
    if candidate_status != "correct":
        if current_status == "correct":
            return False, "candidate_not_public_correct_preserve_best"
        return False, "candidate_not_public_correct"
    candidate_score = numeric_score(candidate_score)
    if candidate_score is None:
        return False, "public_correct_candidate_missing_assembly_score"
    if current_status != "correct":
        return True, "candidate_public_corrected_current_solution"
    current_score = numeric_score(current_score)
    if current_score is None:
        return False, "best_public_correct_missing_assembly_score"
    if candidate_score < current_score:
        return True, "strictly_lower_public_correct_assembly_score"
    if candidate_score == current_score:
        return False, "public_assembly_score_not_strictly_lower"
    return False, "public_assembly_score_not_lower"


def percentage_reduction(initial_score, final_score):
    initial_score = numeric_score(initial_score)
    final_score = numeric_score(final_score)
    if initial_score is None or final_score is None or initial_score <= 0:
        return None
    return 100 * (initial_score - final_score) / initial_score


def cumulative_tokens(baseline_result, iteration_results):
    """Backward-compatible wrapper returning only cumulative fields for step5 CSV export.

    For detailed baseline/iterative breakdown, use cumulative_tokens_detailed().

    Returns: {
        "input_tokens": int,  # = cumulative_input_tokens
        "generated_tokens": int,  # = cumulative_generated_tokens
        "model_calls": int,  # = cumulative_model_calls
        "skipped_prompt_tokens": int,
    }
    """
    detailed = cumulative_tokens_detailed(baseline_result, iteration_results)
    return {
        "input_tokens": detailed["cumulative_input_tokens"],
        "generated_tokens": detailed["cumulative_generated_tokens"],
        "model_calls": detailed["cumulative_model_calls"],
        "skipped_prompt_tokens": detailed["skipped_prompt_tokens"],
    }


def cumulative_tokens_detailed(baseline_result, iteration_results):
    """Count tokens with detailed baseline vs iterative breakdown.

    Separates baseline (iteration 0) from additional refinement tokens.
    Enforces strict validation: model_call must be boolean, token counts nonnegative integers,
    and all required fields present.

    Returns: {
        "baseline_input_tokens": int,
        "baseline_generated_tokens": int,
        "iterative_input_tokens": int,
        "iterative_generated_tokens": int,
        "cumulative_input_tokens": int,
        "cumulative_generated_tokens": int,
        "skipped_prompt_tokens": int,
        "baseline_model_calls": int,
        "iterative_model_calls": int,
        "cumulative_model_calls": int,
        # Backward-compatible aliases for step5
        "input_tokens": int,  # = cumulative_input_tokens
        "generated_tokens": int,  # = cumulative_generated_tokens
        "model_calls": int,  # = cumulative_model_calls
    }
    """
    def validate_token_record(record, context):
        """Validate that a token record has required fields with correct types and ranges."""
        if not isinstance(record, dict):
            raise TypeError(f"Token record must be dict: {context}")

        # Require model_call to be boolean
        if "model_call" not in record:
            raise KeyError(f"Missing required field 'model_call': {context}")
        if not isinstance(record["model_call"], bool):
            raise TypeError(f"model_call must be boolean: {context}, got {type(record['model_call'])}")

        # Require input_tokens and generated_tokens to be nonnegative integers
        for field in ["input_tokens", "generated_tokens"]:
            if field not in record:
                raise KeyError(f"Missing required field '{field}': {context}")
            value = record[field]
            if type(value) is not int:
                raise TypeError(f"{field} must be int: {context}, got {type(value)}")
            if value < 0:
                raise ValueError(f"{field} must be nonnegative: {context}, got {value}")

    baseline_input = 0
    baseline_generated = 0
    baseline_calls = 0
    iterative_input = 0
    iterative_generated = 0
    iterative_calls = 0
    skipped_prompt = 0

    # Process baseline (iteration 0)
    validate_token_record(baseline_result, "baseline iteration_0")
    input_count = baseline_result["input_tokens"]
    if baseline_result["model_call"]:
        baseline_input += input_count
        baseline_generated += baseline_result["generated_tokens"]
        baseline_calls += 1
    else:
        skipped_prompt += input_count

    # Process refinement iterations (iteration 1+)
    for i, result in enumerate(iteration_results):
        validate_token_record(result, f"iteration_{i+1}")
        input_count = result["input_tokens"]
        if result["model_call"]:
            iterative_input += input_count
            iterative_generated += result["generated_tokens"]
            iterative_calls += 1
        else:
            skipped_prompt += input_count

    cumulative_input = baseline_input + iterative_input
    cumulative_generated = baseline_generated + iterative_generated
    cumulative_calls = baseline_calls + iterative_calls

    return {
        "baseline_input_tokens": baseline_input,
        "baseline_generated_tokens": baseline_generated,
        "iterative_input_tokens": iterative_input,
        "iterative_generated_tokens": iterative_generated,
        "cumulative_input_tokens": cumulative_input,
        "cumulative_generated_tokens": cumulative_generated,
        "skipped_prompt_tokens": skipped_prompt,
        "baseline_model_calls": baseline_calls,
        "iterative_model_calls": iterative_calls,
        "cumulative_model_calls": cumulative_calls,
        # Backward-compatible aliases for step5 analysis
        "input_tokens": cumulative_input,
        "generated_tokens": cumulative_generated,
        "model_calls": cumulative_calls,
    }


def correctness_feedback(result):
    """Describe only the public evaluator's actual result schema."""
    status = result.get("status")
    if status in {"compile_error", "compile_timeout"}:
        return f"Compilation failed with status {status}; no public tests were executed."
    if status == "invalid_output":
        return "The model response did not contain one complete C++17 program; no tests were executed."
    test_results = result.get("test_results", [])
    total = result.get("tests_total", 0)
    passed = result.get("tests_passed", 0)
    if not test_results or not total:
        return "No public tests were executed."
    failures = Counter(item.get("status", "unknown") for item in test_results
                       if item.get("status") != "passed")
    if passed == total:
        return f"All {total} public tests passed."
    categories = ", ".join(f"{key}: {value}" for key, value in sorted(failures.items()))
    return f"{passed}/{total} public tests passed; failure categories: {categories}."


def compiler_feedback(result):
    diagnostic = result.get("compiler_error") or result.get("error")
    return diagnostic[-4000:] if diagnostic else "No compiler diagnostic was recorded."


def build_refinement_prompt(statement, best, latest, latest_source, iteration):
    source_text = latest_source.read_text(errors="replace") if latest_source else (
        "// No complete source was saved for the latest attempt."
    )
    score_text = lambda item: (
        "unavailable" if numeric_score(item.get("weighted_instruction_count")) is None
        else f"{item['weighted_instruction_count']:.6f}"
    )
    return REFINEMENT_TEMPLATE.format(
        iteration=iteration,
        statement=statement,
        best_status=best.get("status", "unknown"),
        best_feedback=correctness_feedback(best),
        best_score=score_text(best),
        latest_status=latest.get("status", "unknown"),
        latest_feedback=correctness_feedback(latest),
        latest_score=score_text(latest),
        rejection_reason=latest.get("acceptance_reason", "none; this is the initial solution"),
        compiler_feedback=compiler_feedback(latest),
        source=source_text,
    )


def load_json(path):
    try:
        return json.loads(path.read_text())
    except FileNotFoundError as exc:
        raise ValueError(f"Required file not found: {path}") from exc


def load_baseline(root, baseline_dir):
    """Load and validate audited dataset + standard-prompting baseline.

    Integrates with the audited dataset loader to ensure original-sample-only
    evaluation and consistent metadata schema.
    """
    metadata_path = baseline_dir / "run_meta.json"
    metadata = load_json(metadata_path)

    # Validate baseline mode and derive split from run_meta
    if metadata.get("mode") != "standard":
        raise ValueError("Input baseline must use standard prompting mode")
    baseline_split = metadata.get("split")
    if baseline_split not in ("validation", "evaluation"):
        raise ValueError(f"Input baseline split must be 'validation' or 'evaluation', got {baseline_split!r}")

    selected_ids = metadata.get("selected_problem_ids")
    if not isinstance(selected_ids, list) or not selected_ids:
        raise ValueError("Input baseline must record selected_problem_ids")
    if metadata.get("selected_count") != len(selected_ids):
        raise ValueError("Baseline selected_count does not match selected_problem_ids")
    if len(set(selected_ids)) != len(selected_ids) or selected_ids != sorted(selected_ids):
        raise ValueError("Baseline IDs must be a sorted unique set")

    # Load audited dataset using the prompting runner's loader
    split_manifest, original_index_path, human_csv_path, audit_metadata, problems, humans, eligible = (
        prompting.load_audit_outputs(root, baseline_split)
    )

    # Verify all baseline IDs belong to the audited split
    missing_in_audit = set(selected_ids) - set(eligible)
    if missing_in_audit:
        raise ValueError(
            f"Baseline problem IDs not in audited {baseline_split!r} split: {sorted(missing_in_audit)[:5]}"
        )

    # Validate dataset using the prompting runner's validator
    tests_sha256 = prompting.validate_dataset(root, problems, humans, eligible, audit_metadata)

    # Verify all provenance hashes match current state
    expected_hashes = {
        "split_manifest_sha256": baseline.digest(root / "data/dataset_audit_nyu/split_manifest.json"),
        "original_index_sha256": baseline.digest(root / "data/dataset_audit_nyu/original_sample_index.jsonl"),
        "human_references_sha256": baseline.digest(root / "data/dataset_audit_nyu/human_references.csv"),
        "audit_metadata_sha256": baseline.digest(root / "data/dataset_audit_nyu/audit_metadata.json"),
        "tests_sha256": tests_sha256,
        "scorer_sha256": baseline.digest(root / "step1c_weighted_asm.py"),
        "baseline_script_sha256": baseline.digest(root / "step2_qwen15b_baseline.py"),
        "script_sha256": baseline.digest(root / "step2_qwen15b_prompting.py"),
    }
    for key, expected in expected_hashes.items():
        if metadata.get(key) != expected:
            raise ValueError(f"Baseline metadata hash mismatch: {key} (baseline={metadata.get(key)}, expected={expected})")

    # Load baseline results for all selected problem IDs
    rows, result_hashes, source_hashes = {}, {}, {}
    for pid in selected_ids:
        directory = baseline_dir / "problems" / pid
        result_path = directory / "result.json"
        result = load_json(result_path)

        # Validate result integrity
        if result.get("problem_id") != pid or result.get("split") != baseline_split:
            raise ValueError(f"Invalid baseline result for {pid}: problem_id or split mismatch")
        if "input_tokens" not in result or "generated_tokens" not in result:
            raise ValueError(f"Baseline token fields missing for {pid}")

        rows[pid] = result
        result_hashes[pid] = baseline.digest(result_path)

        # Optional: source code may not exist for context_limit or invalid_output
        if (directory / "solution.cpp").exists():
            source_hashes[pid] = baseline.digest(directory / "solution.cpp")

    return {
        "metadata": metadata,
        "metadata_path": metadata_path,
        "problems": problems,
        "humans": humans,
        "selected_ids": selected_ids,
        "rows": rows,
        "baseline_dir": baseline_dir,
        "result_hashes": result_hashes,
        "source_hashes": source_hashes,
        "split": baseline_split,  # Explicit split for downstream logic
    }



def validate_toolchain(root, data):
    metadata = data["metadata"]
    if metadata.get("base") != baseline.BASE:
        raise ValueError("Input baseline does not use Qwen2.5-Coder-1.5B-Instruct")
    compiler = subprocess.run(["g++", "--version"], capture_output=True, text=True,
                              timeout=10, check=True).stdout.splitlines()[0]
    target = subprocess.run(["g++", "-dumpmachine"], capture_output=True, text=True,
                            timeout=10, check=True).stdout.strip()
    if compiler != metadata["compiler"] or target != metadata["target"] or baseline.FLAGS != metadata["flags"]:
        raise ValueError("Compiler, target, or flags differ from the input baseline")
    weights = metadata.get("weights")
    if not isinstance(weights, dict) or any(
        key not in weights or not isinstance(weights[key], (int, float))
        or not math.isfinite(weights[key]) or weights[key] <= 0
        for key in ("default", "multiply", "divide")
    ):
        raise ValueError("Input baseline has invalid assembly weights")


def package_versions(precision):
    names = ("torch", "transformers", "accelerate", "huggingface-hub")
    versions = {name: importlib.metadata.version(name) for name in names}
    if precision == "4bit":
        versions["bitsandbytes"] = importlib.metadata.version("bitsandbytes")
    return versions


def copy_if_present(source, destination):
    if source.is_file():
        destination.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(source, destination)


def public_iteration_zero(root, output, data, pid):
    """Extract baseline result as iteration 0 for iterative refinement."""
    destination = output / "problems" / pid / "iteration_0"
    source_dir = data["baseline_dir"] / "problems" / pid
    destination.mkdir(parents=True, exist_ok=True)
    for name in ("prompt.txt", "raw_response.txt", "solution.cpp"):
        copy_if_present(source_dir / name, destination / name)
    full_result = dict(data["rows"][pid])
    atomic_json(destination / "full_result.json", full_result)
    source = destination / "solution.cpp"
    if source.exists():
        original_sample_result = evaluate_public(
            source, data["problems"][pid], root, data["metadata"]["weights"]
        )
    else:
        original_sample_result = {
            "status": full_result.get("status", "no_source"),
            "tests_passed": 0,
            "tests_total": len(data["problems"][pid]["public_tests"]),
            "test_results": [],
            "evaluation_scope": "original_sample",
        }
    original_sample_result.update(
        problem_id=pid,
        split=data["split"],
        iteration=0,
        source_sha256=digest(source) if source.exists() else None,
        model_call=full_result.get("status") != "context_limit",
        input_tokens=full_result.get("input_tokens", 0),
        generated_tokens=full_result.get("generated_tokens", 0)
        if full_result.get("status") != "context_limit" else 0,
        accepted=True,
        acceptance_reason="initial_standard_prompt_result",
    )
    atomic_json(destination / "result.json", original_sample_result)
    return original_sample_result


def validate_saved_source(path, result):
    expected = result.get("source_sha256")
    if expected is None:
        if path.exists():
            raise ValueError(f"Unexpected source artifact without hash: {path}")
        return
    if not path.is_file() or digest(path) != expected:
        raise ValueError(f"Missing or corrupted saved source: {path}")


def load_iterations(output, data, pid, iterations):
    results = []
    for number in range(1, iterations + 1):
        path = output / "problems" / pid / f"iteration_{number}" / "result.json"
        if not path.exists():
            break
        result = load_json(path)
        if result.get("iteration") != number or result.get("problem_id") != pid:
            raise ValueError(f"Invalid iteration record: {path}")
        validate_saved_source(path.parent / "solution.cpp", result)
        results.append(result)
    return results


def replay_states(output, data, pid, iteration_results):
    initial = load_json(output / "problems" / pid / "iteration_0" / "result.json")
    best, latest = dict(initial), dict(initial)
    initial_source = output / "problems" / pid / "iteration_0" / "solution.cpp"
    best_source = initial_source if initial_source.exists() else None
    latest_source = best_source
    for result in iteration_results:
        latest = result
        candidate_source = output / "problems" / pid / f"iteration_{result['iteration']}" / "solution.cpp"
        latest_source = candidate_source if candidate_source.exists() else None
        if result.get("accepted"):
            best, best_source = result, latest_source
    return best, best_source, latest, latest_source


def cached_public_evaluation(iteration_results, candidate_hash):
    for result in iteration_results:
        # Accept both "public" (legacy) and "original_sample" (current terminology)
        if result.get("source_sha256") == candidate_hash and result.get("evaluation_scope") in ("public", "original_sample"):
            return result
    return None


def final_metrics(data, pid, best, best_source, iteration_results, full_result, output):
    initial = load_json(output / "problems" / pid / "iteration_0" / "result.json")
    tokens_detailed = cumulative_tokens_detailed(initial, iteration_results)
    initial_score = initial.get("weighted_instruction_count") if initial.get("status") == "correct" else None
    best_score = best.get("weighted_instruction_count") if best.get("status") == "correct" else None
    final_source = output / "problems" / pid / "final" / "solution.cpp"
    selected_iteration = best.get("iteration", 0)

    # Get human reference score from audited dataset human references CSV
    human_weighted = data["humans"][pid].get("weighted_instruction_count")
    if human_weighted is not None:
        try:
            human_weighted = float(human_weighted)
        except (ValueError, TypeError):
            human_weighted = None

    return {
        "problem_id": pid,
        "split": data["split"],  # Use split from baseline metadata
        "selected_iteration": selected_iteration,
        "selected_source_path": str(final_source.relative_to(output)) if final_source.exists() else None,
        "selected_source_sha256": digest(final_source) if final_source.exists() else None,
        "initial_original_sample_status": initial.get("status"),
        "best_original_sample_status": best.get("status"),
        "initial_original_sample_weighted_instruction_count": initial_score,
        "best_original_sample_weighted_instruction_count": best_score,
        "original_sample_instruction_reduction_percent": percentage_reduction(initial_score, best_score),
        "final_full_evaluation_status": full_result.get("status"),
        "final_full_evaluation_tests_passed": full_result.get("tests_passed", 0),
        "final_full_evaluation_tests_total": full_result.get("tests_total", 0),
        "final_full_evaluation_result_sha256": None,
        "human_reference_weighted_instruction_count": human_weighted,
        "accepted_improvements": sum(bool(item.get("accepted")) for item in iteration_results),
        "iterations_completed": len(iteration_results),
        # Token accounting: use detailed breakdown
        "baseline_generation_tokens": tokens_detailed["baseline_generated_tokens"],
        "iterative_generation_tokens": tokens_detailed["iterative_generated_tokens"],
        "cumulative_generation_tokens": tokens_detailed["cumulative_generated_tokens"],
        "cumulative_generated_tokens": tokens_detailed["cumulative_generated_tokens"],
        "baseline_input_tokens": tokens_detailed["baseline_input_tokens"],
        "iterative_input_tokens": tokens_detailed["iterative_input_tokens"],
        "cumulative_input_tokens": tokens_detailed["cumulative_input_tokens"],
        "baseline_model_calls": tokens_detailed["baseline_model_calls"],
        "iterative_model_calls": tokens_detailed["iterative_model_calls"],
        "cumulative_model_calls": tokens_detailed["cumulative_model_calls"],
        # Backward-compatible aliases for step5 analysis
        "total_model_calls": tokens_detailed["cumulative_model_calls"],
        "skipped_prompt_tokens": tokens_detailed["skipped_prompt_tokens"],
    }



def load_completed_final(final_dir):
    metrics_path, result_path = final_dir / "final.json", final_dir / "result.json"
    if not metrics_path.exists() or not result_path.exists():
        return None
    metrics = load_json(metrics_path)

    # Support both old and new hash key names for backward compatibility
    expected_hash = digest(result_path)
    actual_hash = metrics.get("final_full_evaluation_result_sha256") or metrics.get("final_full_result_sha256")
    if actual_hash != expected_hash:
        raise ValueError(f"Final evaluation hash mismatch: {result_path}")

    validate_saved_source(final_dir / "solution.cpp", {
        "source_sha256": metrics.get("selected_source_sha256")
    })
    return metrics


def write_summary(output, data, completed):
    rows = [completed[pid] for pid in data["selected_ids"] if pid in completed]

    # Calculate pass rates
    initial_original_sample_pass = sum(1 for r in rows if r.get("initial_original_sample_status") == "correct")
    best_original_sample_pass = sum(1 for r in rows if r.get("best_original_sample_status") == "correct")
    final_full_evaluation_pass = sum(1 for r in rows if r.get("final_full_evaluation_status") == "correct")

    # Calculate recovered failures and lost successes
    recovered_failures = sum(
        1 for r in rows
        if r.get("initial_original_sample_status") != "correct" and r.get("best_original_sample_status") == "correct"
    )
    lost_successes = sum(
        1 for r in rows
        if r.get("initial_original_sample_status") == "correct" and r.get("best_original_sample_status") != "correct"
    )

    # Calculate paired weighted reductions (for jointly passing problems)
    paired_reductions = [
        r.get("original_sample_instruction_reduction_percent") for r in rows
        if r.get("initial_original_sample_status") == "correct"
        and r.get("best_original_sample_status") == "correct"
        and r.get("original_sample_instruction_reduction_percent") is not None
    ]

    # Calculate token totals from the new per-problem breakdown
    total_baseline_generation_tokens = sum(r.get("baseline_generation_tokens", 0) for r in rows)
    total_iterative_generation_tokens = sum(r.get("iterative_generation_tokens", 0) for r in rows)
    total_cumulative_generation_tokens = sum(r.get("cumulative_generation_tokens", 0) for r in rows)

    total_baseline_input_tokens = sum(r.get("baseline_input_tokens", 0) for r in rows)
    total_iterative_input_tokens = sum(r.get("iterative_input_tokens", 0) for r in rows)
    total_cumulative_input_tokens = sum(r.get("cumulative_input_tokens", 0) for r in rows)

    total_baseline_model_calls = sum(r.get("baseline_model_calls", 0) for r in rows)
    total_iterative_model_calls = sum(r.get("iterative_model_calls", 0) for r in rows)
    total_cumulative_model_calls = sum(r.get("cumulative_model_calls", 0) for r in rows)

    # Validate that baseline + iterative = cumulative (for both generation and input tokens)
    for row in rows:
        baseline_gen = row.get("baseline_generation_tokens", 0)
        iterative_gen = row.get("iterative_generation_tokens", 0)
        cumulative_gen = row.get("cumulative_generation_tokens", 0)
        if baseline_gen + iterative_gen != cumulative_gen:
            raise ValueError(
                f"Token accounting mismatch in {row.get('problem_id')}: "
                f"baseline_gen ({baseline_gen}) + iterative_gen ({iterative_gen}) != cumulative_gen ({cumulative_gen})"
            )

        baseline_inp = row.get("baseline_input_tokens", 0)
        iterative_inp = row.get("iterative_input_tokens", 0)
        cumulative_inp = row.get("cumulative_input_tokens", 0)
        if baseline_inp + iterative_inp != cumulative_inp:
            raise ValueError(
                f"Input token mismatch in {row.get('problem_id')}: "
                f"baseline_inp ({baseline_inp}) + iterative_inp ({iterative_inp}) != cumulative_inp ({cumulative_inp})"
            )

    # Build status breakdowns
    all_statuses = Counter(r["best_original_sample_status"] for r in rows)
    final_statuses = Counter(r["final_full_evaluation_status"] for r in rows)


    summary = {
        "selected_problems": len(data["selected_ids"]),
        "completed_problems": len(rows),
        "pending_problems": len(data["selected_ids"]) - len(rows),
        "initial_original_sample_pass_count": initial_original_sample_pass,
        "initial_original_sample_pass_rate": f"{initial_original_sample_pass}/{len(rows)}" if rows else "N/A",
        "best_original_sample_pass_count": best_original_sample_pass,
        "best_original_sample_pass_rate": f"{best_original_sample_pass}/{len(rows)}" if rows else "N/A",
        "final_full_evaluation_pass_count": final_full_evaluation_pass,
        "final_full_evaluation_pass_rate": f"{final_full_evaluation_pass}/{len(rows)}" if rows else "N/A",
        "recovered_baseline_failures": recovered_failures,
        "retained_baseline_successes": initial_original_sample_pass - lost_successes,
        "lost_baseline_successes": lost_successes,
        "paired_weighted_instruction_reductions": {
            "count": len(paired_reductions),
            "median_percent": statistics.median(paired_reductions) if paired_reductions else None,
            "mean_percent": statistics.mean(paired_reductions) if paired_reductions else None,
        },
        "best_original_sample_statuses": dict(all_statuses),
        "final_full_evaluation_statuses": dict(final_statuses),
        "baseline_generation_tokens": total_baseline_generation_tokens,
        "iterative_generation_tokens": total_iterative_generation_tokens,
        "cumulative_generation_tokens": total_cumulative_generation_tokens,
        "baseline_input_tokens": total_baseline_input_tokens,
        "iterative_input_tokens": total_iterative_input_tokens,
        "cumulative_input_tokens": total_cumulative_input_tokens,
        "baseline_model_calls": total_baseline_model_calls,
        "iterative_model_calls": total_iterative_model_calls,
        "cumulative_model_calls": total_cumulative_model_calls,
        "total_model_calls": total_cumulative_model_calls,
        "per_problem": rows,
    }
    atomic_json(output / "summary.json", summary)


def build_parser():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--root", type=Path, default=Path(__file__).resolve().parent)
    parser.add_argument("--baseline", type=Path, default=Path("data/qwen15b_prompting/standard"),
                        help="Path to completed standard-prompting baseline")
    parser.add_argument("--output", type=Path, default=Path("data/qwen15b_iterative"),
                        help="Iterative refinement output directory (must be separate from baseline)")
    parser.add_argument("--iterations", type=int, default=3,
                        help="Number of refinement iterations per problem")
    parser.add_argument("--sample", type=int,
                        help="Randomly select N problems from baseline for smoke test (requires seed)")
    parser.add_argument("--seed", type=int, default=42,
                        help="Random seed for deterministic smoke-test selection")
    parser.add_argument("--dry-run", action="store_true",
                        help="CPU-only validation of dataset, baseline, and toolchain (no model load, no GPU, no results)")
    parser.add_argument("--resume", action="store_true",
                        help="Resume from incomplete run; fail if configuration changed")
    return parser


def run(args):
    if args.iterations < 1:
        raise ValueError("--iterations must be positive")
    if args.sample is not None and (args.sample < 1 or args.sample > 100000):
        raise ValueError("--sample must be a positive number")

    root = args.root.resolve()
    baseline_dir, output = (root / args.baseline).resolve(), (root / args.output).resolve()
    if baseline_dir == output or baseline_dir in output.parents or output in baseline_dir.parents:
        raise ValueError("Baseline and iterative output must be separate, non-nested directories")

    # Load baseline and audited dataset
    data = load_baseline(root, baseline_dir)
    validate_toolchain(root, data)

    # Apply smoke-test sampling if specified
    selected_ids = data["selected_ids"]
    if args.sample is not None:
        if args.sample > len(selected_ids):
            raise ValueError(f"--sample {args.sample} > baseline size {len(selected_ids)}")
        selected_ids = sorted(random.Random(args.seed).sample(selected_ids, args.sample))

    # Update data with sampled selection
    data["selected_ids"] = selected_ids

    # Dry-run mode: validate everything but don't proceed to GPU
    if args.dry_run:
        print("Dry-run mode: validating dataset, baseline, and toolchain...", flush=True)
        print(f"  Baseline split: {data['split']}", flush=True)
        print(f"  Selected problems: {len(selected_ids)}", flush=True)
        if len(selected_ids) <= 20:
            print(f"  Problem IDs: {selected_ids}", flush=True)
        else:
            print(f"  Problem IDs (first 10): {selected_ids[:10]} ... (last 10): {selected_ids[-10:]}", flush=True)
        if args.sample is not None:
            print(f"  Sample configuration: size={args.sample}, seed={args.seed}", flush=True)
        print(f"  Dataset: {len(data['problems'])} problems with original samples", flush=True)
        print(f"  Human references: {len(data['humans'])} included in baseline", flush=True)
        print(f"  Baseline results: {len(data['rows'])} completed", flush=True)
        print(f"  Compiler: {data['metadata']['compiler']}", flush=True)
        print(f"  Weights: {data['metadata']['weights']}", flush=True)
        print("Dry-run complete: all checks passed. Use without --dry-run to run on GPU.", flush=True)
        return

    output.mkdir(parents=True, exist_ok=True)
    lock = (output / ".lock").open("w")
    try:
        fcntl.flock(lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
    except BlockingIOError as exc:
        raise ValueError(f"Another iterative run is using {output}") from exc

    precision = data["metadata"]["precision"]
    packages = package_versions(precision)
    baseline_packages = data["metadata"].get("packages", {})
    for name, version in packages.items():
        if name in baseline_packages and baseline_packages[name] != version:
            raise ValueError(f"Package version differs from baseline: {name}")

    # Build metadata with audited dataset hashes (using prompting runner's keys)
    metadata = {
        "baseline_metadata_sha256": digest(data["metadata_path"]),
        "baseline_result_sha256": data["result_hashes"],
        "baseline_source_sha256": data["source_hashes"],
        "iterative_script_sha256": digest(Path(__file__)),
        "baseline_script_sha256": digest(root / "step2_qwen15b_baseline.py"),
        "prompting_script_sha256": digest(root / "step2_qwen15b_prompting.py"),
        "scorer_sha256": digest(root / "step1c_weighted_asm.py"),
        "refinement_prompt_template": REFINEMENT_TEMPLATE,
        # Audited dataset hashes (from prompting metadata)
        "split_manifest_sha256": data["metadata"]["split_manifest_sha256"],
        "original_index_sha256": data["metadata"]["original_index_sha256"],
        "human_references_sha256": data["metadata"]["human_references_sha256"],
        "audit_metadata_sha256": data["metadata"]["audit_metadata_sha256"],
        "tests_sha256": data["metadata"]["tests_sha256"],
        # Experiment config
        "iterations": args.iterations,
        "sample_size": args.sample,
        "seed": args.seed if args.sample is not None else None,
        "selected_count": len(selected_ids),
        "selected_problem_ids": selected_ids,
        "split": data["split"],
        # Baseline config (preserved)
        "base": data["metadata"]["base"],
        "base_sha": data["metadata"]["base_sha"],
        "compiler": data["metadata"]["compiler"],
        "target": data["metadata"]["target"],
        "flags": data["metadata"]["flags"],
        "weights": data["metadata"]["weights"],
        "precision": precision,
        "max_new_tokens": data["metadata"]["max_new_tokens"],
        "do_sample": False,
        "packages": packages,
    }

    metadata_path = output / "run_meta.json"
    if metadata_path.exists() and not args.resume:
        raise ValueError(f"Results already exist: {output}; use --resume or specify different output")
    if metadata_path.exists() and load_json(metadata_path) != metadata:
        raise ValueError("Iterative configuration, sample, packages, or baseline inputs changed")
    atomic_json(metadata_path, metadata)

    # GPU inference: requires CUDA, model, and tokenizer
    try:
        import torch
        from transformers import AutoModelForCausalLM, AutoTokenizer, BitsAndBytesConfig
    except ImportError as exc:
        raise ValueError(f"Missing model dependency: {exc}") from exc
    if not torch.cuda.is_available():
        raise ValueError("CUDA GPU required; run inside the HPC GPU allocation")
    if precision == "bf16" and not torch.cuda.is_bf16_supported():
        raise ValueError("GPU does not support bf16")

    dtype = torch.bfloat16 if precision == "bf16" else torch.float16
    options = {
        "dtype": dtype,
        "device_map": {"": 0},
        "revision": data["metadata"]["base_sha"],
        "use_safetensors": True,
    }
    if precision == "4bit":
        options["quantization_config"] = BitsAndBytesConfig(
            load_in_4bit=True,
            bnb_4bit_quant_type="nf4",
            bnb_4bit_use_double_quant=True,
            bnb_4bit_compute_dtype=dtype,
        )
    tokenizer = AutoTokenizer.from_pretrained(data["metadata"]["base"], revision=data["metadata"]["base_sha"])
    model = AutoModelForCausalLM.from_pretrained(data["metadata"]["base"], **options)
    model.eval()
    context_limit = model.config.max_position_embeddings
    completed = {}


    for number, pid in enumerate(data["selected_ids"], 1):
        zero = public_iteration_zero(root, output, data, pid)
        iterations = load_iterations(output, data, pid, args.iterations)
        best, best_source, latest, latest_source = replay_states(output, data, pid, iterations)
        final_dir = output / "problems" / pid / "final"
        final_metrics_path = final_dir / "final.json"
        if len(iterations) == args.iterations and final_metrics_path.exists():
            final = load_completed_final(final_dir)
            if final is None:
                raise ValueError(f"Incomplete final artifacts for {pid}")
            completed[pid] = final
            write_summary(output, data, completed)
            continue
        for iteration in range(len(iterations) + 1, args.iterations + 1):
            problem_dir = output / "problems" / pid / f"iteration_{iteration}"
            problem_dir.mkdir(parents=True, exist_ok=True)
            prompt = build_refinement_prompt(
                baseline.statement_from_row(data["problems"][pid]),
                best, latest, latest_source, iteration)
            (problem_dir / "prompt.txt").write_text(prompt)
            chat = tokenizer.apply_chat_template(
                [{"role": "user", "content": prompt}], tokenize=False, add_generation_prompt=True)
            inputs = tokenizer(chat, return_tensors="pt").to(model.get_input_embeddings().weight.device)
            input_tokens = inputs["input_ids"].shape[1]
            # Evaluation is on original samples only: 1 public test, 0 private
            original_sample_tests = len(data["problems"][pid]["public_tests"])
            result = {
                "problem_id": pid,
                "iteration": iteration,
                "evaluation_scope": "original_sample",
                "input_tokens": input_tokens,
                "generated_tokens": 0,
                "model_call": False,
                "skipped_prompt_tokens": 0,
                "accepted": False,
                "tests_passed": 0,
                "tests_total": original_sample_tests,
            }
            if input_tokens + data["metadata"]["max_new_tokens"] > context_limit:
                result.update(
                    status="context_limit",
                    skipped_prompt_tokens=input_tokens,
                    acceptance_reason="candidate_context_limit"
                )
            else:
                with torch.inference_mode():
                    generated = model.generate(
                        **inputs,
                        max_new_tokens=data["metadata"]["max_new_tokens"],
                        do_sample=False,
                        num_beams=1,
                        pad_token_id=tokenizer.eos_token_id
                    )
                tokens = generated[0, input_tokens:]
                text = tokenizer.decode(tokens, skip_special_tokens=True)
                result.update(
                    model_call=True,
                    generated_tokens=len(tokens),
                    hit_token_limit=len(tokens) >= data["metadata"]["max_new_tokens"]
                )
                (problem_dir / "raw_response.txt").write_text(text)
                try:
                    code = baseline.extract_code(text)
                except ValueError as exc:
                    result.update(status="invalid_output", error=str(exc))
                else:
                    candidate_source = problem_dir / "solution.cpp"
                    candidate_source.write_text(code)
                    candidate_hash = digest(candidate_source)
                    result["source_sha256"] = candidate_hash
                    cached = cached_public_evaluation([zero, *iterations], candidate_hash)
                    if cached:
                        result.update({
                            key: value for key, value in cached.items()
                            if key not in {
                                "iteration", "accepted", "acceptance_reason",
                                "input_tokens", "generated_tokens", "model_call",
                                "source_sha256"
                            }
                        })
                        result.update(
                            duplicate_candidate=True,
                            duplicate_of_iteration=cached["iteration"],
                            cached_evaluation=True
                        )
                    else:
                        result.update(evaluate_public(
                            candidate_source, data["problems"][pid], root, data["metadata"]["weights"]
                        ))
                        result["duplicate_candidate"] = False
                    accepted, reason = decide_acceptance(
                        best.get("status"), best.get("weighted_instruction_count"),
                        result.get("status"), result.get("weighted_instruction_count")
                    )
                    result.update(accepted=accepted, acceptance_reason=reason)
                del generated, tokens
                if "acceptance_reason" not in result:
                    result["acceptance_reason"] = "invalid_output"
            atomic_json(problem_dir / "result.json", result)
            iterations.append(result)
            latest = result
            candidate_source = problem_dir / "solution.cpp"
            latest_source = candidate_source if candidate_source.exists() else None
            if result.get("accepted"):
                best, best_source = result, latest_source

        # Final evaluation: re-evaluate best solution on full test suite (original + all tests)
        final_dir = output / "problems" / pid / "final"
        final_dir.mkdir(parents=True, exist_ok=True)

        # Reconstruct full evaluation row with all tests
        full_problem = dict(data["problems"][pid])
        full_evaluation_total = len(full_problem.get("public_tests", [])) + len(full_problem.get("private_tests", []))

        full_result = {
            "status": "no_source",
            "evaluation_scope": "full",
            "tests_passed": 0,
            "tests_total": full_evaluation_total,
        }
        if best_source and best_source.is_file():
            copy_if_present(best_source, final_dir / "solution.cpp")
            # Note: This re-evaluates the solution on all tests but doesn't affect selection
            full_result = evaluate_full(
                final_dir / "solution.cpp",
                full_problem,
                root,
                data["metadata"]["weights"]
            )
        atomic_json(final_dir / "result.json", full_result)

        metrics = final_metrics(data, pid, best, best_source, iterations, full_result, output)
        metrics["final_full_evaluation_result_sha256"] = digest(final_dir / "result.json")
        atomic_json(final_dir / "final.json", metrics)
        completed[pid] = metrics
        write_summary(output, data, completed)
        print(
            f"[{number}/{len(data['selected_ids'])}] {pid}: "
            f"original_sample={best.get('status')} full={full_result.get('status')}",
            flush=True
        )


def reconstruct_summary_from_iterations(output, baseline_path):
    """Reconstruct corrected summary.json from saved iteration records (CPU-only, read-only).

    Reads existing saved iteration records and final evaluations, recomputes token accounting
    with correct logic, and writes a separate corrected summary file. Preserves all unrelated
    fields from the original summary and uses the same aggregation logic.

    Args:
        output: Path to iterative output directory containing problems/*/iteration_*/result.json
        baseline_path: Path to completed baseline (for split and human data)
    """
    output = Path(output)
    baseline_path = Path(baseline_path)

    # Load original summary (preserve all unrelated fields)
    original_summary = load_json(output / "summary.json")
    original_per_problem = {r["problem_id"]: r for r in original_summary.get("per_problem", [])}

    # Load iteration run metadata
    iteration_meta = load_json(output / "run_meta.json")
    selected_ids = iteration_meta["selected_problem_ids"]
    split = iteration_meta["split"]

    # Recompute token accounting for each completed problem
    rows_with_corrected_tokens = []
    for pid in selected_ids:
        problem_dir = output / "problems" / pid
        iter0_path = problem_dir / "iteration_0" / "result.json"

        if pid not in original_per_problem:
            continue

        if not iter0_path.is_file():
            raise ValueError(f"Missing baseline record: {pid}")

        saved_final = load_completed_final(problem_dir / "final")
        if saved_final is None:
            raise ValueError(f"Missing completed final: {pid}")

        if saved_final != original_per_problem[pid]:
            raise ValueError(f"Final metrics mismatch: {pid}")

        metric = dict(saved_final)  # Copy all original fields

        # Load iteration records to recompute tokens
        initial = load_json(iter0_path)
        iterations = load_iterations(output, {"split": split, "humans": {}}, pid, iteration_meta["iterations"])

        if initial.get("problem_id") != pid or initial.get("iteration") != 0:
            raise ValueError(f"Invalid baseline record: {pid}")

        validate_saved_source(iter0_path.parent / "solution.cpp", initial)

        if len(iterations) != metric["iterations_completed"]:
            raise ValueError(f"Missing iteration records: {pid}")

        tokens = cumulative_tokens_detailed(initial, iterations)

        # Update only token-accounting fields
        metric["baseline_generation_tokens"] = tokens["baseline_generated_tokens"]
        metric["iterative_generation_tokens"] = tokens["iterative_generated_tokens"]
        metric["cumulative_generation_tokens"] = tokens["cumulative_generated_tokens"]
        metric["cumulative_generated_tokens"] = tokens["cumulative_generated_tokens"]
        metric["baseline_input_tokens"] = tokens["baseline_input_tokens"]
        metric["iterative_input_tokens"] = tokens["iterative_input_tokens"]
        metric["cumulative_input_tokens"] = tokens["cumulative_input_tokens"]
        metric["baseline_model_calls"] = tokens["baseline_model_calls"]
        metric["iterative_model_calls"] = tokens["iterative_model_calls"]
        metric["cumulative_model_calls"] = tokens["cumulative_model_calls"]
        metric["total_model_calls"] = tokens["cumulative_model_calls"]
        metric["skipped_prompt_tokens"] = tokens["skipped_prompt_tokens"]

        rows_with_corrected_tokens.append(metric)

    if len(original_per_problem) != len(original_summary["per_problem"]):
        raise ValueError("Duplicate problem records")

    if {r["problem_id"] for r in rows_with_corrected_tokens} != set(original_per_problem):
        raise ValueError("Completed problem IDs mismatch")

    if len(rows_with_corrected_tokens) != original_summary["completed_problems"]:
        raise ValueError("Completed problem count mismatch")

    if not rows_with_corrected_tokens:
        raise ValueError(f"No completed problems found in {output}")

    # Aggregate corrected tokens using the same logic as write_summary
    total_baseline_generation_tokens = sum(r.get("baseline_generation_tokens", 0) for r in rows_with_corrected_tokens)
    total_iterative_generation_tokens = sum(r.get("iterative_generation_tokens", 0) for r in rows_with_corrected_tokens)
    total_cumulative_generation_tokens = sum(r.get("cumulative_generation_tokens", 0) for r in rows_with_corrected_tokens)

    total_baseline_input_tokens = sum(r.get("baseline_input_tokens", 0) for r in rows_with_corrected_tokens)
    total_iterative_input_tokens = sum(r.get("iterative_input_tokens", 0) for r in rows_with_corrected_tokens)
    total_cumulative_input_tokens = sum(r.get("cumulative_input_tokens", 0) for r in rows_with_corrected_tokens)

    total_baseline_model_calls = sum(r.get("baseline_model_calls", 0) for r in rows_with_corrected_tokens)
    total_iterative_model_calls = sum(r.get("iterative_model_calls", 0) for r in rows_with_corrected_tokens)
    total_cumulative_model_calls = sum(r.get("cumulative_model_calls", 0) for r in rows_with_corrected_tokens)

    # Validate consistency
    for row in rows_with_corrected_tokens:
        baseline_gen = row.get("baseline_generation_tokens", 0)
        iterative_gen = row.get("iterative_generation_tokens", 0)
        cumulative_gen = row.get("cumulative_generation_tokens", 0)
        if baseline_gen + iterative_gen != cumulative_gen:
            raise ValueError(
                f"Token accounting mismatch in {row.get('problem_id')}: "
                f"baseline ({baseline_gen}) + iterative ({iterative_gen}) != cumulative ({cumulative_gen})"
            )

    # Create corrected summary, preserving all unrelated fields from original
    corrected_summary = dict(original_summary)  # Preserve all original top-level fields
    corrected_summary["baseline_generation_tokens"] = total_baseline_generation_tokens
    corrected_summary["iterative_generation_tokens"] = total_iterative_generation_tokens
    corrected_summary["cumulative_generation_tokens"] = total_cumulative_generation_tokens
    corrected_summary["baseline_input_tokens"] = total_baseline_input_tokens
    corrected_summary["iterative_input_tokens"] = total_iterative_input_tokens
    corrected_summary["cumulative_input_tokens"] = total_cumulative_input_tokens
    corrected_summary["baseline_model_calls"] = total_baseline_model_calls
    corrected_summary["iterative_model_calls"] = total_iterative_model_calls
    corrected_summary["cumulative_model_calls"] = total_cumulative_model_calls
    corrected_summary["total_model_calls"] = total_cumulative_model_calls
    corrected_summary["per_problem"] = rows_with_corrected_tokens

    output_path = output / "summary_corrected.json"
    atomic_json(output_path, corrected_summary)
    print(f"Corrected summary written to: {output_path}")
    print()
    print("Corrected aggregate token counts:")
    print(f"  Baseline generation tokens: {total_baseline_generation_tokens}")
    print(f"  Iterative generation tokens: {total_iterative_generation_tokens}")
    print(f"  Cumulative generation tokens: {total_cumulative_generation_tokens}")
    print(f"  Baseline model calls: {total_baseline_model_calls}")
    print(f"  Iterative model calls: {total_iterative_model_calls}")
    print(f"  Cumulative model calls: {total_cumulative_model_calls}")

    return corrected_summary


if __name__ == "__main__":
    try:
        if sys.argv[1:2] == ["reconstruct"]:
            parser = argparse.ArgumentParser(
                description="Reconstruct token summary without GPU inference"
            )
            parser.add_argument("--output", type=Path, required=True)
            parser.add_argument("--baseline", type=Path, required=True)
            args = parser.parse_args(sys.argv[2:])
            reconstruct_summary_from_iterations(args.output, args.baseline)
        else:
            run(build_parser().parse_args())
    except KeyboardInterrupt:
        sys.exit("Stopped. Completed iteration records are saved; restart with --resume.")
    except (OSError, ValueError, KeyError, subprocess.SubprocessError) as exc:
        sys.exit(f"ERROR: {exc}")
