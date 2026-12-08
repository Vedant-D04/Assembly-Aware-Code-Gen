#!/usr/bin/env python3
"""One GPU-generated Qwen1.5B solution per problem; original dataset samples only."""

import argparse
import copy
import csv
import fcntl
import importlib.metadata
import json
import math
import platform
import random
import re
import statistics
import subprocess
import sys
import time
from collections import Counter
from pathlib import Path

from step1c_weighted_asm import FLAGS, records
from step2_qwen14b_baseline import atomic_json, digest, evaluate, extract_code, statement_from_row


MODEL = "Qwen/Qwen2.5-Coder-1.5B-Instruct"
STANDARD = """Solve the following programming problem in C++17.

Your solution must be correct for all valid inputs.
Follow the input and output formats exactly and handle all stated constraints.

Return only the complete C++17 source code.

Problem:
{statement}
"""
ASSEMBLY_AWARE = """Solve the following programming problem in C++17.

Your solution must be correct for all valid inputs.
Follow the input and output formats exactly and handle all stated constraints.
Among correct solutions, aim to minimise the static assembly instruction count
after compilation with g++ -std=c++17 -O3 -fno-asynchronous-unwind-tables.
The weighted cost is 1 for ordinary instructions, 3 for multiplication, and 10
for division. Preserve efficient algorithms and competitive execution time.
Avoid unnecessary branches, allocations, copies and function calls.

Return only the complete C++17 source code.

Problem:
{statement}
"""
PROMPTS = {"standard": STANDARD, "assembly-aware": ASSEMBLY_AWARE}


def original_only(row):
    tests = row.get("public_tests", [])
    if not tests:
        raise ValueError(f"{row['problem_id']}: no original sample")
    first = tests[0]
    if Path(first["input_path"]).name != "input.txt" or Path(first["output_path"]).name != "output.txt":
        raise ValueError(f"{row['problem_id']}: first test is not the expected original input.txt/output.txt")
    return {**row, "public_tests": [dict(first)], "private_tests": []}


def prepare(root, split):
    root = root.resolve()
    index = root / "data/data_prep_index.jsonl"
    all_rows = {}
    for row in records(index):
        pid = row["problem_id"]
        if not re.fullmatch(r"p\d{5}", pid) or pid in all_rows:
            raise ValueError(f"Invalid or duplicate problem ID: {pid}")
        all_rows[pid] = row
    with (root / "data/weighted_asm_summary.csv").open(newline="") as handle:
        humans = {}
        for row in csv.DictReader(handle):
            pid = row["problem_id"]
            if pid in humans:
                raise ValueError(f"Duplicate weighted human reference: {pid}")
            humans[pid] = row
    meta = json.loads((root / "data/weighted_asm_audit.meta.json").read_text())
    weights = meta["weights"]
    if any(k not in weights for k in ("default", "multiply", "divide")) or any(
            not isinstance(v, (int, float)) or not math.isfinite(v) or v <= 0 for v in weights.values()):
        raise ValueError("Weights must be positive finite numbers including default/multiply/divide")
    rows = {}
    fingerprints = {}
    for pid in sorted(all_rows.keys() & humans.keys()):
        row = original_only(all_rows[pid])
        if split != "all" and row.get("split") != split:
            continue
        sid = humans[pid]["best_submission_id"]
        if not re.fullmatch(r"s\d+", sid):
            raise ValueError(f"Invalid submission ID: {sid}")
        source = root / "Project_CodeNet/data" / pid / "C++" / (sid + ".cpp")
        test = row["public_tests"][0]
        paths = {"input": root / test["input_path"], "expected": root / test["output_path"], "human": source}
        for path in paths.values():
            path.resolve().relative_to(root)
            if not path.is_file():
                raise FileNotFoundError(path)
        if not statement_from_row(row).strip():
            raise ValueError(f"Missing statement for {pid}")
        rows[pid] = row
        fingerprints[pid] = {key: digest(path) for key, path in paths.items()}
    if not rows:
        raise ValueError("No eligible problems; check split and dataset extraction")
    return rows, humans, weights, fingerprints


