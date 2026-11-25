#!/usr/bin/env python3
"""Analyze saved Qwen 1.5B experiments without inference or timing runs.

Standard and assembly-aware inputs use step2_qwen15b_prompting.py's layout;
iterative input uses step3_qwen15b_iterative.py's final and iteration records.
Missing default experiment directories and runtime reports are reported as
unavailable. The output directory must be new.

For audited experiments, loads dataset from data/dataset_audit_nyu/ and validates
audited metadata keys: split_manifest_sha256, original_index_sha256,
human_references_sha256, audit_metadata_sha256, tests_sha256.

Optional --grpo-dir uses the step2 prompting layout and full-suite result
schema. Its run_meta.json must have mode="grpo", the same evaluation metadata,
selected_problem_ids/selected_count, base/base_sha identifying the trained
checkpoint, and parent_base/parent_base_sha identifying the standard model.
Each completed result additionally needs an explicit boolean model_call. Token
fields are input_tokens and generated_tokens, including on failures.

Intermediate iteration budgets are public-test-only; no intermediate held-out
correctness is claimed or evaluated. Runtime measurements from step4 are
separate executions, not directly paired timing experiments.
"""

import argparse
import csv
import json
import math
import re
import statistics
import sys
from collections import Counter
from pathlib import Path

import step2_qwen15b_baseline as baseline
import step2_qwen15b_prompting as prompting
import step3_qwen15b_iterative as iterative
import step4_qwen15b_runtime as runtime


PROTOCOL_KEYS = (
    "split", "index_sha256", "tests_sha256", "human_summary_sha256",
    "human_meta_sha256", "compiler", "target", "flags", "weights", "scorer_sha256",
)
AUDITED_PROTOCOL_KEYS = (
    "split", "split_manifest_sha256", "original_index_sha256", "human_references_sha256",
    "audit_metadata_sha256", "tests_sha256", "compiler", "target", "flags", "weights", "scorer_sha256",
)
INFERENCE_KEYS = ("precision", "max_new_tokens", "do_sample")


def mean(values):
    return statistics.mean(values) if values else None


def median(values):
    return statistics.median(values) if values else None


def read_json(path):
    return json.loads(path.read_text())


def valid_number(value):
    return isinstance(value, (int, float)) and not isinstance(value, bool) and math.isfinite(value)


def require_count(value, description):
    if not isinstance(value, int) or isinstance(value, bool) or value < 0:
        raise ValueError(f"{description}: expected a nonnegative integer")
    return value


def is_audited_experiment(meta):
    """Check if metadata describes an audited experiment."""
    return any(meta.get(key) for key in ("split_manifest_sha256", "original_index_sha256",
                                          "human_references_sha256", "audit_metadata_sha256"))


def validate_metadata(name, meta, reference=None):
    ids = meta.get("selected_problem_ids")
    if (not isinstance(ids, list) or not ids or any(not isinstance(pid, str) or not re.fullmatch(r"p\d{5}", pid) for pid in ids)
            or ids != sorted(set(ids))):
        raise ValueError(f"{name}: selected_problem_ids must be sorted, unique problem IDs")
    if name != "iterative" and meta.get("selected_count") != len(ids):
        raise ValueError(f"{name}: selected_count mismatch")

    # Determine if audited or historical and validate accordingly
    audited = is_audited_experiment(meta)
    protocol_keys = AUDITED_PROTOCOL_KEYS if audited else PROTOCOL_KEYS

    for key in (*protocol_keys, *INFERENCE_KEYS, "base", "base_sha"):
        if key not in meta or meta[key] is None or meta[key] == "":
            raise ValueError(f"{name}: missing metadata {key}")

    # Strict fingerprint validation for audited experiments
    if audited:
        for key in ("split_manifest_sha256", "original_index_sha256", "human_references_sha256",
                    "audit_metadata_sha256"):
            if key not in meta or meta[key] is None:
                raise ValueError(f"{name}: missing audited fingerprint {key}")
            if not isinstance(meta[key], str) or not re.fullmatch(r"[0-9a-f]{64}", meta[key]):
                raise ValueError(f"{name}: invalid fingerprint format for {key}")

    if not isinstance(meta["flags"], list) or not meta["flags"]:
        raise ValueError(f"{name}: invalid compiler flags")
    if (not isinstance(meta["precision"], str) or not meta["precision"]
            or not isinstance(meta["do_sample"], bool)
            or not isinstance(meta["max_new_tokens"], int) or isinstance(meta["max_new_tokens"], bool)
            or meta["max_new_tokens"] < 1):
        raise ValueError(f"{name}: invalid inference settings")
    weights = meta["weights"]
    if (not isinstance(weights, dict) or any(key not in weights for key in ("default", "multiply", "divide"))
            or any(not valid_number(value) or value <= 0 for value in weights.values())):
        raise ValueError(f"{name}: invalid assembly weights")
    if name != "grpo" and meta["base"] != baseline.BASE:
        raise ValueError(f"{name}: expected {baseline.BASE}")
    if name in ("standard", "assembly_aware", "grpo") and meta.get("mode") != name:
        raise ValueError(f"{name}: incorrect mode metadata")
    if reference is not None:
        ref_audited = is_audited_experiment(reference)
        if audited != ref_audited:
            raise ValueError(f"{name}: mixed audited and historical protocols")
        for key in protocol_keys:
            if meta[key] != reference[key]:
                raise ValueError(f"{name}: metadata mismatch: {key}")
        if name == "grpo":
            if (meta.get("parent_base") != reference["base"]
                    or meta.get("parent_base_sha") != reference["base_sha"]):
                raise ValueError("grpo: parent model identity mismatch")
        elif meta["base"] != reference["base"] or meta["base_sha"] != reference["base_sha"]:
            raise ValueError(f"{name}: model identity mismatch")
        if name != "grpo":
            for key in INFERENCE_KEYS:
                if meta[key] != reference[key]:
                    raise ValueError(f"{name}: inference metadata mismatch: {key}")


def load_audited_dataset(root, meta):
    """Load audited dataset from data/dataset_audit_nyu/ and validate fingerprints.

    Returns authoritative tests_sha256 fingerprint from prompting.validate_dataset().
    """
    split = meta.get("split")
    split_manifest, original_index, human_csv, audit_metadata, problems, humans, eligible = prompting.load_audit_outputs(root, split)

    # Validate dataset and get authoritative fingerprint
    tests_fingerprint = prompting.validate_dataset(root, problems, humans, eligible, audit_metadata)

    # Validate fingerprints against metadata
    expected = {
        "split_manifest_sha256": baseline.digest(split_manifest),
        "original_index_sha256": baseline.digest(original_index),
        "human_references_sha256": baseline.digest(human_csv),
        "audit_metadata_sha256": baseline.digest(root / "data/dataset_audit_nyu/audit_metadata.json"),
        "tests_sha256": tests_fingerprint,
    }
    for key, value in expected.items():
        if meta.get(key) != value:
            raise ValueError(f"Audited dataset fingerprint mismatch: {key}")

    return problems, humans, eligible, audit_metadata


def source_digest(path):
    return baseline.digest(path) if path.is_file() else None


def validate_result(result, pid, context):
    status = result.get("status")
    if not isinstance(status, str) or not status:
        raise ValueError(f"{context}: missing status")
    if result.get("problem_id", pid) != pid:
        raise ValueError(f"{context}: problem ID mismatch")
    total, passed = result.get("tests_total"), result.get("tests_passed")
    if (not isinstance(total, int) or isinstance(total, bool) or total <= 0
            or not isinstance(passed, int) or isinstance(passed, bool) or not 0 <= passed <= total):
        raise ValueError(f"{context}: invalid test counts")
    if status == "correct":
        if passed != total:
            raise ValueError(f"{context}: inconsistent full-suite correctness")
        score = result.get("weighted_instruction_count")
        if not valid_number(score) or score < 0:
            raise ValueError(f"{context}: invalid weighted score")


