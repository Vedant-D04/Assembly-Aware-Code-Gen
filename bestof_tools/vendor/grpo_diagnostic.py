#!/usr/bin/env python3
"""Sample candidates without training, then evaluate separately on the NYU host."""

import argparse
import copy
import fcntl
import importlib.metadata
import json
import math
import os
import platform
import random
import resource
import signal
import statistics
import subprocess
import sys
import tempfile
import time
from collections import Counter
from pathlib import Path

from grpo_reference_preflight import inputs, load, safe_path, save, sha, SCORER_SHA
from step1c_weighted_asm import FLAGS, score_assembly
from step2_qwen14b_baseline import extract_code, normalize, PROMPT

MODEL = "Qwen/Qwen2.5-Coder-1.5B-Instruct"
REVISION = "2e1fd397ee46e1388853d2af2c993145b0f1098a"


def config_for(args, selected, audit):
    here = Path(__file__).resolve().parent
    return {"model": MODEL, "revision": REVISION, "precision": "bf16", "selected_training_ids": selected,
            "seed": args.seed, "candidates_per_problem": args.candidates,
            "max_new_tokens": args.max_new_tokens, "temperature": 0.8, "top_p": 0.95,
            "top_k": 0, "do_sample": True, "prompt": PROMPT,
            "audit_hashes": {name: sha(audit / name) for name in ["split_manifest.json", "human_references.csv", "original_sample_index.jsonl", "audit_metadata.json"]},
            "scripts": {name: sha(here / name) for name in ["grpo_diagnostic.py", "grpo_reference_preflight.py", "step1c_weighted_asm.py", "step2_qwen14b_baseline.py"]},
            "runtime_allowance": None, "kl_beta": None, "weights_updated": False,
            "explicit_token_penalty": 0}


def candidate_dir(output, pid, number):
    return output / "problems" / pid / f"candidate_{number:02d}"


def generation_summary(output, selected, candidates):
    rows = [load(candidate_dir(output, pid, i) / "generation.json") for pid in selected for i in range(candidates)
            if (candidate_dir(output, pid, i) / "generation.json").is_file()]
    return {"expected": len(selected) * candidates, "recorded": len(rows),
            "remaining": len(selected) * candidates - len(rows),
            "statuses": dict(Counter(r["status"] for r in rows)),
            "generated_tokens": sum(r.get("generated_tokens", 0) for r in rows),
            "weights_updated": False}