def statistics_for(rows):
    passing = [r for r in rows if r["status"] == "sample_pass"]
    gaps = [r["headroom_percent"] for r in passing if r.get("headroom_percent") is not None]
    return {"attempted": len(rows), "statuses": dict(Counter(r["status"] for r in rows)),
            "sample_passed": len(passing), "sample_pass_percent": 100 * len(passing) / len(rows) if rows else None,
            "compared_with_sample_passing_human": len(gaps),
            "median_weighted_headroom_percent": statistics.median(gaps) if gaps else None}


def summarize(output, eligible, selected):
    rows = []
    for pid in eligible:
        path = output / "problems" / pid / "result.json"
        if path.is_file():
            rows.append(json.loads(path.read_text()))
    done = {r["problem_id"] for r in rows}
    report = {"model": MODEL, "test_scope": "original_sample_only_not_full_correctness",
              "eligible_problems": len(eligible), "pending_full_cohort": len(eligible) - len(rows),
              "selected_this_invocation": len(selected),
              "pending_this_invocation": sum(pid not in done for pid in selected),
              "all": statistics_for(rows),
              "by_split": {s: statistics_for([r for r in rows if r["split"] == s]) for s in sorted({r["split"] for r in rows})}}
    atomic_json(output / "summary.json", report)
    fields = ["problem_id", "split", "status", "tests_passed", "tests_total", "generated_tokens",
              "generation_seconds", "hit_token_limit", "human_best_submission_id", "human_reference_status",
              "human_best_weighted_count", "weighted_instruction_count", "headroom_percent"]
    with (output / "comparison.csv").open("w", newline="") as handle:
        writer = csv.DictWriter(handle, fieldnames=fields, extrasaction="ignore")
        writer.writeheader()
        writer.writerows(rows)
    print(f"Sample-passing: {report['all']['sample_passed']}/{len(rows)}; statuses: {report['all']['statuses']}; "
          f"pending in this selection: {report['pending_this_invocation']}", flush=True)
    return report


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--root", type=Path, default=Path(__file__).resolve().parent)
    parser.add_argument("--prompt-mode", choices=sorted(PROMPTS), default="standard")
    parser.add_argument("--split", choices=["all", "train", "eval"], default="all")
    parser.add_argument("--sample", type=int)
    parser.add_argument("--seed", type=int, default=42)
    parser.add_argument("--max-new-tokens", type=int, default=4096)
    parser.add_argument("--precision", choices=["bf16", "fp16"], default="bf16")
    parser.add_argument("--revision", default="main")
    parser.add_argument("--output", type=Path)
    parser.add_argument("--resume", action="store_true")
    parser.add_argument("--preflight", action="store_true", help="Check files/toolchain without importing torch or downloading a model")
    parser.add_argument("--summary-only", action="store_true")
    args = parser.parse_args()
    if sys.platform != "linux":
        parser.error("Run on the NYU Linux compute node")
    if args.sample is not None and args.sample < 1 or args.max_new_tokens < 1:
        parser.error("Sample size and token budget must be positive")
    root = args.root.resolve()
    rows, humans, weights, fingerprints = prepare(root, args.split)
    eligible = sorted(rows)
    if args.sample is not None and args.sample > len(eligible):
        parser.error(f"Only {len(eligible)} eligible problems")
    selected = sorted(random.Random(args.seed).sample(eligible, args.sample)) if args.sample else eligible
    compiler = subprocess.run(["g++", "--version"], capture_output=True, text=True, check=True, timeout=10).stdout.splitlines()[0]
    target = subprocess.run(["g++", "-dumpmachine"], capture_output=True, text=True, check=True, timeout=10).stdout.strip()
    if not target.startswith("x86_64-") or "clang" in compiler.lower():
        parser.error("Use GNU GCC targeting x86_64 for this assembly scoring protocol")
    if args.prompt_mode == "assembly-aware" and weights != {"default": 1, "multiply": 3, "divide": 10}:
        parser.error("Assembly-aware prompt assumes exactly the recorded 1/3/10 weighting scheme")
    print(f"Model: {MODEL}; prompt: {args.prompt_mode}; split: {args.split}", flush=True)
    print(f"Selected {len(selected)} of {len(eligible)} problems: {', '.join(selected[:10])}" + (" ..." if len(selected) > 10 else ""), flush=True)
    print(f"Exactly one ORIGINAL sample per problem; generated tests excluded. Compiler: {compiler}", flush=True)
    if args.preflight:
        print("Preflight passed. No GPU requested and no model downloaded.")
        return
    output = (root / args.output).resolve() if args.output else root / f"data/qwen15b_{args.prompt_mode.replace('-', '_')}"
    if output == root or baseline_overlaps(output, root):
        parser.error("Use a dedicated new output directory, not an existing historical baseline")
    output.mkdir(parents=True, exist_ok=True)
    with (output / ".lock").open("w") as lock:
        try:
            fcntl.flock(lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
        except BlockingIOError:
            parser.error("Another process is writing to this output directory")
        if args.summary_only:
            summarize(output, eligible, selected)
            return
        meta_path = output / "run_meta.json"
        previous = json.loads(meta_path.read_text()) if meta_path.exists() else None
        if previous and not args.resume:
            parser.error("Output already has a run; use --resume or a different --output")
        if not previous and any((output / "problems").glob("*/result.json")):
            parser.error("Results exist without run metadata; use a separate output")

        import torch
        from huggingface_hub import HfApi
        from transformers import AutoModelForCausalLM, AutoTokenizer

        if not torch.cuda.is_available():
            parser.error("Generation requires a GPU allocation and singularity --nv; run --preflight on CPUs")
        if args.precision == "bf16" and not torch.cuda.is_bf16_supported():
            parser.error("GPU lacks bf16 support; use --precision fp16 in a separate run")
        if args.revision == "main" and previous:
            revision = previous["base_sha"]
        else:
            revision = HfApi().model_info(MODEL, revision=args.revision).sha
        versions = {name: importlib.metadata.version(name) for name in ("torch", "transformers", "accelerate", "huggingface-hub")}
        metadata = {"base": MODEL, "base_sha": revision, "adapter": None, "precision": args.precision,
                    "prompt_mode": args.prompt_mode, "prompt_template": PROMPTS[args.prompt_mode],
                    "split_filter": args.split, "eligible_problems": eligible, "seed": args.seed,
                    "max_new_tokens": args.max_new_tokens, "do_sample": False,
                    "compiler": compiler, "target": target, "flags": FLAGS, "weights": weights,
                    "index_sha256": digest(root / "data/data_prep_index.jsonl"),
                    "human_summary_sha256": digest(root / "data/weighted_asm_summary.csv"),
                    "native_and_human_sha256": fingerprints,
                    "script_sha256": digest(Path(__file__)), "helper_sha256": digest(Path(__file__).with_name("step2_qwen14b_baseline.py")),
                    "scorer_sha256": digest(Path(__file__).with_name("step1c_weighted_asm.py")),
                    "test_scope": "original_sample_only_not_full_correctness", "packages": versions}
        if previous is not None and previous != metadata:
            parser.error("Configuration, inputs or software changed; use a separate output rather than mixing results")
        atomic_json(meta_path, metadata)
        # Separate derivative index makes the exclusion of generated tests explicit.
        with (output / "native_index.jsonl").open("w") as handle:
            for pid in eligible:
                handle.write(json.dumps(rows[pid]) + "\n")
        atomic_json(output / "latest_selection.json", {"selected": selected, "sample": args.sample,
                    "host": platform.node(), "gpu": torch.cuda.get_device_name(0), "time_unix": time.time()})
        pending = [pid for pid in selected if not (output / "problems" / pid / "result.json").exists()]
        if not pending:
            summarize(output, eligible, selected)
            return
        print(f"Loading {MODEL}@{revision} on {torch.cuda.get_device_name(0)}; new attempts: {len(pending)}", flush=True)
        torch.manual_seed(args.seed)
        tokenizer = AutoTokenizer.from_pretrained(MODEL, revision=revision)
        model = AutoModelForCausalLM.from_pretrained(MODEL, revision=revision, use_safetensors=True,
                    dtype=torch.bfloat16 if args.precision == "bf16" else torch.float16, device_map={"": 0})
        model.eval()
        generation = copy.deepcopy(model.generation_config)
        generation.do_sample = False
        generation.num_beams = 1
        generation.temperature = None
        generation.top_p = None
        generation.top_k = None
        generation.pad_token_id = tokenizer.eos_token_id
        for number, pid in enumerate(pending, 1):
            row = rows[pid]
            directory = output / "problems" / pid
            directory.mkdir(parents=True, exist_ok=True)
            prompt = PROMPTS[args.prompt_mode].format(statement=statement_from_row(row))
            (directory / "prompt.txt").write_text(prompt)
            sid = humans[pid]["best_submission_id"]
            human_source = root / "Project_CodeNet/data" / pid / "C++" / (sid + ".cpp")
            human = evaluate(human_source, row, root, weights)
            human["test_scope"] = "original_sample_only_not_full_correctness"
            if human["status"] == "correct":
                human["status"] = "sample_pass"
            atomic_json(directory / "human_reference.json", human)
            result = {"problem_id": pid, "split": row.get("split", "unknown"),
                      "human_best_submission_id": sid, "human_reference_status": human["status"],
                      "human_reference_definition": "selected from minimum-count Jackal audit, rescored on current compiler; not fastest human",
                      "human_best_weighted_count": human.get("weighted_instruction_count"),
                      "historical_jackal_human_count": float(humans[pid]["best_weighted_count"]),
                      "test_scope": "original_sample_only_not_full_correctness", "tests_total": 1, "tests_passed": 0,
                      "gpu": torch.cuda.get_device_name(0), "host": platform.node()}
            chat = tokenizer.apply_chat_template([{"role": "user", "content": prompt}], tokenize=False, add_generation_prompt=True)
            inputs = tokenizer(chat, return_tensors="pt").to("cuda:0")
            input_tokens = inputs["input_ids"].shape[1]
            result["input_tokens"] = input_tokens
            if input_tokens + args.max_new_tokens > model.config.max_position_embeddings:
                result["status"] = "context_limit"
            else:
                try:
                    torch.cuda.synchronize()
                    started = time.perf_counter()
                    with torch.inference_mode():
                        generated = model.generate(**inputs, generation_config=generation, max_new_tokens=args.max_new_tokens)
                    torch.cuda.synchronize()
                    result["generation_seconds"] = time.perf_counter() - started
                    tokens = generated[0, input_tokens:]
                    text = tokenizer.decode(tokens, skip_special_tokens=True)
                    result.update(generated_tokens=len(tokens), hit_token_limit=len(tokens) >= args.max_new_tokens)
                    (directory / "raw_response.txt").write_text(text)
                    try:
                        code = extract_code(text)
                    except ValueError as exc:
                        result.update(status="invalid_output", error=str(exc))
                    else:
                        source = directory / "solution.cpp"
                        source.write_text(code)
                        result.update(evaluate(source, row, root, weights))
                        if result["status"] == "correct":
                            result["status"] = "sample_pass"
                            q = result["weighted_instruction_count"]
                            h = human.get("weighted_instruction_count")
                            result["headroom_percent"] = 100 * (q - h) / q if h is not None and q > 0 else None
                    del generated, tokens
                except torch.cuda.OutOfMemoryError:
                    # OOM attempts are retained, not silently retried as a new sample.
                    result["status"] = "generation_oom"
                    torch.cuda.empty_cache()
            atomic_json(directory / "result.json", result)
            print(f"[{number}/{len(pending)}] {pid}: {result['status']} ({result['tests_passed']}/1 original sample)"
                  + (f"; H={result['human_best_weighted_count']}, Q={result['weighted_instruction_count']}" if result.get("weighted_instruction_count") is not None else ""), flush=True)
            summarize(output, eligible, selected)
        print(f"Finished. Saved: {output / 'summary.json'}", flush=True)
        print("Compiled-program runtime must be measured in a separate CPU-only job, without a loaded GPU model.")


def baseline_overlaps(output, root):
    protected = [root / "data" / name for name in ("qwen14b_baseline", "qwen_baseline", "qwen14b_repairs", "native_tradeoff_all", "qwen32b_baseline", "nemotron14b_baseline")]
    return any(output == p or output in p.parents or p in output.parents for p in protected)


if __name__ == "__main__":
    try:
        main()
    except KeyboardInterrupt:
        sys.exit("Stopped. Committed problem results are saved; restart the same configuration with --resume.")
    except (OSError, ValueError, KeyError, subprocess.SubprocessError) as exc:
        sys.exit(f"ERROR: {exc}")