def token_usage(result, explicit=False):
    input_tokens = require_count(result.get("input_tokens"), "input_tokens")
    generated = require_count(result.get("generated_tokens"), "generated_tokens")
    model_call = result.get("model_call") if explicit else result.get("status") != "context_limit"
    if not isinstance(model_call, bool):
        raise ValueError("model_call must be boolean")
    if not model_call and generated != 0:
        raise ValueError("A skipped model call cannot generate tokens")
    return {"input_tokens": input_tokens if model_call else 0, "generated_tokens": generated,
            "model_calls": int(model_call), "skipped_prompt_tokens": 0 if model_call else input_tokens}


def human_reference(result, pid):
    sid, score = result.get("human_best_submission_id"), result.get("human_best_weighted_count")
    if not isinstance(sid, str) or not re.fullmatch(r"s\d+", sid) or not valid_number(score) or score <= 0:
        raise ValueError(f"{pid}: missing or invalid human reference")
    return {"submission_id": sid, "weighted_count": score}


def load_prompting(name, directory, meta):
    records = {}
    for pid in meta["selected_problem_ids"]:
        folder = directory / "problems" / pid
        path = folder / "result.json"
        if not path.is_file():
            continue
        result = read_json(path)
        validate_result(result, pid, str(path))
        if result.get("problem_id") != pid or result.get("split") != meta["split"]:
            raise ValueError(f"{path}: problem or split mismatch")
        source = folder / "solution.cpp"
        if result["status"] == "correct" and not source.is_file():
            raise ValueError(f"{path}: correct solution source is missing")
        records[pid] = {
            "status": result["status"], "result": result,
            "human": human_reference(result, pid), "tokens": token_usage(result, name == "grpo"),
            "source_sha256": source_digest(source), "result_sha256": baseline.digest(path),
        }
    return {"directory": directory, "meta": meta, "records": records}


def load_iteration_records(directory, pid, max_iterations, expected_evaluation_scope):
    """Load iteration records with strict validation of evaluation scope."""
    records = []
    for number in range(max_iterations + 1):
        folder = directory / "problems" / pid / f"iteration_{number}"
        path = folder / "result.json"
        if not path.is_file():
            break
        result = read_json(path)
        if (result.get("problem_id") != pid or result.get("iteration") != number
                or result.get("evaluation_scope") != expected_evaluation_scope):
            raise ValueError(
                f"{path}: invalid iteration record (expected evaluation_scope={expected_evaluation_scope!r}, "
                f"got {result.get('evaluation_scope')!r})"
            )
        validate_result(result, pid, str(path))
        iterative.validate_saved_source(folder / "solution.cpp", result)
        token_usage(result, explicit=True)
        if not isinstance(result.get("accepted"), bool):
            raise ValueError(f"{path}: missing acceptance decision")
        # Validate exactly one test per iteration record (original sample)
        # Validate exactly one test for audited experiments
        if expected_evaluation_scope == "original_sample" and result.get("tests_total") != 1:
            raise ValueError(f"{path}: expected exactly 1 test per iteration record")
        records.append(result)
    for number in range(len(records) + 1, max_iterations + 1):
        if (directory / "problems" / pid / f"iteration_{number}" / "result.json").exists():
            raise ValueError(f"{pid}: gap in iteration records")
    return records


def reconstruct_budgets(records):
    """Replay saved public selection; do not infer missing budgets."""
    if not records:
        return []
    best = records[0]
    if best.get("iteration") != 0 or not best.get("accepted"):
        raise ValueError("Invalid iteration zero")
    budgets = []
    accepted = duplicates = 0
    previous_score = None
    for number, item in enumerate(records):
        if item.get("iteration") != number:
            raise ValueError("Noncontiguous iteration sequence")
        if number:
            should_accept, _ = iterative.decide_acceptance(
                best.get("status"), best.get("weighted_instruction_count"),
                item.get("status"), item.get("weighted_instruction_count"))
            if item.get("accepted") != should_accept:
                raise ValueError(f"Iteration {number}: inconsistent acceptance decision")
            if item["accepted"]:
                best = item
                accepted += 1
            duplicates += int(bool(item.get("duplicate_candidate")))
        score = best.get("weighted_instruction_count") if best.get("status") == "correct" else None
        tokens = iterative.cumulative_tokens(records[0], records[1:number + 1])
        budgets.append({
            "budget": number, "selected_iteration": best["iteration"],
            "selected_source_sha256": best.get("source_sha256"),
            "public_status": best["status"], "public_correct": best["status"] == "correct",
            "public_weighted_instruction_count": score,
            "marginal_instruction_reduction": previous_score - score if previous_score is not None and score is not None else None,
            "marginal_reduction_percent": iterative.percentage_reduction(previous_score, score),
            "accepted_improvements": accepted, "duplicate_candidates": duplicates, **tokens,
        })
        previous_score = score
    return budgets