def generate(args, root, output, index, selected, config):
    # Imports are deferred so host evaluation needs neither Torch nor Transformers.
    print("Importing GPU libraries (first import can take a while on the shared filesystem)...", flush=True)
    import torch
    from transformers import AutoModelForCausalLM, AutoTokenizer, set_seed
    if not torch.cuda.is_available() or not torch.cuda.is_bf16_supported():
        raise ValueError("BF16 GPU required; submit the GPU batch script")
    pending = [(pid, i) for pid in selected for i in range(args.candidates)
               if not (candidate_dir(output, pid, i) / "generation.json").exists()]
    if not pending:
        save(output / "generation_summary.json", generation_summary(output, selected, args.candidates))
        print("All candidate generations already recorded; nothing to regenerate", flush=True)
        return
    save(output / f"generation_session_{time.time_ns()}.json", {
        "host": platform.node(), "gpu": torch.cuda.get_device_name(0), "python": sys.version,
        "packages": {p: importlib.metadata.version(p) for p in ["torch", "transformers", "accelerate"]}})
    model_id, revision = config["model"], config["revision"]
    print(f"Loading {model_id}@{revision}; {len(pending)} new attempts; no training", flush=True)
    tokenizer = AutoTokenizer.from_pretrained(model_id, revision=revision)
    model = AutoModelForCausalLM.from_pretrained(model_id, revision=revision, use_safetensors=True,
                                               dtype=torch.bfloat16, device_map={"": 0})
    adapter = getattr(args, "adapter", None)
    if adapter is not None:
        from peft import PeftModel
        model = PeftModel.from_pretrained(model, str(adapter), is_trainable=False)
    model.eval()
    generation = copy.deepcopy(model.generation_config)
    generation.do_sample = True
    generation.num_beams = 1
    generation.temperature = config["temperature"]
    generation.top_p = config["top_p"]
    generation.top_k = 0
    generation.pad_token_id = tokenizer.eos_token_id
    for sequence, (pid, number) in enumerate(pending, 1):
        directory = candidate_dir(output, pid, number)
        directory.mkdir(parents=True, exist_ok=True)
        prompt = PROMPT.format(statement=index[pid]["problem_statement"])
        (directory / "prompt.txt").write_text(prompt)
        chat = tokenizer.apply_chat_template([{"role": "user", "content": prompt}], tokenize=False, add_generation_prompt=True)
        encoded = tokenizer(chat, return_tensors="pt").to("cuda:0")
        prompt_length = encoded["input_ids"].shape[1]
        # Stable across restarts and changes in which attempts have completed.
        candidate_seed = int.from_bytes(__import__("hashlib").sha256(f"{args.seed}:{pid}:{number}".encode()).digest()[:4], "big")
        result = {"problem_id": pid, "candidate": number, "seed": candidate_seed,
                  "input_tokens": prompt_length, "status": "context_limit", "generated_tokens": 0}
        if prompt_length + args.max_new_tokens <= model.config.max_position_embeddings:
            set_seed(candidate_seed)
            try:
                torch.cuda.synchronize()
                started = time.perf_counter()
                with torch.inference_mode():
                    sequence_tokens = model.generate(**encoded, generation_config=generation, max_new_tokens=args.max_new_tokens)
                torch.cuda.synchronize()
                result["generation_seconds"] = time.perf_counter() - started
                tokens = sequence_tokens[0, prompt_length:]
                text = tokenizer.decode(tokens, skip_special_tokens=True)
                raw = directory / "raw_response.txt"
                raw.write_text(text)
                result.update(generated_tokens=len(tokens), hit_token_limit=len(tokens) >= args.max_new_tokens,
                              raw_response_sha256=sha(raw))
                try:
                    code = extract_code(text)
                except ValueError as exc:
                    result.update(status="invalid_output", error=str(exc))
                else:
                    source = directory / "solution.cpp"
                    source.write_text(code)
                    result.update(status="generated", source_sha256=sha(source))
                del sequence_tokens, tokens
            except torch.cuda.OutOfMemoryError as exc:
                result.update(status="generation_oom", error=str(exc)[:1000])
                torch.cuda.empty_cache()
        save(directory / "generation.json", result)
        summary = generation_summary(output, selected, args.candidates)
        save(output / "generation_summary.json", summary)
        print(f"[{sequence}/{len(pending)}] {pid}/{number}: {result['status']}; tokens={result['generated_tokens']}; remaining={summary['remaining']}", flush=True)


def compact_compiler_error(stderr, limit=4000):
    """Keep actual errors and selected source context ahead of long template notes."""
    if len(stderr) <= limit:
        return stderr
    lines = stderr.splitlines()
    errors = [i for i, line in enumerate(lines) if ": error:" in line or ": fatal error:" in line]
    if not errors:
        return stderr[:limit]
    context = [i for i, line in enumerate(lines) if "required from here" in line
               or "did you forget to" in line]
    nearby = [j for i in errors[:4] for j in (i - 1, i + 1, i + 2) if 0 <= j < len(lines)]
    chosen = dict.fromkeys(errors[:4] + context[:6] + nearby)
    return "\n".join(lines[i] for i in chosen)[:limit]


