#!/usr/bin/env python3
"""One CodeNet-finetuned Qwen attempt per problem, evaluated against human best.

Try --sample 10 --resume first, then omit --sample to resume the full cohort.
Generated code is retained for both passing and failing solutions. Weighted
instruction counts are calculated only after all available tests pass.
"""

import argparse
import csv
import fcntl
import hashlib
import importlib.metadata
import json
import math
import os
import random
import re
import resource
import signal
import statistics
import subprocess
import sys
import tempfile
from collections import Counter
from pathlib import Path

from step1c_weighted_asm import FLAGS, records, score_assembly

ADAPTER = "felixwangg/Qwen2.5-Coder-7B-func-stage1-4k"
BASE = "Qwen/Qwen2.5-Coder-7B-Instruct"
DATASET = "felixwangg/codenet-c-cpp-stage1-4k"
PROMPT = """Solve the following programming problem in C++17.

Your solution must be correct for all valid inputs.
Follow the input and output formats exactly and handle all stated constraints.

Return only the complete C++17 source code.

Problem:
{statement}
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


def statement_from_row(row):
    if row.get("problem_statement"):
        return row["problem_statement"]
    text = row["prompt_text"]
    marker = "// Problem Statement:"
    if marker not in text:
        raise ValueError(f"{row['problem_id']}: cannot isolate problem statement from prompt_text")
    text = text.split(marker, 1)[1].split("// Implement your optimized C++17 solution below:", 1)[0]
    return "\n".join(re.sub(r"^\s*// ?", "", line) for line in text.splitlines()).strip()


def extract_code(text):
    blocks = re.findall(r"```[^\n]*\n(.*?)```", text, flags=re.S)
    if blocks:
        candidates = [block for block in blocks if re.search(r"\bmain\s*\(", block)]
        if len(candidates) != 1:
            raise ValueError("Expected exactly one complete program in the code blocks")
        return candidates[0].strip() + "\n"
    text = text.strip()
    if not re.search(r"\bmain\s*\(", text):
        raise ValueError("Generated text does not contain a main function")
    return text + "\n"


def normalize(text):
    return "\n".join(line.rstrip() for line in text.strip().splitlines())


def run_test(executable, test, root, directory, timeout, memory_mb):
    def limits():
        resource.setrlimit(resource.RLIMIT_CPU, (math.ceil(timeout), math.ceil(timeout) + 1))
        resource.setrlimit(resource.RLIMIT_AS, (memory_mb * 1024**2,) * 2)
        resource.setrlimit(resource.RLIMIT_FSIZE, (2_000_000,) * 2)
        resource.setrlimit(resource.RLIMIT_CORE, (0, 0))

    stdout_path = directory / "stdout.txt"
    with (root / test["input_path"]).open("rb") as stdin, stdout_path.open("wb") as stdout:
        process = subprocess.Popen(
            [str(executable)], stdin=stdin, stdout=stdout, stderr=subprocess.DEVNULL,
            cwd=directory, preexec_fn=limits, start_new_session=True,
        )
        try:
            process.wait(timeout=timeout)
            status = "success" if process.returncode == 0 else "runtime_error"
        except subprocess.TimeoutExpired:
            status = "timeout"
        finally:
            try:
                os.killpg(process.pid, signal.SIGKILL)
            except ProcessLookupError:
                pass
            process.wait()
    if status != "success":
        return status
    if stdout_path.stat().st_size >= 2_000_000:
        return "output_limit"
    expected = (root / test["output_path"]).read_text(errors="replace")
    actual = stdout_path.read_text(errors="replace")
    return "passed" if normalize(actual) == normalize(expected) else "wrong_answer"


def evaluate(source, row, root, weights, timeout_scale=2.0):
    result = {"status": "compile_error", "tests_passed": 0,
              "tests_total": len(row["public_tests"]) + len(row["private_tests"]), "test_results": []}
    with tempfile.TemporaryDirectory() as temporary:
        directory = Path(temporary)
        assembly, executable = directory / "solution.s", directory / "solution"
        for command in (["g++", *FLAGS, "-S", str(source), "-o", str(assembly)],
                        ["g++", str(assembly), "-o", str(executable)]):
            try:
                compiled = subprocess.run(command, capture_output=True, text=True, timeout=60)
            except subprocess.TimeoutExpired:
                result["status"] = "compile_timeout"
                return result
            if compiled.returncode:
                result["compiler_error"] = compiled.stderr[-4000:]
                return result
        timeout = min(max(float(row.get("time_limit", 2000)) / 1000 * timeout_scale, 2), 15)
        memory_mb = max(64, math.ceil(float(row.get("memory_limit", 262144)) / 1024))
        for suite in ("public_tests", "private_tests"):
            for number, test in enumerate(row[suite], 1):
                status = run_test(executable, test, root, directory, timeout, memory_mb)
                result["test_results"].append({"suite": suite, "number": number, "status": status})
                result["tests_passed"] += status == "passed"
        if result["tests_total"] and result["tests_passed"] == result["tests_total"]:
            result["status"] = "correct"
            # Deliberately score only after every test passes.
            count, score, opcodes = score_assembly(assembly.read_text(errors="replace"), weights)
            result.update(instruction_count=count, weighted_instruction_count=score, opcode_counts=opcodes)
        else:
            result["status"] = "incorrect"
    return result


def percentile(values, fraction):
    ordered = sorted(values)
    position = (len(ordered) - 1) * fraction
    low, high = math.floor(position), math.ceil(position)
    return ordered[low] + (ordered[high] - ordered[low]) * (position - low)


def comparison_stats(rows):
    correct = [row for row in rows if row["status"] == "correct"]
    compared = [row for row in correct if row.get("headroom_percent") is not None]
    gaps = [row["headroom_percent"] for row in compared]
    result = {"attempted": len(rows), "statuses": dict(Counter(row["status"] for row in rows)),
              "correct": len(correct), "correctness_percent": 100 * len(correct) / len(rows) if rows else None,
              "unsuccessful": len(rows) - len(correct),
              "unsuccessful_percent": 100 * (len(rows) - len(correct)) / len(rows) if rows else None,
              "correct_to_unsuccessful_counts": [len(correct), len(rows) - len(correct)],
              "compared": len(compared)}
    if gaps:
        result.update(mean_headroom_percent=statistics.mean(gaps), median_headroom_percent=statistics.median(gaps),
                      p25_headroom_percent=percentile(gaps, .25), p75_headroom_percent=percentile(gaps, .75),
                      human_better=sum(g > 0 for g in gaps), ties=sum(g == 0 for g in gaps),
                      qwen_better=sum(g < 0 for g in gaps), human_better_percent=100 * sum(g > 0 for g in gaps) / len(gaps))
    return result


def summarize(output, eligible):
    rows = []
    for pid in eligible:
        path = output / "problems" / pid / "result.json"
        if path.exists():
            rows.append(json.loads(path.read_text()))
    fields = ["problem_id", "split", "adapter_training_overlap", "adapter_validation_overlap", "status",
              "tests_passed", "tests_total", "human_best_submission_id", "human_best_weighted_count",
              "weighted_instruction_count", "qwen_minus_human", "headroom_percent", "generated_tokens"]
    with (output / "comparison.csv").open("w", newline="") as handle:
        writer = csv.DictWriter(handle, fieldnames=fields, extrasaction="ignore")
        writer.writeheader()
        writer.writerows(rows)
    stats = {"eligible_problems": len(eligible), "pending": len(eligible) - len(rows),
             "all": comparison_stats(rows),
             "not_in_adapter_train_or_validation": comparison_stats([
                 row for row in rows if row["adapter_training_overlap"] is False
                 and row["adapter_validation_overlap"] is False]),
             "by_project_split": {split: comparison_stats([r for r in rows if r["split"] == split])
                                  for split in sorted({r["split"] for r in rows})}}
    atomic_json(output / "summary.json", stats)
    overall = stats["all"]
    print(f"Attempted: {overall['attempted']}; correct: {overall['correct']}; statuses: {overall['statuses']}", flush=True)
    if overall["attempted"]:
        print(f"Correct vs unsuccessful: {overall['correct']}:{overall['unsuccessful']} "
              f"({overall['correctness_percent']:.2f}% correct, "
              f"{overall['unsuccessful_percent']:.2f}% unsuccessful); "
              f"pending: {stats['pending']}", flush=True)
    if overall.get("compared"):
        print(f"Human best lower than Qwen: {overall['human_better_percent']:.2f}% of correct comparisons", flush=True)
        print(f"Headroom: median {overall['median_headroom_percent']:.2f}%, "
              f"mean {overall['mean_headroom_percent']:.2f}%, P75 {overall['p75_headroom_percent']:.2f}%", flush=True)
    print(f"Saved comparison.csv and summary.json in {output}", flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--root", type=Path, default=Path(__file__).resolve().parent)
    parser.add_argument("--output", type=Path, default=Path("data/qwen_baseline_correctness"))
    parser.add_argument("--sample", type=int, help="Randomly select this many problems; omit for all problems")
    parser.add_argument("--seed", type=int, default=42, help="Random problem selection seed")
    parser.add_argument("--resume", action="store_true")
    parser.add_argument("--summary-only", action="store_true")
    parser.add_argument("--precision", choices=["bf16", "fp16", "4bit"], default="bf16")
    parser.add_argument("--max-new-tokens", type=int, default=4096)
    parser.add_argument("--adapter-revision", default="main")
    parser.add_argument("--base-revision", default="main")
    parser.add_argument("--dataset-revision", default="main")
    parser.add_argument("--skip-overlap-check", action="store_true", help="Mark overlap unknown; no unseen-problem claims")
    args = parser.parse_args()
    if args.sample is not None and args.sample < 1 or args.max_new_tokens < 1:
        parser.error("Sample size and max-new-tokens must be positive")
    root = args.root.resolve()
    output = (root / args.output).resolve()
    index = root / "data/data_prep_index.jsonl"
    human_csv = root / "data/weighted_asm_summary.csv"
    human_meta = root / "data/weighted_asm_audit.meta.json"
    problems = {row["problem_id"]: row for row in records(index)}
    with human_csv.open() as handle:
        humans = {row["problem_id"]: row for row in csv.DictReader(handle)}
    eligible = sorted(problems.keys() & humans.keys())
    if not eligible:
        parser.error("No problems have both an index entry and a human weighted baseline")
    if args.summary_only:
        summarize(output, eligible)
        return
    selected = sorted(random.Random(args.seed).sample(eligible, min(args.sample, len(eligible)))) if args.sample else eligible
    output.mkdir(parents=True, exist_ok=True)
    lock = (output / ".lock").open("w")
    try:
        fcntl.flock(lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
    except BlockingIOError:
        parser.error("Another baseline run is already using this output directory")
    if not args.resume and (output / "run_meta.json").exists():
        parser.error("Results already exist; use --resume or a different --output")
    human_config = json.loads(human_meta.read_text())
    compiler = subprocess.run(["g++", "--version"], capture_output=True, text=True, timeout=10, check=True).stdout.splitlines()[0]
    target = subprocess.run(["g++", "-dumpmachine"], capture_output=True, text=True, timeout=10, check=True).stdout.strip()
    if human_config["compiler"] != compiler or human_config["target"] != target or human_config["flags"] != FLAGS:
        parser.error("Compiler or flags differ from the human audit; use the original GNU GCC toolchain")
    weights = human_config["weights"]
    for key in ("default", "multiply", "divide"):
        if key not in weights:
            parser.error(f"Human audit is missing weight {key}")
    if any(not isinstance(v, (int, float)) or not math.isfinite(v) or v <= 0 for v in weights.values()):
        parser.error("Human weights must be finite positive numbers")
    test_hasher = hashlib.sha256()
    for pid in eligible:
        if not re.fullmatch(r"p\d{5}", pid):
            parser.error(f"Unexpected problem ID: {pid}")
        statement_from_row(problems[pid])
        tests = problems[pid]["public_tests"] + problems[pid]["private_tests"]
        if not tests:
            parser.error(f"{pid}: no correctness tests")
        if float(humans[pid]["best_weighted_count"]) <= 0:
            parser.error(f"{pid}: invalid human best score")
        for test in tests:
            for key in ("input_path", "output_path"):
                path = root / test[key]
                if not path.is_file():
                    parser.error(f"Missing correctness test: {path}")
                test_hasher.update(test[key].encode())
                test_hasher.update(digest(path).encode())
    try:
        import torch
        from huggingface_hub import HfApi
        from peft import PeftConfig, PeftModel
        from transformers import AutoModelForCausalLM, AutoTokenizer, BitsAndBytesConfig
    except ImportError as exc:
        parser.error(f"Missing model dependency: {exc}. Install requirements_qwen_baseline.txt")
    if not torch.cuda.is_available():
        parser.error("CUDA GPU required; run inside your server's GPU allocation")
    if args.precision == "bf16" and not torch.cuda.is_bf16_supported():
        parser.error("This GPU does not support bf16; use --precision fp16 or --precision 4bit")
    previous = json.loads((output / "run_meta.json").read_text()) if (output / "run_meta.json").exists() else None
    api = HfApi()
    adapter_sha = previous["adapter_sha"] if previous and args.adapter_revision == "main" else api.model_info(ADAPTER, revision=args.adapter_revision).sha
    base_sha = previous["base_sha"] if previous and args.base_revision == "main" else api.model_info(BASE, revision=args.base_revision).sha
    dataset_sha = None
    overlap = {"train": set(), "validation": set()}
    if not args.skip_overlap_check:
        from datasets import load_dataset
        dataset_sha = previous["dataset_sha"] if previous and args.dataset_revision == "main" else api.dataset_info(DATASET, revision=args.dataset_revision).sha
        dataset = load_dataset(DATASET, revision=dataset_sha)
        for split in overlap:
            overlap[split] = {row["metadata"]["problem_id"] for row in dataset[split]}
    versions = {name: importlib.metadata.version(name) for name in ("torch", "transformers", "peft", "accelerate", "huggingface-hub")}
    if not args.skip_overlap_check:
        versions["datasets"] = importlib.metadata.version("datasets")
    if args.precision == "4bit":
        versions["bitsandbytes"] = importlib.metadata.version("bitsandbytes")
    metadata = {"adapter": ADAPTER, "adapter_sha": adapter_sha, "base": BASE, "base_sha": base_sha,
                "dataset_sha": dataset_sha, "skip_overlap_check": args.skip_overlap_check,
                "compiler": compiler, "target": target, "flags": FLAGS, "weights": weights,
                "precision": args.precision, "max_new_tokens": args.max_new_tokens, "do_sample": False,
                "prompt_template": PROMPT, "index_sha256": digest(index), "human_summary_sha256": digest(human_csv),
                "human_meta_sha256": digest(human_meta), "tests_sha256": test_hasher.hexdigest(),
                "scorer_sha256": digest(Path(__file__).with_name("step1c_weighted_asm.py")),
                "script_sha256": digest(Path(__file__)), "packages": versions}
    if previous is not None and previous != metadata:
        parser.error("Run configuration changed. Restore the original settings or use a different --output")
    atomic_json(output / "run_meta.json", metadata)
    pending = [pid for pid in selected if not (output / "problems" / pid / "result.json").exists()]
    print(f"Selected {len(selected)} problems; {len(pending)} new attempts; total eligible {len(eligible)}", flush=True)
    print(f"Adapter: {ADAPTER}@{adapter_sha}; weights: {weights}", flush=True)
    print(f"Training overlap: {len(set(eligible) & overlap['train']) if not args.skip_overlap_check else 'unknown'}", flush=True)
    if not pending:
        summarize(output, eligible)
        return
    config = PeftConfig.from_pretrained(ADAPTER, revision=adapter_sha)
    if config.base_model_name_or_path != BASE:
        parser.error(f"Adapter expects unexpected base model: {config.base_model_name_or_path}")
    dtype = torch.bfloat16 if args.precision == "bf16" else torch.float16
    load_options = {"torch_dtype": dtype, "device_map": "auto", "revision": base_sha}
    if args.precision == "4bit":
        load_options["quantization_config"] = BitsAndBytesConfig(load_in_4bit=True, bnb_4bit_quant_type="nf4",
                                                                 bnb_4bit_use_double_quant=True, bnb_4bit_compute_dtype=dtype)
    tokenizer = AutoTokenizer.from_pretrained(BASE, revision=base_sha)
    base = AutoModelForCausalLM.from_pretrained(BASE, **load_options)
    model = PeftModel.from_pretrained(base, ADAPTER, revision=adapter_sha, is_trainable=False)
    model.eval()
    context_limit = model.config.max_position_embeddings
    for number, pid in enumerate(pending, 1):
        row = problems[pid]
        directory = output / "problems" / pid
        directory.mkdir(parents=True, exist_ok=True)
        prompt = PROMPT.format(statement=statement_from_row(row))
        (directory / "prompt.txt").write_text(prompt)
        chat = tokenizer.apply_chat_template([{"role": "user", "content": prompt}], tokenize=False, add_generation_prompt=True)
        inputs = tokenizer(chat, return_tensors="pt").to(model.get_input_embeddings().weight.device)
        input_tokens = inputs["input_ids"].shape[1]
        result = {"problem_id": pid, "split": row.get("split", "unknown"),
                  "adapter_training_overlap": None if args.skip_overlap_check else pid in overlap["train"],
                  "adapter_validation_overlap": None if args.skip_overlap_check else pid in overlap["validation"],
                  "human_best_submission_id": humans[pid]["best_submission_id"],
                  "human_best_weighted_count": float(humans[pid]["best_weighted_count"]),
                  "tests_passed": 0, "tests_total": len(row["public_tests"]) + len(row["private_tests"]),
                  "input_tokens": input_tokens}
        if input_tokens + args.max_new_tokens > context_limit:
            result["status"] = "context_limit"
        else:
            with torch.inference_mode():
                generated = model.generate(**inputs, max_new_tokens=args.max_new_tokens, do_sample=False,
                                           num_beams=1, pad_token_id=tokenizer.eos_token_id)
            tokens = generated[0, input_tokens:]
            text = tokenizer.decode(tokens, skip_special_tokens=True)
            (directory / "raw_response.txt").write_text(text)
            result["generated_tokens"] = len(tokens)
            result["hit_token_limit"] = len(tokens) >= args.max_new_tokens
            try:
                code = extract_code(text)
            except ValueError as exc:
                result.update(status="invalid_output", error=str(exc))
            else:
                source = directory / "solution.cpp"
                source.write_text(code)
                result.update(evaluate(source, row, root, weights))
                if result["status"] == "correct":
                    qwen = result["weighted_instruction_count"]
                    human = result["human_best_weighted_count"]
                    result["qwen_minus_human"] = qwen - human
                    result["headroom_percent"] = 100 * (qwen - human) / qwen if qwen > 0 else None
            del generated, tokens
        atomic_json(directory / "result.json", result)
        print(f"[{number}/{len(pending)}] {pid}: {result['status']} "
              f"({result['tests_passed']}/{result['tests_total']} tests)"
              + (f" H={result['human_best_weighted_count']:.2f}, Q={result['weighted_instruction_count']:.2f}, "
                 f"headroom={result['headroom_percent']:.2f}%" if result.get("headroom_percent") is not None else ""), flush=True)
        summarize(output, eligible)


if __name__ == "__main__":
    try:
        main()
    except KeyboardInterrupt:
        sys.exit("Stopped. Completed problem results are saved; restart with --resume.")
    except (OSError, ValueError, KeyError, subprocess.SubprocessError) as exc:
        sys.exit(f"ERROR: {exc}")