def load_iterative(directory, meta, standard):
    if standard is None:
        raise ValueError("Iterative analysis requires the original standard experiment")
    std_dir, std_meta = standard["directory"], standard["meta"]
    if meta["selected_problem_ids"] != std_meta["selected_problem_ids"]:
        raise ValueError("Iterative selected IDs differ from standard")
    if meta.get("baseline_metadata_sha256") != baseline.digest(std_dir / "run_meta.json"):
        raise ValueError("Iterative baseline metadata hash mismatch")
    max_iterations = require_count(meta.get("iterations"), "iterations")

    # Determine expected evaluation scope from metadata
    audited = is_audited_experiment(meta)
    expected_evaluation_scope = "original_sample" if audited else "public"

    records, budgets, observed_tokens = {}, {}, {}
    for pid in meta["selected_problem_ids"]:
        std_folder = std_dir / "problems" / pid
        std_result, std_source = std_folder / "result.json", std_folder / "solution.cpp"
        if (not std_result.is_file() or meta.get("baseline_result_sha256", {}).get(pid) != baseline.digest(std_result)
                or meta.get("baseline_source_sha256", {}).get(pid) != source_digest(std_source)):
            raise ValueError(f"{pid}: iterative baseline artifact hash mismatch")
        iterations = load_iteration_records(directory, pid, max_iterations, expected_evaluation_scope)
        budgets[pid] = reconstruct_budgets(iterations[:4])
        if iterations:
            reconstruct_budgets(iterations)
            observed_tokens[pid] = {
                **iterative.cumulative_tokens(iterations[0], iterations[1:]),
                "iterations_recorded": len(iterations) - 1,
            }
            zero_full = directory / "problems" / pid / "iteration_0" / "full_result.json"
            if not zero_full.is_file() or read_json(zero_full) != read_json(std_result):
                raise ValueError(f"{pid}: iteration zero full result differs from standard")
            if iterations[0].get("source_sha256") != source_digest(std_source):
                raise ValueError(f"{pid}: iteration zero source differs from standard")
        final = directory / "problems" / pid / "final"
        final_json, result_json = final / "final.json", final / "result.json"
        if not final_json.exists():
            continue
        if not final_json.is_file() or not result_json.is_file():
            raise ValueError(f"{pid}: final metrics exist without a full result")
        metrics = iterative.load_completed_final(final)
        result = read_json(result_json)
        validate_result(result, pid, str(result_json))

        # Support both audited and legacy field names for final metrics
        # Check which field names are present to determine protocol
        is_audited_metrics = "final_full_evaluation_status" in metrics
        if is_audited_metrics:
            final_status_key = "final_full_evaluation_status"
            final_tests_passed_key = "final_full_evaluation_tests_passed"
            final_tests_total_key = "final_full_evaluation_tests_total"
            result_sha256_key = "final_full_evaluation_result_sha256"
            human_field_key = "human_reference_weighted_instruction_count"
            cumulative_calls_key = "cumulative_model_calls"
            cumulative_input_key = "cumulative_input_tokens"
            cumulative_output_key = "cumulative_generated_tokens"
        else:
            final_status_key = "final_full_status"
            final_tests_passed_key = "final_full_tests_passed"
            final_tests_total_key = "final_full_tests_total"
            result_sha256_key = "final_full_result_sha256"
            human_field_key = "human_best_weighted_count"
            cumulative_calls_key = "total_model_calls"
            cumulative_input_key = "cumulative_input_tokens"
            cumulative_output_key = "cumulative_generated_tokens"

        # Require presence of chosen field names
        if final_status_key not in metrics:
            raise ValueError(f"{pid}: missing {final_status_key} in final metrics")
        if human_field_key not in metrics:
            raise ValueError(f"{pid}: missing {human_field_key} in final metrics")

        if (metrics.get("problem_id") != pid or metrics.get("split") != meta["split"]
                or result.get("evaluation_scope") != "full"
                or metrics.get(final_status_key) != result["status"]
                or metrics.get(final_tests_passed_key) != result.get("tests_passed")
                or metrics.get(final_tests_total_key) != result.get("tests_total")):
            raise ValueError(f"{pid}: inconsistent iterative final evaluation")
        if len(iterations) != max_iterations + 1:
            raise ValueError(f"{pid}: final result lacks complete iteration records")
        replay = reconstruct_budgets(iterations)[-1]
        if (metrics.get("selected_iteration") != replay["selected_iteration"]
                or metrics.get("selected_source_sha256") != iterations[replay["selected_iteration"]].get("source_sha256")
                or metrics.get(cumulative_calls_key) != replay["model_calls"]
                or metrics.get(cumulative_input_key) != replay["input_tokens"]
                or metrics.get(cumulative_output_key) != replay["generated_tokens"]
                or metrics.get("skipped_prompt_tokens") != replay["skipped_prompt_tokens"]
                or metrics.get("accepted_improvements") != replay["accepted_improvements"]
                or metrics.get("iterations_completed") != max_iterations):
            raise ValueError(f"{pid}: final metrics differ from iteration history")
        if result["status"] == "correct" and result["weighted_instruction_count"] != replay["public_weighted_instruction_count"]:
            raise ValueError(f"{pid}: final and selected public assembly scores differ")
        human = standard["records"][pid]["human"]

        # Validate human reference using correct field name
        metrics_human = metrics.get(human_field_key)
        if metrics_human is None:
            raise ValueError(f"{pid}: missing human reference field {human_field_key}")
        if float(metrics_human) != human["weighted_count"]:
            raise ValueError(f"{pid}: iterative human reference mismatch")

        records[pid] = {
            "status": result["status"], "result": result, "human": human,
            "tokens": {key: replay[key] for key in ("input_tokens", "generated_tokens", "model_calls", "skipped_prompt_tokens")},
            "source_sha256": metrics.get("selected_source_sha256"),
            "result_sha256": baseline.digest(result_json),
            "final_metrics_sha256": baseline.digest(final_json),
        }
    return {"directory": directory, "meta": meta, "records": records, "budgets": budgets,
            "observed_tokens": observed_tokens}


def verify_dataset(root, meta):
    """Verify dataset availability and integrity. For audited, reuse validation.

    Raises ValueError if fingerprints don't match. For audited experiments,
    delegates to load_audited_dataset which validates all fingerprints.
    """
    audited = is_audited_experiment(meta)

    if audited:
        # Use authoritative validation which returns tests_sha256
        try:
            load_audited_dataset(root, meta)
            return {
                "split_manifest_sha256": "verified",
                "original_index_sha256": "verified",
                "human_references_sha256": "verified",
                "audit_metadata_sha256": "verified",
                "tests_sha256": "verified",
            }
        except ValueError as e:
            # Fingerprint mismatches raise errors; re-raise to caller
            raise

    # Historical experiments: verify traditional file paths
    files = {"index_sha256": root / "data/data_prep_index.jsonl",
             "human_summary_sha256": root / "data/weighted_asm_summary.csv",
             "human_meta_sha256": root / "data/weighted_asm_audit.meta.json"}
    checks = {}
    for key, path in files.items():
        if path.is_file():
            if baseline.digest(path) != meta[key]:
                raise ValueError(f"Dataset file hash mismatch: {path}")
            checks[key] = "verified"
        else:
            checks[key] = "not available; metadata only"
    index = files["index_sha256"]
    if index.is_file():
        rows = [r for r in baseline.records(index) if r.get("split") == meta["split"]]
        if not rows:
            raise ValueError("Dataset index has no matching split")
        paths = [root / test[key] for row in rows for suite in ("public_tests", "private_tests")
                 for test in row[suite] for key in ("input_path", "output_path")]
        if all(path.is_file() for path in paths):
            import hashlib
            hasher = hashlib.sha256()
            for row in sorted(rows, key=lambda item: item["problem_id"]):
                for suite in ("public_tests", "private_tests"):
                    for test in row[suite]:
                        for key in ("input_path", "output_path"):
                            hasher.update(test[key].encode())
                            hasher.update(baseline.digest(root / test[key]).encode())
            if hasher.hexdigest() != meta["tests_sha256"]:
                raise ValueError("Dataset test contents hash mismatch")
            checks["tests_sha256"] = "verified"
        else:
            checks["tests_sha256"] = "not available; metadata only"
    else:
        checks["tests_sha256"] = "not available; metadata only"
    return checks


def validate_humans(experiments, root, meta=None):
    """Validate human references. For audited, verify source hashes against audited CSV."""
    references, test_counts, submission_ids = {}, {}, {}
    for name, experiment in experiments.items():
        for pid, row in experiment["records"].items():
            human = row["human"]
            if pid in references and references[pid] != human:
                raise ValueError(f"{pid}: human reference mismatch in {name}")
            references[pid] = human
            submission_ids[pid] = human["submission_id"]
            count = row["result"]["tests_total"]
            if pid in test_counts and test_counts[pid] != count:
                raise ValueError(f"{pid}: test count mismatch in {name}")
            test_counts[pid] = count

    # For audited experiments, verify against audited CSV; for historical, use legacy path
    audited = meta and is_audited_experiment(meta)
    if audited:
        human_csv = root / "data/dataset_audit_nyu/human_references.csv"
    else:
        human_csv = root / "data/weighted_asm_summary.csv"

    if human_csv.is_file():
        with human_csv.open(newline="") as handle:
            humans = {r["problem_id"]: r for r in csv.DictReader(handle)}
        for pid, human in references.items():
            if pid not in humans:
                raise ValueError(f"{pid}: missing human reference in CSV")
            human_row = humans[pid]
            if audited:
                # Audited CSV schema: submission_id, weighted_instruction_count, source_hash
                if human_row.get("submission_id") != human["submission_id"]:
                    raise ValueError(f"{pid}: human submission ID mismatch")
                if float(human_row.get("weighted_instruction_count", 0)) != human["weighted_count"]:
                    raise ValueError(f"{pid}: human weighted count mismatch")
                # Verify source hash is present and valid (Step 4 audited human source verification)
                if "source_hash" not in human_row or not human_row["source_hash"]:
                    raise ValueError(f"{pid}: missing or empty human source_hash in audited CSV")
                if not re.fullmatch(r"[0-9a-f]{64}", human_row["source_hash"]):
                    raise ValueError(f"{pid}: invalid source_hash format in audited CSV")
            else:
                # Historical CSV schema: best_submission_id, best_weighted_count
                if human_row.get("best_submission_id") != human["submission_id"]:
                    raise ValueError(f"{pid}: human submission ID mismatch")
                if float(human_row.get("best_weighted_count", 0)) != human["weighted_count"]:
                    raise ValueError(f"{pid}: human weighted count mismatch")
    return references