def compile_source(source, work, name, weights):
    assembly, binary = work / (name + ".s"), work / name
    for command in [["g++", *FLAGS, "-S", str(source), "-o", str(assembly)], ["g++", str(assembly), "-o", str(binary)]]:
        try:
            proc = subprocess.run(command, capture_output=True, text=True, timeout=60)
        except subprocess.TimeoutExpired:
            return None, {"status": "compile_timeout"}
        if proc.returncode:
            return None, {"status": "compile_error", "compiler_error": compact_compiler_error(proc.stderr)}
    count, weighted, _ = score_assembly(assembly.read_text(), weights)
    if count <= 0 or not math.isfinite(weighted) or weighted <= 0:
        raise ValueError("Invalid assembly score; evaluator needs investigation")
    return binary, {"status": "compiled", "instruction_count": count, "weighted_instruction_count": weighted}


def run_once(binary, native, root, work, timeout, memory_mb):
    def limits():
        resource.setrlimit(resource.RLIMIT_CPU, (math.ceil(timeout), math.ceil(timeout) + 1))
        resource.setrlimit(resource.RLIMIT_AS, (memory_mb * 1024**2,) * 2)
        resource.setrlimit(resource.RLIMIT_FSIZE, (2_000_000, 2_000_000))
        resource.setrlimit(resource.RLIMIT_CORE, (0, 0))
    actual = work / "stdout.txt"
    with safe_path(root, native["input_path"]).open("rb") as stdin, actual.open("wb") as stdout:
        before = resource.getrusage(resource.RUSAGE_CHILDREN)
        started = time.perf_counter_ns()
        proc = subprocess.Popen([str(binary)], stdin=stdin, stdout=stdout, stderr=subprocess.PIPE,
                                cwd=work, preexec_fn=limits, start_new_session=True)
        try:
            _, error_bytes = proc.communicate(timeout=timeout)
        except subprocess.TimeoutExpired:
            os.killpg(proc.pid, signal.SIGKILL)
            proc.communicate()
            return {"status": "timeout"}
        elapsed = (time.perf_counter_ns() - started) / 1e6
        after = resource.getrusage(resource.RUSAGE_CHILDREN)
    if proc.returncode:
        return {"status": "runtime_error", "exit_code": proc.returncode,
                "error": error_bytes.decode(errors="replace")[-1000:]}
    expected = safe_path(root, native["output_path"]).read_text(errors="replace")
    if normalize(actual.read_text(errors="replace")) != normalize(expected):
        return {"status": "sample_fail", "actual_excerpt": actual.read_text(errors="replace")[:1000], "expected_excerpt": expected[:1000]}
    cpu = 1000 * ((after.ru_utime - before.ru_utime) + (after.ru_stime - before.ru_stime))
    return {"status": "sample_pass", "wall_ms": elapsed, "child_cpu_ms": cpu}


def paired_stats(pairs, seed):
    diffs = [r["human"]["wall_ms"] - r["candidate"]["wall_ms"] for r in pairs]
    rng = random.Random(seed)
    boot = sorted(statistics.median(rng.choices(diffs, k=len(diffs))) for _ in range(1000))
    h = statistics.median(r["human"]["wall_ms"] for r in pairs)
    c = statistics.median(r["candidate"]["wall_ms"] for r in pairs)
    return {"human_median_wall_ms": h, "candidate_median_wall_ms": c,
            "candidate_over_human_time_ratio": c / h,
            "median_human_minus_candidate_ms": statistics.median(diffs),
            "paired_bootstrap_95_interval_ms": [boot[24], boot[974]],
            "timing_scope": "within_run_original_sample_end_to_end_not_algorithm_only"}


def eval_summary(rows, selected, expected):
    passed = [r for r in rows if r["status"] == "sample_pass"]
    groups = []
    for pid in selected:
        group = [r for r in rows if r["problem_id"] == pid]
        scores = [r["instruction_only_diagnostic_score"] for r in group if "instruction_only_diagnostic_score" in r]
        groups.append({"problem_id": pid, "recorded": len(group), "sample_passes": sum(r["status"] == "sample_pass" for r in group),
                       "distinct_instruction_only_scores": len(set(scores))})
    return {"expected": expected, "recorded": len(rows), "remaining": expected - len(rows),
            "statuses": dict(Counter(r["status"] for r in rows)), "sample_passing_candidates": len(passed),
            "problems_with_sample_pass": sum(g["sample_passes"] > 0 for g in groups),
            "candidate_over_human_time_ratios": [r["timing"]["candidate_over_human_time_ratio"] for r in passed],
            "groups": groups, "results": rows,
            "note": "Instruction-only diagnostic scores omit the unresolved runtime gate; these are not final training rewards. No model weights updated."}


