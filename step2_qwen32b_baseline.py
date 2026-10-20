#!/usr/bin/env python3
"""One Qwen2.5-Coder-32B-Instruct attempt per problem across two GPUs.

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

BASE = "Qwen/Qwen2.5-Coder-32B-Instruct"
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


def two_gpu_map(config):
    if config.model_type != "qwen2" or config.num_hidden_layers < 2:
        raise ValueError("Expected a Qwen2 model with at least two layers")
    middle = (config.num_hidden_layers + 1) // 2
    placement = {"model.embed_tokens": 0, "model.rotary_emb": 0,
                 "model.norm": 1, "lm_head": 1}
    placement.update({f"model.layers.{layer}": 0 if layer < middle else 1
                      for layer in range(config.num_hidden_layers)})
    return placement


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--root", type=Path, default=Path(__file__).resolve().parent)
    parser.add_argument("--output", type=Path, default=Path("data/qwen32b_baseline"))
    parser.add_argument("--sample", type=int, help="Randomly select this many problems; omit for all problems")
    parser.add_argument("--seed", type=int, default=42, help="Random problem selection seed")
    parser.add_argument("--resume", action="store_true")
    parser.add_argument("--summary-only", action="store_true")
    parser.add_argument("--precision", choices=["4bit"], default="4bit")
    parser.add_argument("--min-free-gib", type=float, default=12, help="Minimum available memory on each selected GPU")
    parser.add_argument("--max-used-gib", type=float, default=1, help="Refuse a GPU with more than this much occupied memory")
    parser.add_argument("--max-new-tokens", type=int, default=4096)
    parser.add_argument("--base-revision", default="main")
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
        from transformers import AutoConfig, AutoModelForCausalLM, AutoTokenizer, BitsAndBytesConfig
    except ImportError as exc:
        parser.error(f"Missing model dependency: {exc}. Install requirements_qwen14b_baseline.txt")
    if not torch.cuda.is_available():
        parser.error("CUDA GPU required; run inside your server's GPU allocation")
    if torch.cuda.device_count() != 2:
        parser.error("Expose exactly two GPUs, e.g. CUDA_VISIBLE_DEVICES=3,4. This script never uses GPU 7 unless selected.")
    if args.min_free_gib <= 0 or args.max_used_gib < 0:
        parser.error("GPU memory limits must be positive (max-used-gib may be zero)")
    gpu_info = []
    for device in range(2):
        free, total = torch.cuda.mem_get_info(device)
        free_gib, used_gib = free / 1024**3, (total - free) / 1024**3
        name = torch.cuda.get_device_name(device)
        if free_gib < args.min_free_gib or used_gib > args.max_used_gib:
            parser.error(f"Selected cuda:{device} ({name}) has {free_gib:.2f} GiB free, {used_gib:.2f} GiB occupied. Select a free GPU pair.")
        gpu_info.append({"logical_device": device, "name": name, "free_gib_at_start": free_gib, "used_gib_at_start": used_gib})
    previous = json.loads((output / "run_meta.json").read_text()) if (output / "run_meta.json").exists() else None
    api = HfApi()
    base_sha = previous["base_sha"] if previous and args.base_revision == "main" else api.model_info(BASE, revision=args.base_revision).sha
    config = AutoConfig.from_pretrained(BASE, revision=base_sha)
    device_map = two_gpu_map(config)
    versions = {name: importlib.metadata.version(name) for name in ("torch", "transformers", "accelerate", "huggingface-hub")}
    if args.precision == "4bit":
        versions["bitsandbytes"] = importlib.metadata.version("bitsandbytes")
    metadata = {"base": BASE, "base_sha": base_sha, "adapter": None, "device_map": device_map,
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
    print(f"Model: {BASE}@{base_sha}; weights: {weights}", flush=True)
    print(f"Selected GPUs: {gpu_info}; precision: {args.precision}; explicit two-GPU layer split", flush=True)
    if not pending:
        summarize(output, eligible)
        return
    dtype = torch.bfloat16 if args.precision == "bf16" else torch.float16
    load_options = {"dtype": dtype, "device_map": device_map, "revision": base_sha, "use_safetensors": True}
    if args.precision == "4bit":
        load_options["quantization_config"] = BitsAndBytesConfig(load_in_4bit=True, bnb_4bit_quant_type="nf4",
                                                                 bnb_4bit_use_double_quant=True, bnb_4bit_compute_dtype=dtype)
    tokenizer = AutoTokenizer.from_pretrained(BASE, revision=base_sha)
    try:
        model = AutoModelForCausalLM.from_pretrained(BASE, **load_options)
    except torch.cuda.OutOfMemoryError:
        parser.error("GPU memory exhausted loading 32B. Select two GPUs with more available memory.")
    atomic_json(output / "gpu_placement.json", {"visible_devices": os.environ.get("CUDA_VISIBLE_DEVICES"), "gpus": gpu_info, "device_map": device_map})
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
                  "adapter_training_overlap": None, "adapter_validation_overlap": None,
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