def correctness_stats(experiment, audited=False):
    records = experiment["records"]
    selected, completed = len(experiment["meta"]["selected_problem_ids"]), len(records)
    categories, tests = Counter(), Counter()
    for row in records.values():
        status = row["status"]
        failures = [test.get("status", "unknown") for test in row["result"].get("test_results", [])
                    if test.get("status") != "passed"]
        tests.update(failures)
        if status == "correct":
            categories["correct"] += 1
        elif status in {"compile_error", "compile_timeout"}:
            categories["compilation_failures"] += 1
        elif status in {"wrong_answer", "incorrect"} and (status == "wrong_answer" or "wrong_answer" in failures):
            categories["incorrect_outputs"] += 1
        else:
            categories[f"other:{status}"] += 1
    correct = categories["correct"]
    scope = "original_sample" if audited else "full_suite"
    return {"selected": selected, "completed": completed, "pending": selected - completed,
            "correct": correct, "compilation_failures": categories["compilation_failures"],
            "incorrect_outputs": categories["incorrect_outputs"],
            "other_failure_categories": {k[6:]: v for k, v in categories.items() if k.startswith("other:")},
            "failed_test_statuses": dict(tests),
            "correctness_scope": scope,
            "correctness_percent_of_completed": 100 * correct / completed if completed else None,
            "coverage_percent": 100 * completed / selected if selected else None}


def common_cohort(experiments):
    ids = sorted(set().union(*(set(e["meta"]["selected_problem_ids"]) for e in experiments.values())))
    common, excluded = [], {}
    for pid in ids:
        reasons = {}
        for name, exp in experiments.items():
            if pid not in exp["meta"]["selected_problem_ids"]:
                reasons[name] = "not selected"
            elif pid not in exp["records"]:
                reasons[name] = "incomplete"
            elif exp["records"][pid]["status"] != "correct":
                reasons[name] = exp["records"][pid]["status"]
        if reasons:
            excluded[pid] = reasons
        else:
            common.append(pid)
    return common, excluded


def assembly_stats(experiments, common):
    stats = {}
    for name, exp in experiments.items():
        own_ids = [pid for pid, row in exp["records"].items() if row["status"] == "correct"]
        own_scores = [exp["records"][pid]["result"]["weighted_instruction_count"] for pid in own_ids]
        scores = [exp["records"][pid]["result"]["weighted_instruction_count"] for pid in common]
        humans = [exp["records"][pid]["human"]["weighted_count"] for pid in common]
        reductions = []
        if "standard" in experiments:
            for pid in common:
                ref = experiments["standard"]["records"][pid]["result"]["weighted_instruction_count"]
                reductions.append(iterative.percentage_reduction(ref, exp["records"][pid]["result"]["weighted_instruction_count"]))
        valid = [value for value in reductions if value is not None]
        stats[name] = {
            "cohort_size": len(common), "mean_weighted_count": mean(scores), "median_weighted_count": median(scores),
            "own_correct_problem_ids": own_ids, "own_correct_count": len(own_ids),
            "own_correct_mean_weighted_count": mean(own_scores),
            "own_correct_median_weighted_count": median(own_scores),
            "human_mean_weighted_count": mean(humans), "human_median_weighted_count": median(humans),
            "mean_reduction_vs_human_percent": mean([iterative.percentage_reduction(h, s) for h, s in zip(humans, scores)]),
            "median_reduction_vs_human_percent": median([iterative.percentage_reduction(h, s) for h, s in zip(humans, scores)]),
            "paired_reduction_vs_standard_count": len(valid),
            "mean_paired_reduction_vs_standard_percent": mean(valid),
            "median_paired_reduction_vs_standard_percent": median(valid),
            "improved_percent": 100 * sum(v > 0 for v in valid) / len(valid) if valid else None,
            "unchanged_percent": 100 * sum(v == 0 for v in valid) / len(valid) if valid else None,
            "worsened_percent": 100 * sum(v < 0 for v in valid) / len(valid) if valid else None,
        }
        if "standard" in experiments:
            pair = {"standard": experiments["standard"]} if name == "standard" else {
                "standard": experiments["standard"], name: exp}
            pair_ids, pair_excluded = common_cohort(pair)
            pair_reductions = [iterative.percentage_reduction(
                experiments["standard"]["records"][pid]["result"]["weighted_instruction_count"],
                exp["records"][pid]["result"]["weighted_instruction_count"]) for pid in pair_ids]
            pair_values = [value for value in pair_reductions if value is not None]
            stats[name]["pairwise_vs_standard"] = {
                "problem_ids": pair_ids, "excluded": pair_excluded, "cohort_size": len(pair_ids),
                "reduction_defined_count": len(pair_values),
                "mean_reduction_percent": mean(pair_values), "median_reduction_percent": median(pair_values),
                "improved_percent": 100 * sum(v > 0 for v in pair_values) / len(pair_values) if pair_values else None,
                "unchanged_percent": 100 * sum(v == 0 for v in pair_values) / len(pair_values) if pair_values else None,
                "worsened_percent": 100 * sum(v < 0 for v in pair_values) / len(pair_values) if pair_values else None,
            }
    return stats


