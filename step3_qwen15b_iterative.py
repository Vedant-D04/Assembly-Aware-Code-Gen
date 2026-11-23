#!/usr/bin/env python3
"""Iteratively optimize Qwen2.5-Coder-1.5B with public-test feedback.

The standard-prompting run is immutable input. Refinement and acceptance use
public tests only. The selected final solution is evaluated once with the full
suite after refinement; that private evaluation never affects selection.
"""

import argparse
import copy
import fcntl
import hashlib
import importlib.metadata
import json
import math
import os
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
    """Evaluate only public tests without mutating the dataset row."""
    result = evaluator(source, public_problem_row(row), root, weights)
    result["evaluation_scope"] = "public"
    return result


def evaluate_full(source, row, root, weights, evaluator=baseline.evaluate):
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
    """Count tokens only for actual model calls; report skipped prompt tokens separately."""
    totals = {"input_tokens": 0, "generated_tokens": 0, "skipped_prompt_tokens": 0, "model_calls": 0}
    for result in [baseline_result, *iteration_results]:
        input_count = result.get("input_tokens", 0)
        if result.get("model_call", False):
            totals["input_tokens"] += input_count
            totals["generated_tokens"] += result.get("generated_tokens", 0)
            totals["model_calls"] += 1
        else:
            totals["skipped_prompt_tokens"] += input_count
    return totals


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
    metadata_path = baseline_dir / "run_meta.json"
    metadata = load_json(metadata_path)
    if metadata.get("mode") != "standard" or metadata.get("split") != "eval":
        raise ValueError("Input baseline must be standard prompting on the held-out eval split")
    selected_ids = metadata.get("selected_problem_ids")
    if not isinstance(selected_ids, list) or not selected_ids:
        raise ValueError("Input baseline must record selected_problem_ids")
    if metadata.get("selected_count") != len(selected_ids):
        raise ValueError("Baseline selected_count does not match selected_problem_ids")
    index, human_csv, human_meta, problems, humans, eligible = prompting.load_inputs(root, "eval")
    if (len(set(selected_ids)) != len(selected_ids)
            or selected_ids != sorted(selected_ids)
            or not set(selected_ids).issubset(eligible)):
        raise ValueError("Baseline IDs must be a sorted unique subset of held-out eval IDs")
    tests_sha256 = prompting.validate_dataset(root, problems, humans, eligible)
    expected_hashes = {
        "index_sha256": digest(index),
        "human_summary_sha256": digest(human_csv),
        "human_meta_sha256": digest(human_meta),
        "tests_sha256": tests_sha256,
        "scorer_sha256": digest(root / "step1c_weighted_asm.py"),
        "baseline_script_sha256": digest(root / "step2_qwen15b_baseline.py"),
        "script_sha256": digest(root / "step2_qwen15b_prompting.py"),
    }
    for key, expected in expected_hashes.items():
        if metadata.get(key) != expected:
            raise ValueError(f"Baseline metadata hash mismatch: {key}")
    rows, result_hashes, source_hashes = {}, {}, {}
    for pid in selected_ids:
        directory = baseline_dir / "problems" / pid
        result_path = directory / "result.json"
        result = load_json(result_path)
        if result.get("problem_id") != pid or result.get("split") != "eval":
            raise ValueError(f"Invalid baseline result for {pid}")
        if "input_tokens" not in result or "generated_tokens" not in result:
            raise ValueError(f"Baseline token fields missing for {pid}")
        rows[pid] = result
        result_hashes[pid] = digest(result_path)
        if (directory / "solution.cpp").exists():
            source_hashes[pid] = digest(directory / "solution.cpp")
    return {
        "metadata": metadata, "metadata_path": metadata_path, "problems": problems,
        "humans": humans, "selected_ids": selected_ids, "rows": rows,
        "baseline_dir": baseline_dir, "result_hashes": result_hashes,
        "source_hashes": source_hashes,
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
    destination = output / "problems" / pid / "iteration_0"
    source_dir = data["baseline_dir"] / "problems" / pid
    destination.mkdir(parents=True, exist_ok=True)
    for name in ("prompt.txt", "raw_response.txt", "solution.cpp"):
        copy_if_present(source_dir / name, destination / name)
    full_result = dict(data["rows"][pid])
    atomic_json(destination / "full_result.json", full_result)
    source = destination / "solution.cpp"
    if source.exists():
        public_result = evaluate_public(
            source, data["problems"][pid], root, data["metadata"]["weights"]
        )
    else:
        public_result = {
            "status": full_result.get("status", "no_source"),
            "tests_passed": 0,
            "tests_total": len(data["problems"][pid]["public_tests"]),
            "test_results": [],
            "evaluation_scope": "public",
        }
    public_result.update(
        problem_id=pid, split="eval", iteration=0, source_sha256=digest(source) if source.exists() else None,
        model_call=full_result.get("status") != "context_limit",
        input_tokens=full_result.get("input_tokens", 0),
        generated_tokens=full_result.get("generated_tokens", 0)
        if full_result.get("status") != "context_limit" else 0,
        accepted=True, acceptance_reason="initial_standard_prompt_result",
    )
    atomic_json(destination / "result.json", public_result)
    return public_result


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
        if result.get("source_sha256") == candidate_hash and result.get("evaluation_scope") == "public":
            return result
    return None


def final_metrics(data, pid, best, best_source, iteration_results, full_result, output):
    initial = load_json(output / "problems" / pid / "iteration_0" / "result.json")
    tokens = cumulative_tokens(initial, iteration_results)
    initial_score = initial.get("weighted_instruction_count") if initial.get("status") == "correct" else None
    best_score = best.get("weighted_instruction_count") if best.get("status") == "correct" else None
    final_source = output / "problems" / pid / "final" / "solution.cpp"
    selected_iteration = best.get("iteration", 0)
    return {
        "problem_id": pid, "split": "eval", "selected_iteration": selected_iteration,
        "selected_source_path": str(final_source.relative_to(output)) if final_source.exists() else None,
        "selected_source_sha256": digest(final_source) if final_source.exists() else None,
        "initial_public_status": initial.get("status"),
        "best_public_status": best.get("status"),
        "initial_public_weighted_instruction_count": initial_score,
        "best_public_weighted_instruction_count": best_score,
        "public_instruction_reduction_percent": percentage_reduction(initial_score, best_score),
        "final_full_status": full_result.get("status"),
        "final_full_tests_passed": full_result.get("tests_passed", 0),
        "final_full_tests_total": full_result.get("tests_total", 0),
        "final_full_result_sha256": None,
        "human_best_weighted_count": data["humans"][pid]["best_weighted_count"],
        "accepted_improvements": sum(bool(item.get("accepted")) for item in iteration_results),
        "iterations_completed": len(iteration_results),
        "total_model_calls": tokens["model_calls"],
        "cumulative_input_tokens": tokens["input_tokens"],
        "cumulative_generated_tokens": tokens["generated_tokens"],
        "skipped_prompt_tokens": tokens["skipped_prompt_tokens"],
    }


def load_completed_final(final_dir):
    metrics_path, result_path = final_dir / "final.json", final_dir / "result.json"
    if not metrics_path.exists() or not result_path.exists():
        return None
    metrics = load_json(metrics_path)
    if metrics.get("final_full_result_sha256") != digest(result_path):
        raise ValueError(f"Final evaluation hash mismatch: {result_path}")
    validate_saved_source(final_dir / "solution.cpp", {
        "source_sha256": metrics.get("selected_source_sha256")
    })
    return metrics


def write_summary(output, data, completed):
    rows = [completed[pid] for pid in data["selected_ids"] if pid in completed]
    reductions = [row["public_instruction_reduction_percent"] for row in rows
                  if row["public_instruction_reduction_percent"] is not None]
    atomic_json(output / "summary.json", {
        "selected_problems": len(data["selected_ids"]),
        "completed_problems": len(rows),
        "pending_problems": len(data["selected_ids"]) - len(rows),
        "best_public_statuses": dict(Counter(row["best_public_status"] for row in rows)),
        "final_full_statuses": dict(Counter(row["final_full_status"] for row in rows)),
        "median_public_instruction_reduction_percent": statistics.median(reductions) if reductions else None,
        "per_problem": rows,
    })


def build_parser():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--root", type=Path, default=Path(__file__).resolve().parent)
    parser.add_argument("--baseline", type=Path, default=Path("data/qwen15b_prompting/standard"))
    parser.add_argument("--output", type=Path, default=Path("data/qwen15b_iterative"))
    parser.add_argument("--iterations", type=int, default=3)
    parser.add_argument("--resume", action="store_true")
    return parser


def run(args):
    if args.iterations < 1:
        raise ValueError("--iterations must be positive")
    root = args.root.resolve()
    baseline_dir, output = (root / args.baseline).resolve(), (root / args.output).resolve()
    if baseline_dir == output or baseline_dir in output.parents or output in baseline_dir.parents:
        raise ValueError("Baseline and iterative output must be separate, non-nested directories")
    data = load_baseline(root, baseline_dir)
    validate_toolchain(root, data)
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
    metadata = {
        "baseline_metadata_sha256": digest(data["metadata_path"]),
        "baseline_result_sha256": data["result_hashes"],
        "baseline_source_sha256": data["source_hashes"],
        "iterative_script_sha256": digest(Path(__file__)),
        "baseline_script_sha256": digest(root / "step2_qwen15b_baseline.py"),
        "prompting_script_sha256": digest(root / "step2_qwen15b_prompting.py"),
        "scorer_sha256": digest(root / "step1c_weighted_asm.py"),
        "refinement_prompt_template": REFINEMENT_TEMPLATE,
        "index_sha256": data["metadata"]["index_sha256"],
        "human_summary_sha256": data["metadata"]["human_summary_sha256"],
        "human_meta_sha256": data["metadata"]["human_meta_sha256"],
        "tests_sha256": data["metadata"]["tests_sha256"],
        "iterations": args.iterations, "selected_problem_ids": data["selected_ids"],
        "split": "eval", "base": data["metadata"]["base"], "base_sha": data["metadata"]["base_sha"],
        "compiler": data["metadata"]["compiler"], "target": data["metadata"]["target"],
        "flags": data["metadata"]["flags"], "weights": data["metadata"]["weights"],
        "precision": precision, "max_new_tokens": data["metadata"]["max_new_tokens"],
        "do_sample": False, "packages": packages,
    }
    metadata_path = output / "run_meta.json"
    if metadata_path.exists() and not args.resume:
        raise ValueError(f"Results already exist: {output}; use --resume")
    if metadata_path.exists() and load_json(metadata_path) != metadata:
        raise ValueError("Iterative configuration, prompt, packages, or baseline inputs changed")
    atomic_json(metadata_path, metadata)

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
    options = {"dtype": dtype, "device_map": {"": 0}, "revision": data["metadata"]["base_sha"],
               "use_safetensors": True}
    if precision == "4bit":
        options["quantization_config"] = BitsAndBytesConfig(
            load_in_4bit=True, bnb_4bit_quant_type="nf4",
            bnb_4bit_use_double_quant=True, bnb_4bit_compute_dtype=dtype)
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
                prompting.baseline.statement_from_row(data["problems"][pid]),
                best, latest, latest_source, iteration)
            (problem_dir / "prompt.txt").write_text(prompt)
            chat = tokenizer.apply_chat_template(
                [{"role": "user", "content": prompt}], tokenize=False, add_generation_prompt=True)
            inputs = tokenizer(chat, return_tensors="pt").to(model.get_input_embeddings().weight.device)
            input_tokens = inputs["input_ids"].shape[1]
            result = {
                "problem_id": pid, "iteration": iteration, "evaluation_scope": "public",
                "input_tokens": input_tokens, "generated_tokens": 0, "model_call": False,
                "skipped_prompt_tokens": 0, "accepted": False, "tests_passed": 0,
                "tests_total": len(data["problems"][pid]["public_tests"]),
            }
            if input_tokens + data["metadata"]["max_new_tokens"] > context_limit:
                result.update(status="context_limit", skipped_prompt_tokens=input_tokens,
                              acceptance_reason="candidate_context_limit")
            else:
                with torch.inference_mode():
                    generated = model.generate(
                        **inputs, max_new_tokens=data["metadata"]["max_new_tokens"],
                        do_sample=False, num_beams=1, pad_token_id=tokenizer.eos_token_id)
                tokens = generated[0, input_tokens:]
                text = tokenizer.decode(tokens, skip_special_tokens=True)
                result.update(model_call=True, generated_tokens=len(tokens),
                              hit_token_limit=len(tokens) >= data["metadata"]["max_new_tokens"])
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
                        result.update({key: value for key, value in cached.items()
                                       if key not in {"iteration", "accepted", "acceptance_reason",
                                                      "input_tokens", "generated_tokens", "model_call",
                                                      "source_sha256"}})
                        result.update(duplicate_candidate=True,
                                      duplicate_of_iteration=cached["iteration"],
                                      cached_public_evaluation=True)
                    else:
                        result.update(evaluate_public(
                            candidate_source, data["problems"][pid], root, data["metadata"]["weights"]))
                        result["duplicate_candidate"] = False
                    accepted, reason = decide_acceptance(
                        best.get("status"), best.get("weighted_instruction_count"),
                        result.get("status"), result.get("weighted_instruction_count"))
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
        final_dir = output / "problems" / pid / "final"
        final_dir.mkdir(parents=True, exist_ok=True)
        full_result = {"status": "no_source", "evaluation_scope": "full", "tests_passed": 0,
                       "tests_total": len(data["problems"][pid]["public_tests"])
                       + len(data["problems"][pid]["private_tests"])}
        if best_source and best_source.is_file():
            copy_if_present(best_source, final_dir / "solution.cpp")
            full_result = evaluate_full(final_dir / "solution.cpp", data["problems"][pid],
                                        root, data["metadata"]["weights"])
        atomic_json(final_dir / "result.json", full_result)
        metrics = final_metrics(data, pid, best, best_source, iterations, full_result, output)
        metrics["final_full_result_sha256"] = digest(final_dir / "result.json")
        atomic_json(final_dir / "final.json", metrics)
        completed[pid] = metrics
        write_summary(output, data, completed)
        print(f"[{number}/{len(data['selected_ids'])}] {pid}: public={best.get('status')} "
              f"full={full_result.get('status')}", flush=True)


if __name__ == "__main__":
    try:
        run(build_parser().parse_args())
    except KeyboardInterrupt:
        sys.exit("Stopped. Completed iteration records are saved; restart with --resume.")
    except (OSError, ValueError, KeyError, subprocess.SubprocessError) as exc:
        sys.exit(f"ERROR: {exc}")