def evaluate(args, root, output, index, humans, selected, meta):
    if sys.platform != "linux":
        raise ValueError("Evaluate on the Linux host, not inside the generation container")
    compiler = subprocess.run(["g++", "--version"], capture_output=True, text=True, check=True).stdout.splitlines()[0]
    target = subprocess.run(["g++", "-dumpmachine"], capture_output=True, text=True, check=True).stdout.strip()
    if compiler != meta["compiler"]["version"] or target != meta["compiler"]["target"]:
        raise ValueError("Host compiler differs from audit")
    if generation_summary(output, selected, args.candidates)["remaining"]:
        raise ValueError("Generation incomplete; resume GPU job before evaluation")
    allowed = os.sched_getaffinity(0)
    cpu = min(allowed)
    protocol = {"compiler": compiler, "target": target, "warmups": args.warmups, "repeats": args.repeats,
                "cpu": cpu, "host": platform.node(), "python": sys.version,
                "script_sha256": sha(Path(__file__)), "scope": "one_original_sample_per_problem"}
    protocol_file = output / "evaluation_meta.json"
    if protocol_file.exists() and load(protocol_file) != protocol:
        raise ValueError("Evaluation environment/protocol changed; use a separate diagnostic output")
    save(protocol_file, protocol)
    rows = []
    os.sched_setaffinity(0, {cpu})
    try:
        with tempfile.TemporaryDirectory(prefix="grpo-diagnostic-") as temporary:
            work = Path(temporary)
            for pid in selected:
                row, human = index[pid], humans[pid]
                native = row["original_sample"]
                timeout = min(max(float(row.get("time_limit", 2000)) / 1000 * 2, 2), 15)
                memory_mb = max(64, math.ceil(float(row.get("memory_limit", 262144)) / 1024))
                human_binary, human_score = compile_source(safe_path(root, f"Project_CodeNet/data/{pid}/C++/{human['submission_id']}.cpp"), work, "human", meta["assembly"]["weights"])
                if human_binary is None or human_score["weighted_instruction_count"] != float(human["weighted_instruction_count"]):
                    raise ValueError(f"Human reference does not reproduce: {pid}")
                if run_once(human_binary, native, root, work, timeout, memory_mb)["status"] != "sample_pass":
                    raise ValueError(f"Human reference sample failed: {pid}")
                for number in range(args.candidates):
                    directory = candidate_dir(output, pid, number)
                    generation = load(directory / "generation.json")
                    result_path = directory / "evaluation.json"
                    if result_path.exists():
                        result = load(result_path)
                        if result["generation_sha256"] != sha(directory / "generation.json"):
                            raise ValueError("Generation changed after evaluation")
                    else:
                        result = {"problem_id": pid, "candidate": number, "status": generation["status"],
                                  "generation_sha256": sha(directory / "generation.json"),
                                  "generated_tokens": generation["generated_tokens"], "input_tokens": generation["input_tokens"],
                                  "human_weighted_count": human_score["weighted_instruction_count"]}
                        if generation["status"] == "invalid_output":
                            result["instruction_only_diagnostic_score"] = -1
                        if generation["status"] == "generated":
                            source = directory / "solution.cpp"
                            if sha(source) != generation["source_sha256"]:
                                raise ValueError("Candidate source changed after generation")
                            binary, score = compile_source(source, work, "candidate", meta["assembly"]["weights"])
                            result.update(score)
                            if binary is None:
                                if result["status"] == "compile_error":
                                    result["instruction_only_diagnostic_score"] = -1
                            else:
                                checked = run_once(binary, native, root, work, timeout, memory_mb)
                                result["status"] = checked["status"]
                                if checked["status"] != "sample_pass":
                                    result.update(checked)
                                    result["instruction_only_diagnostic_score"] = -1
                                else:
                                    pairs = []
                                    rng = random.Random(generation["seed"])
                                    for repeat in range(args.warmups + args.repeats):
                                        order = ["human", "candidate"]
                                        rng.shuffle(order)
                                        pair = {"repeat": repeat - args.warmups, "order": order}
                                        for name in order:
                                            pair[name] = run_once(human_binary if name == "human" else binary, native, root, work, timeout, memory_mb)
                                            if pair[name]["status"] != "sample_pass":
                                                raise ValueError(f"Unstable repeated output/runtime: {pid}/{number}/{name}")
                                        if repeat >= args.warmups:
                                            pairs.append(pair)
                                    save(directory / "measurements.json", pairs)
                                    result["timing"] = paired_stats(pairs, generation["seed"])
                                    result["instruction_only_diagnostic_score"] = 1 + 0.5 * math.tanh(math.log(result["human_weighted_count"] / result["weighted_instruction_count"]))
                        save(result_path, result)
                    rows.append(result)
                    save(output / "evaluation_summary.json", eval_summary(rows, selected, len(selected) * args.candidates))
                    print(f"[{len(rows)}/{len(selected)*args.candidates}] {pid}/{number}: {result['status']}", flush=True)
    finally:
        os.sched_setaffinity(0, allowed)
    print(f"Saved: {output / 'evaluation_summary.json'}", flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("phase", choices=["preflight", "generate", "evaluate"])
    parser.add_argument("--dataset-root", type=Path, default=Path("grpo_inputs"))
    parser.add_argument("--output", type=Path, default=Path("data/grpo_diagnostic_v1"))
    parser.add_argument("--count", type=int, default=16)
    parser.add_argument("--candidates", type=int, default=4)
    parser.add_argument("--seed", type=int, default=42)
    parser.add_argument("--max-new-tokens", type=int, default=4096)
    parser.add_argument("--warmups", type=int, default=3)
    parser.add_argument("--repeats", type=int, default=25)
    args = parser.parse_args()
    if args.candidates < 2 or args.max_new_tokens < 1 or args.warmups < 0 or args.repeats < 3:
        parser.error("Need >=2 candidates, positive token budget, nonnegative warmups and >=3 repeats")
    root, output = args.dataset_root.resolve(), args.output.resolve()
    if sha(Path(__file__).resolve().with_name("step1c_weighted_asm.py")) != SCORER_SHA:
        raise ValueError("Scorer differs from audited implementation")
    index, humans, selected, meta, audit = inputs(root, args.count, args.seed)
    config = config_for(args, selected, audit)
    print(f"{args.phase}: {len(selected)} training problems x {args.candidates} candidates; original samples only; no training", flush=True)
    if args.phase == "preflight":
        print("Input/hash preflight passed; model not imported or downloaded")
        return
    if root == output or root in output.parents or output in root.parents:
        raise ValueError("Output must be separate from the input dataset")
    if args.phase == "evaluate" and not (output / "run_meta.json").exists():
        raise ValueError("Generate candidates first")
    output.mkdir(parents=True, exist_ok=True)
    with (output / ".lock").open("a") as lock:
        fcntl.flock(lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
        metadata = output / "run_meta.json"
        if metadata.exists():
            if load(metadata) != config:
                raise ValueError("Diagnostic configuration changed; use a new output folder")
        elif any((output / "problems").glob("*/candidate_*/generation.json")):
            raise ValueError("Candidate results exist without metadata")
        else:
            save(metadata, config)
        if args.phase == "generate":
            generate(args, root, output, index, selected, config)
        else:
            evaluate(args, root, output, index, humans, selected, meta)


if __name__ == "__main__":
    try:
        main()
    except (OSError, ValueError, KeyError, subprocess.SubprocessError) as exc:
        sys.exit(f"ERROR: {exc}")