def token_stats(experiments, common):
    stats = {}
    for name, exp in experiments.items():
        rows = [r["tokens"] for r in exp["records"].values()]
        fields = {}
        for key in ("input_tokens", "generated_tokens", "model_calls", "skipped_prompt_tokens"):
            fields[f"mean_{key}"] = mean([r[key] for r in rows])
            fields[f"median_{key}"] = median([r[key] for r in rows])
            fields[f"total_{key}"] = sum(r[key] for r in rows)
        if name == "iterative":
            observed = exp["observed_tokens"]
            fields["observed_including_incomplete"] = {
                "problem_ids": sorted(observed), "problems": len(observed),
                "per_problem": observed,
                **{f"total_{key}": sum(row[key] for row in observed.values())
                   for key in ("input_tokens", "generated_tokens", "model_calls", "skipped_prompt_tokens")},
                "note": "Includes iteration zero, which is the same generation call as standard prompting.",
            }
        differences = []
        if "standard" in experiments:
            differences = [exp["records"][pid]["tokens"]["generated_tokens"]
                           - experiments["standard"]["records"][pid]["tokens"]["generated_tokens"] for pid in common]
        fields.update(completed_problems=len(rows), paired_cohort_size=len(differences),
                      mean_additional_generated_tokens_vs_standard=mean(differences),
                      median_additional_generated_tokens_vs_standard=median(differences))
        if "standard" in experiments:
            for key in ("input_tokens", "model_calls", "skipped_prompt_tokens"):
                delta_values = [exp["records"][pid]["tokens"][key]
                                - experiments["standard"]["records"][pid]["tokens"][key] for pid in common]
                fields[f"mean_additional_{key}_vs_standard"] = mean(delta_values)
                fields[f"median_additional_{key}_vs_standard"] = median(delta_values)
            tradeoffs = []
            for pid, delta in zip(common, differences):
                reduction = iterative.percentage_reduction(
                    experiments["standard"]["records"][pid]["result"]["weighted_instruction_count"],
                    exp["records"][pid]["result"]["weighted_instruction_count"])
                if reduction is not None and delta > 0:
                    tradeoffs.append(reduction / delta)
            fields["positive_extra_cost_cohort_size"] = len(tradeoffs)
            fields["median_reduction_percentage_points_per_extra_generated_token"] = median(tradeoffs)
            pair = {"standard": experiments["standard"]} if name == "standard" else {
                "standard": experiments["standard"], name: exp}
            pair_ids, pair_excluded = common_cohort(pair)
            extra = [exp["records"][pid]["tokens"]["generated_tokens"]
                     - experiments["standard"]["records"][pid]["tokens"]["generated_tokens"] for pid in pair_ids]
            per_extra = []
            for pid, delta in zip(pair_ids, extra):
                reduction = iterative.percentage_reduction(
                    experiments["standard"]["records"][pid]["result"]["weighted_instruction_count"],
                    exp["records"][pid]["result"]["weighted_instruction_count"])
                if reduction is not None and delta > 0:
                    per_extra.append(reduction / delta)
            fields["pairwise_vs_standard"] = {
                "problem_ids": pair_ids, "excluded": pair_excluded, "cohort_size": len(pair_ids),
                "mean_additional_generated_tokens": mean(extra), "median_additional_generated_tokens": median(extra),
                "positive_extra_cost_cohort_size": len(per_extra),
                "median_reduction_percentage_points_per_extra_generated_token": median(per_extra),
            }
            for key in ("input_tokens", "model_calls", "skipped_prompt_tokens"):
                delta_values = [exp["records"][pid]["tokens"][key]
                                - experiments["standard"]["records"][pid]["tokens"][key] for pid in pair_ids]
                fields["pairwise_vs_standard"][f"mean_additional_{key}"] = mean(delta_values)
                fields["pairwise_vs_standard"][f"median_additional_{key}"] = median(delta_values)
        stats[name] = fields
    return stats


def pearson(xs, ys):
    if len(xs) < 2:
        return None
    mx, my = mean(xs), mean(ys)
    numerator = sum((x - mx) * (y - my) for x, y in zip(xs, ys))
    denominator = math.sqrt(sum((x - mx) ** 2 for x in xs) * sum((y - my) ** 2 for y in ys))
    return numerator / denominator if denominator else None


def analyze_runtime(path, experiments, reference):
    if path is None:
        return {"available": False, "reason": "No step4 runtime report was supplied or found."}
    report = read_json(path)
    config = report["configuration"]

    # Detect if report uses audited or historical metadata
    audited = reference and is_audited_experiment(reference)
    expected_metadata_keys = runtime.AUDITED_METADATA_KEYS if audited else runtime.METADATA_KEYS

    for key in expected_metadata_keys:
        if config["metadata"].get(key) != reference.get(key):
            raise ValueError(f"Runtime metadata mismatch: {key}")
    selected = config["selected_problem_ids"]
    if len(set(selected)) != len(selected):
        raise ValueError("Runtime selected IDs contain duplicates")
    rows = {}
    raw_verification = Counter()
    ignored = []
    for row in report["results"]:
        pid, name = row["problem_id"], row["method"]
        if pid not in selected or name not in config["methods"] or (pid, name) in rows:
            raise ValueError("Invalid or duplicate runtime result")
        if name not in experiments:
            ignored.append({"problem_id": pid, "method": name})
            rows[(pid, name)] = row
            continue
        record = experiments[name]["records"].get(pid)
        if record is None or record["status"] != "correct":
            raise ValueError(f"{pid}/{name}: runtime result does not match a correct saved solution")
        checks = {
            "source_sha256": record["source_sha256"],
            "weighted_instruction_count": record["result"]["weighted_instruction_count"],
            "human_best_submission_id": record["human"]["submission_id"],
            "human_weighted_count": record["human"]["weighted_count"],
            "test_scope": "original_native_only",
        }
        for key in ("cpu", "warmups", "repeats", "seed"):
            checks[key] = config[key]
        for key in ("input_sha256", "output_sha256", "human_source_sha256"):
            checks[key] = config["native"][pid][key]
        for key in ("compiler", "target", "flags"):
            checks[key] = reference[key]
        if any(row.get(key) != value for key, value in checks.items()):
            raise ValueError(f"{pid}/{name}: runtime result provenance mismatch")
        if row.get("status") not in {"success", "failed"}:
            raise ValueError(f"{pid}/{name}: unknown runtime status")
        if row["status"] == "success":
            for key in ("median_wall_ms", "median_cpu_ms", "llm_over_human_wall_ratio"):
                if not valid_number(row.get(key)) or row[key] < 0:
                    raise ValueError(f"{pid}/{name}: invalid runtime metric {key}")
            cpu_ratio = row.get("llm_over_human_cpu_ratio")
            if cpu_ratio is not None and (not valid_number(cpu_ratio) or cpu_ratio < 0):
                raise ValueError(f"{pid}/{name}: invalid human CPU ratio")
            if not isinstance(row.get("benchmark_dir"), str):
                raise ValueError(f"{pid}/{name}: missing benchmark directory")
            directory = Path(row["benchmark_dir"])
            verified = 0
            for filename, key in (("summary.json", "summary_sha256"), ("measurements.csv", "measurements_sha256")):
                if not isinstance(row.get(key), str) or not row[key]:
                    raise ValueError(f"{pid}/{name}: missing {key}")
                artifact = directory / filename
                if artifact.is_file():
                    if baseline.digest(artifact) != row[key]:
                        raise ValueError(f"{pid}/{name}: runtime artifact hash mismatch: {filename}")
                    verified += 1
            raw_verification["both_verified" if verified == 2 else "not_fully_available"] += 1
        elif not row.get("failure_reason"):
            raise ValueError(f"{pid}/{name}: missing benchmark failure reason")
        rows[(pid, name)] = row
    common = [pid for pid in selected
              if all(rows.get((pid, name), {}).get("status") == "success" for name in experiments)]
    per_method = {}
    for name in experiments:
        successes = [rows[(pid, name)] for pid in selected if rows.get((pid, name), {}).get("status") == "success"]
        matched = [rows[(pid, name)] for pid in common]
        failures = [{"problem_id": pid, "reason": rows[(pid, name)]["failure_reason"]}
                    for pid in selected if rows.get((pid, name), {}).get("status") == "failed"]
        per_method[name] = {
            "successful": len(successes), "failed": failures,
            "not_recorded": [pid for pid in selected if (pid, name) not in rows],
            "common_cohort_median_wall_ms": median([r["median_wall_ms"] for r in matched]),
            "common_cohort_median_cpu_ms": median([r["median_cpu_ms"] for r in matched]),
            "common_cohort_median_human_wall_ratio": median([r["llm_over_human_wall_ratio"] for r in matched]),
            "common_cohort_median_human_cpu_ratio": median([r["llm_over_human_cpu_ratio"] for r in matched
                                                             if r.get("llm_over_human_cpu_ratio") is not None]),
        }
    associations = {}
    if "standard" in experiments:
        for name in experiments:
            if name == "standard":
                continue
            points = []
            for pid in selected:
                a, b = rows.get((pid, "standard"), {}), rows.get((pid, name), {})
                if a.get("status") != "success" or b.get("status") != "success":
                    continue
                score_reduction = iterative.percentage_reduction(a["weighted_instruction_count"], b["weighted_instruction_count"])
                time_reduction = iterative.percentage_reduction(a["median_wall_ms"], b["median_wall_ms"])
                if score_reduction is not None and time_reduction is not None:
                    points.append({"problem_id": pid, "static_reduction_percent": score_reduction,
                                   "wall_time_reduction_percent": time_reduction})
            associations[name] = {
                "count": len(points), "points": points,
                "pearson_r": pearson([p["static_reduction_percent"] for p in points],
                                     [p["wall_time_reduction_percent"] for p in points]),
            }
    return {
        "available": True, "path": str(path), "sha256": baseline.digest(path),
        "selected_problem_ids": selected, "common_successful_problem_ids": common,
        "common_successful_count": len(common), "per_method": per_method,
        "step4_exclusions": config.get("excluded", {}), "ignored_other_methods": ignored,
        "raw_artifact_verification": dict(raw_verification), "associations": associations,
        "results": [row for (pid, name), row in rows.items() if name in experiments],
        "note": "Methods were timed in separate executions; they are not directly paired timing experiments.",
    }


def ablation_stats(experiment):
    if experiment is None:
        return {"available": False, "reason": "No iterative experiment available."}
    by_problem = experiment["budgets"]
    per_budget = []
    for budget in range(4):
        rows = [(pid, entries[budget]) for pid, entries in by_problem.items() if len(entries) > budget]
        correct = [item["public_weighted_instruction_count"] for _, item in rows if item["public_correct"]]
        per_budget.append({
            "budget": budget, "problem_ids": [pid for pid, _ in rows], "problems": len(rows),
            "public_correct": len(correct), "public_correct_percent": 100 * len(correct) / len(rows) if rows else None,
            "public_correct_score_cohort_size": len(correct),
            "mean_public_correct_weighted_count": mean(correct), "median_public_correct_weighted_count": median(correct),
            "mean_generated_tokens": mean([r["generated_tokens"] for _, r in rows]),
            "median_generated_tokens": median([r["generated_tokens"] for _, r in rows]),
            "mean_input_tokens": mean([r["input_tokens"] for _, r in rows]),
            "mean_model_calls": mean([r["model_calls"] for _, r in rows]),
            "mean_skipped_prompt_tokens": mean([r["skipped_prompt_tokens"] for _, r in rows]),
            "total_accepted_improvements": sum(r["accepted_improvements"] for _, r in rows),
            "total_duplicate_candidates": sum(r["duplicate_candidates"] for _, r in rows),
            "mean_marginal_instruction_reduction": mean([r["marginal_instruction_reduction"] for _, r in rows
                                                        if r["marginal_instruction_reduction"] is not None]),
            "median_marginal_reduction_percent": median([r["marginal_reduction_percent"] for _, r in rows
                                                        if r["marginal_reduction_percent"] is not None]),
            "marginal_score_cohort_size": sum(r["marginal_instruction_reduction"] is not None for _, r in rows),
        })
    complete = [pid for pid, entries in by_problem.items() if len(entries) >= 4]
    score_common = [pid for pid in complete if all(r["public_correct"] for r in by_problem[pid][:4])]
    return {
        "available": True, "scope": "public tests only; intermediate full-suite correctness was not evaluated",
        "per_budget": per_budget, "per_problem": by_problem, "complete_budget_0_to_3_ids": complete,
        "public_correct_at_all_budgets_ids": score_common,
        "common_median_public_scores": [median([by_problem[pid][i]["public_weighted_instruction_count"]
                                               for pid in score_common]) for i in range(4)],
        "common_median_generated_tokens": [median([by_problem[pid][i]["generated_tokens"]
                                                  for pid in complete]) for i in range(4)],
    }


def create_plots(output, analysis):
    plots, skipped = [], {}
    try:
        import matplotlib
        matplotlib.use("Agg")
        import matplotlib.pyplot as plt
    except ImportError:
        return [], {"all": "matplotlib is not installed"}

    def bars(filename, title, ylabel, values):
        values = {k: v for k, v in values.items() if v is not None}
        if not values:
            skipped[filename] = "No eligible measurements"
            return
        fig, ax = plt.subplots(figsize=(7, 4))
        ax.bar(list(values), list(values.values()))
        ax.set_title(title)
        ax.set_ylabel(ylabel)
        fig.tight_layout()
        fig.savefig(output / filename)
        plt.close(fig)
        plots.append(filename)

    # Determine correctness label based on scope
    correctness_label = "Original-sample correctness (completed only)"
    for exp_stats in analysis["correctness"].values():
        if exp_stats.get("correctness_scope") == "full_suite":
            correctness_label = "Full-suite correctness (completed only)"
            break

    bars("correctness.png", correctness_label, "Correct (%)",
         {k: v["correctness_percent_of_completed"] for k, v in analysis["correctness"].items()})
    bars("assembly_reduction.png", "Common-correct cohort vs standard", "Median reduction (%)",
         {k: v["median_paired_reduction_vs_standard_percent"] for k, v in analysis["assembly"].items()})
    bars("generated_tokens.png", "Generated tokens (completed problems)", "Median tokens",
         {k: v["median_generated_tokens"] for k, v in analysis["tokens"].items()})
    rt = analysis["runtime"]
    bars("runtime.png", "Runtime: common successful cohort", "Median wall time (ms)",
         {k: v["common_cohort_median_wall_ms"] for k, v in rt.get("per_method", {}).items()})
    points = [(name, p) for name, a in rt.get("associations", {}).items() for p in a["points"]]
    if points:
        fig, ax = plt.subplots(figsize=(7, 4))
        for name in sorted({name for name, _ in points}):
            items = [p for n, p in points if n == name]
            ax.scatter([p["static_reduction_percent"] for p in items],
                       [p["wall_time_reduction_percent"] for p in items], label=name)
        ax.set(xlabel="Static reduction vs standard (%)", ylabel="Wall-time reduction vs standard (%)",
               title="Descriptive association; separate timing runs")
        ax.legend()
        fig.tight_layout()
        fig.savefig(output / "assembly_vs_runtime.png")
        plt.close(fig)
        plots.append("assembly_vs_runtime.png")
    else:
        skipped["assembly_vs_runtime.png"] = "No matched runtime observations"
    ablation = analysis["ablation"]
    for filename, key, label in (
        ("iteration_assembly.png", "common_median_public_scores", "Median public-correct score"),
        ("iteration_tokens.png", "common_median_generated_tokens", "Median cumulative generated tokens"),
    ):
        values = ablation.get(key, [])
        if len(values) != 4 or any(value is None for value in values):
            skipped[filename] = "No common cohort with all four budgets"
            continue
        fig, ax = plt.subplots(figsize=(6, 4))
        ax.plot(range(4), values, marker="o")
        ax.set(xlabel="Iteration budget", ylabel=label, xticks=range(4))
        fig.tight_layout()
        fig.savefig(output / filename)
        plt.close(fig)
        plots.append(filename)
    return plots, skipped


def write_report(output, analysis, experiments):
    output.mkdir(parents=True, exist_ok=False)
    if analysis["plots_disabled"]:
        plots, skipped = [], {"all": "Plot generation disabled with --no-plots"}
    else:
        plots, skipped = create_plots(output, analysis)
    analysis["plots"] = plots
    analysis["skipped_plots"] = skipped
    baseline.atomic_json(output / "analysis.json", analysis)
    rows = []
    rt_rows = {(r["problem_id"], r["method"]): r for r in analysis["runtime"].get("results", [])}
    common = set(analysis["common_correct_problem_ids"])
    for name, exp in experiments.items():
        for pid in exp["meta"]["selected_problem_ids"]:
            record = exp["records"].get(pid)
            row = {"problem_id": pid, "method": name, "status": record["status"] if record else "pending",
                   "common_correct": pid in common}
            if record:
                row.update(weighted_instruction_count=record["result"].get("weighted_instruction_count"),
                           human_submission_id=record["human"]["submission_id"],
                           human_weighted_count=record["human"]["weighted_count"], **record["tokens"])
                standard_record = experiments.get("standard", {}).get("records", {}).get(pid)
                if record["status"] == "correct" and standard_record and standard_record["status"] == "correct":
                    row["reduction_vs_standard_percent"] = iterative.percentage_reduction(
                        standard_record["result"]["weighted_instruction_count"],
                        record["result"]["weighted_instruction_count"])
                    row["additional_generated_tokens_vs_standard"] = (
                        record["tokens"]["generated_tokens"]
                        - standard_record["tokens"]["generated_tokens"])
                    for key in ("input_tokens", "model_calls", "skipped_prompt_tokens"):
                        row[f"additional_{key}_vs_standard"] = record["tokens"][key] - standard_record["tokens"][key]
            timing = rt_rows.get((pid, name))
            if timing:
                for key in ("status", "failure_reason", "median_wall_ms", "median_cpu_ms",
                            "llm_over_human_wall_ratio", "llm_over_human_cpu_ratio"):
                    row["runtime_" + key] = timing.get(key)
            rows.append(row)
    fields = ("problem_id", "method", "status", "common_correct", "weighted_instruction_count",
              "human_submission_id", "human_weighted_count", "reduction_vs_standard_percent",
              "input_tokens", "generated_tokens", "model_calls", "skipped_prompt_tokens",
              "additional_generated_tokens_vs_standard", "additional_input_tokens_vs_standard",
              "additional_model_calls_vs_standard", "additional_skipped_prompt_tokens_vs_standard",
              "runtime_status", "runtime_failure_reason",
              "runtime_median_wall_ms", "runtime_median_cpu_ms", "runtime_llm_over_human_wall_ratio",
              "runtime_llm_over_human_cpu_ratio")
    with (output / "per_problem.csv").open("w", newline="") as handle:
        writer = csv.DictWriter(handle, fieldnames=fields)
        writer.writeheader()
        writer.writerows(rows)
    with (output / "iteration_budgets.csv").open("w", newline="") as handle:
        fields = ("problem_id", "budget", "selected_iteration", "selected_source_sha256", "public_status", "public_correct",
                  "public_weighted_instruction_count", "marginal_instruction_reduction", "marginal_reduction_percent",
                  "accepted_improvements", "duplicate_candidates", "input_tokens", "generated_tokens",
                  "model_calls", "skipped_prompt_tokens")
        writer = csv.DictWriter(handle, fieldnames=fields)
        writer.writeheader()
        for pid, budgets in analysis["ablation"].get("per_problem", {}).items():
            for budget in budgets:
                writer.writerow({"problem_id": pid, **budget})
    lines = ["# Qwen 1.5B comparative analysis", ""]

    # Use appropriate terminology based on evaluation protocol
    protocol = analysis.get("evaluation_protocol", "legacy")
    if protocol == "audited":
        cohort_label = "Common original-sample-correct cohort"
        scope_note = "evaluates original-sample correctness only"
    else:
        cohort_label = "Common full-suite-correct cohort"
        scope_note = "is based on the full test suite"

    lines.append(f"{cohort_label}: **{len(common)}** problems.")
    lines.append("Human references minimize weighted static assembly score; they are not necessarily fastest.")
    lines += ["", "| Method | Selected | Completed | Correct | Correct / completed |",
             "|---|---:|---:|---:|---:|"]
    for name, stats in analysis["correctness"].items():
        rate = stats["correctness_percent_of_completed"]
        lines.append(f"| {name} | {stats['selected']} | {stats['completed']} | {stats['correct']} | "
                     f"{f'{rate:.1f}%' if rate is not None else 'unavailable'} |")
    def display(value):
        return "unavailable" if value is None else f"{value:.2f}"

    if protocol == "audited":
        cohort_desc = "Assembly statistics use the common original-sample-correct cohort."
    else:
        cohort_desc = "Assembly statistics use the common full-suite-correct cohort."

    lines += ["", "## Assembly and generation cost", "",
              f"{cohort_desc} Token medians use all completed problems.",
              "Iterative costs include iteration zero (the standard call); do not add them to standard totals.",
              "", "| Method | Median static score | Median reduction vs standard (%) | Median generated tokens |",
              "|---|---:|---:|---:|"]
    for name in analysis["correctness"]:
        assembly, tokens = analysis["assembly"][name], analysis["tokens"][name]
        lines.append(f"| {name} | {display(assembly['median_weighted_count'])} | "
                     f"{display(assembly['median_paired_reduction_vs_standard_percent'])} | "
                     f"{display(tokens['median_generated_tokens'])} |")
    lines += ["", "## Iteration budgets", "",
              "Scores below are medians among public-correct solutions at each budget; cohorts can differ.",
              "", "| Budget | Available | Public correct | Median public-correct score | Median generated tokens |",
              "|---:|---:|---:|---:|---:|"]
    for budget in analysis["ablation"].get("per_budget", []):
        lines.append(f"| {budget['budget']} | {budget['problems']} | {budget['public_correct']} | "
                     f"{display(budget['median_public_correct_weighted_count'])} | {display(budget['median_generated_tokens'])} |")
    lines += ["", "## Runtime", ""]
    if analysis["runtime"]["available"]:
        rt = analysis["runtime"]
        lines.append(f"Common successful benchmarks across available methods: **{rt['common_successful_count']}** "
                     f"of {len(rt['selected_problem_ids'])} selected.")
        lines += ["", "| Method | Successful | Failed | Common-cohort median wall ms |",
                  "|---|---:|---:|---:|"]
        for name, stats in rt["per_method"].items():
            lines.append(f"| {name} | {stats['successful']} | {len(stats['failed'])} | "
                         f"{display(stats['common_cohort_median_wall_ms'])} |")
    else:
        lines.append(analysis["runtime"]["reason"])
    lines += ["", "Pairwise-vs-standard cohorts and per-method correct-only counts are separately labelled in `analysis.json`; their cohorts can differ.",
              "See `analysis.json` and `per_problem.csv` for counts, exclusions, matched reductions and costs.",
              "Iteration budgets use public tests only; intermediate held-out correctness was not evaluated.",
              "Runtime results, if present, are separately executed and are not directly paired timing experiments.",
              "Native samples may be unrepresentative and process startup or scheduling may dominate.",
              "Existing generated correctness tests have known validity concerns.", "",
              "## Availability"]
    for key, value in analysis["dataset_verification"].items():
        lines.append(f"- Dataset {key}: {value}")
    for name, reason in analysis["unavailable"].items():
        lines.append(f"- {name}: {reason}")
    if not analysis["runtime"]["available"]:
        lines.append(f"- Runtime: {analysis['runtime']['reason']}")
    for name, reason in skipped.items():
        lines.append(f"- Plot {name}: {reason}")
    if plots:
        lines += ["", "## Plots"] + [f"- [{name}]({name})" for name in plots]
    (output / "SUMMARY.md").write_text("\n".join(lines) + "\n")


def parse_args():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--root", type=Path, default=Path(__file__).resolve().parent)
    parser.add_argument("--standard-dir", type=Path, default=Path("data/qwen15b_prompting/standard"))
    parser.add_argument("--assembly-aware-dir", type=Path, default=Path("data/qwen15b_prompting/assembly_aware"))
    parser.add_argument("--iterative-dir", type=Path, default=Path("data/qwen15b_iterative"))
    parser.add_argument("--grpo-dir", type=Path, help="Optional compatible trained-checkpoint results")
    parser.add_argument("--runtime-report", type=Path,
                        help="Step4 report.json; default uses data/qwen15b_runtime/report.json if present")
    parser.add_argument("--output", type=Path, default=Path("reports/qwen15b_analysis"))
    parser.add_argument("--no-plots", action="store_true")
    return parser.parse_args()


def run(args):
    root = args.root.resolve()
    dirs = {
        "standard": (root / args.standard_dir).resolve(),
        "assembly_aware": (root / args.assembly_aware_dir).resolve(),
        "iterative": (root / args.iterative_dir).resolve(),
    }
    if args.grpo_dir is not None:
        dirs["grpo"] = (root / args.grpo_dir).resolve()
    output = (root / args.output).resolve()
    runtime_path = (root / (args.runtime_report or Path("data/qwen15b_runtime/report.json"))).resolve()
    for path in [*dirs.values(), runtime_path]:
        if output == path or output in path.parents or path in output.parents:
            raise ValueError("Output must be separate from input experiments and runtime report")
    if output.exists():
        raise ValueError("Output already exists; choose a new directory")
    if args.runtime_report is not None and not runtime_path.is_file():
        raise ValueError(f"Runtime report not found: {runtime_path}")
    if args.grpo_dir is not None and not (dirs["grpo"] / "run_meta.json").is_file():
        raise ValueError(f"GRPO metadata not found: {dirs['grpo']}")
    metas, unavailable = {}, {}
    for name, directory in dirs.items():
        path = directory / "run_meta.json"
        if not path.is_file():
            unavailable[name] = f"No run_meta.json at {path}"
            continue
        meta = read_json(path)
        validate_metadata(name, meta)
        metas[name] = meta
    if "iterative" in metas and "standard" not in metas:
        raise ValueError("Iterative results require the original standard experiment")
    if "grpo" in metas and "standard" not in metas:
        raise ValueError("GRPO results require standard metadata to validate the parent model")
    reference = metas.get("standard") or next(iter(metas.values()), None)
    for name, meta in metas.items():
        validate_metadata(name, meta, reference)
    dataset_checks = verify_dataset(root, reference) if reference else {}
    experiments = {}
    for name in ("standard", "assembly_aware", "grpo"):
        if name in metas:
            experiments[name] = load_prompting(name, dirs[name], metas[name])
    if "iterative" in metas:
        experiments["iterative"] = load_iterative(dirs["iterative"], metas["iterative"], experiments.get("standard"))

    # Validate split membership: for audited, use audited dataset; for historical, use legacy index
    audited = reference and is_audited_experiment(reference)
    if audited:
        # Load audited dataset to validate split membership
        try:
            problems, humans_audit, eligible, audit_meta = load_audited_dataset(root, reference)
            for name, exp in experiments.items():
                for pid in exp["meta"]["selected_problem_ids"]:
                    if pid not in eligible:
                        raise ValueError(f"{name}/{pid}: not in audited split")
                    if pid in exp["records"]:
                        # Audited: exactly 1 original sample
                        if exp["records"][pid]["result"].get("tests_total") != 1:
                            raise ValueError(f"{name}/{pid}: original-sample test count mismatch")
        except Exception as exc:
            raise ValueError(f"Audited dataset validation failed: {exc}") from exc
    else:
        # Historical: use legacy data_prep_index.jsonl
        index = root / "data/data_prep_index.jsonl"
        if index.is_file() and reference:
            indexed = {row["problem_id"]: row for row in baseline.records(index) if row.get("split") == reference["split"]}
            for name, exp in experiments.items():
                for pid in exp["meta"]["selected_problem_ids"]:
                    if pid not in indexed:
                        raise ValueError(f"{name}/{pid}: not in indexed split")
                    if pid in exp["records"]:
                        expected = len(indexed[pid]["public_tests"]) + len(indexed[pid]["private_tests"])
                        if exp["records"][pid]["result"].get("tests_total") != expected:
                            raise ValueError(f"{name}/{pid}: test count mismatch")

    humans = validate_humans(experiments, root, reference)
    common, excluded = common_cohort(experiments) if experiments else ([], {})
    runtime_analysis = (analyze_runtime(runtime_path if runtime_path.is_file() else None, experiments, reference)
                        if experiments else {"available": False, "reason": "No experiments available."})
    provenance = {}
    for name, exp in experiments.items():
        iteration_hashes = {}
        if name == "iterative":
            for pid in exp["meta"]["selected_problem_ids"]:
                for number in range(exp["meta"]["iterations"] + 1):
                    path = exp["directory"] / "problems" / pid / f"iteration_{number}" / "result.json"
                    if path.is_file():
                        iteration_hashes[f"{pid}/iteration_{number}"] = baseline.digest(path)
        provenance[name] = {
            "directory": str(exp["directory"]), "metadata": exp["meta"],
            "metadata_sha256": baseline.digest(exp["directory"] / "run_meta.json"),
            "completed": {pid: {"result_sha256": row["result_sha256"], "source_sha256": row["source_sha256"],
                                "final_metrics_sha256": row.get("final_metrics_sha256")}
                          for pid, row in exp["records"].items()},
            "iteration_result_sha256": iteration_hashes,
        }
    analysis = {
        "unavailable": unavailable, "dataset_verification": dataset_checks, "provenance": provenance,
        "selected_problem_ids": {name: exp["meta"]["selected_problem_ids"] for name, exp in experiments.items()},
        "human_references": humans,
        "correctness": {name: correctness_stats(exp, audited) for name, exp in experiments.items()},
        "common_correct_problem_ids": common, "common_correct_exclusions": excluded,
        "assembly": assembly_stats(experiments, common), "tokens": token_stats(experiments, common),
        "runtime": runtime_analysis, "ablation": ablation_stats(experiments.get("iterative")),
        "plots_disabled": args.no_plots,
        "evaluation_protocol": "audited" if audited else "legacy",
        "limitations": [
            "Original-sample pass rate reflects evaluation on a single representative native input per problem.",
            "Intermediate budgets use public feedback only; no intermediate held-out evaluation was performed.",
            "The human reference minimizes static weighted assembly score and is not necessarily fastest.",
            "Separate runtime measurements are not paired timing experiments and native samples can be unrepresentative.",
            "Matched correct cohorts are conditional on correctness and do not represent all selected problems.",
        ] if audited else [
            "Full-suite status reflects the saved test suite, which has known generated-input validity concerns.",
            "Intermediate budgets use public feedback only; no intermediate held-out evaluation was performed.",
            "The human reference minimizes static weighted assembly score and is not necessarily fastest.",
            "Separate runtime measurements are not paired timing experiments and native samples can be unrepresentative.",
            "Matched correct cohorts are conditional on correctness and do not represent all selected problems.",
        ],
    }
    write_report(output, analysis, experiments)
    print(f"Saved analysis.json, per_problem.csv, iteration_budgets.csv and SUMMARY.md in {output}")


if __name__ == "__main__":
    try:
        run(parse_args())
    except (OSError, ValueError, KeyError) as exc:
        sys.exit(f"ERROR: {exc}")
