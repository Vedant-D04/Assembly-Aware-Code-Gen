#!/usr/bin/env python3
"""Greedy before/after generation and host evaluation on validation problems."""

import argparse
import copy
import fcntl
import importlib.metadata
import json
import math
import os
import platform
import random
import statistics
import subprocess
import tempfile
import time
from collections import Counter
from pathlib import Path

from grpo_reference_preflight import inputs, load, save, sha, safe_path
from grpo_train_smoke import MODEL, REVISION
from grpo_diagnostic import compile_source, run_once, paired_stats
from step1c_weighted_asm import FLAGS
from step2_qwen14b_baseline import PROMPT, extract_code


def prepare(root, count=20, split="validation"):
    index, humans, training, meta, audit = inputs(root, 16, 42)
    manifest = load(audit / "split_manifest.json")
    split_ids = sorted(manifest[split]["problems"])
    if not 1 <= count <= len(split_ids):
        raise ValueError(f"{split} count must be between 1 and {len(split_ids)}")
    selected = sorted(random.Random(42).sample(split_ids, count))
    if set(selected) & set(training):
        raise ValueError("Validation overlaps training")
    return index, humans, training, selected, meta, audit


def generate(args, index, selected, audit, output):
    print(f"Importing GPU libraries for {args.method} validation generation...", flush=True)
    import torch
    from transformers import AutoModelForCausalLM, AutoTokenizer, set_seed
    if not torch.cuda.is_available():
        raise ValueError("GPU required for validation generation")
    directory = output / args.method
    directory.mkdir(parents=True, exist_ok=True)
    model_id, revision = getattr(args, "model", MODEL), getattr(args, "revision", REVISION)
    max_new_tokens = getattr(args, "max_new_tokens", 4096)
    contexts = getattr(args, "revision_contexts", None)
    config = {"model": model_id, "revision": revision, "method": args.method,
              "validation_ids": selected, "seed": 42, "do_sample": False, "max_new_tokens": max_new_tokens,
              "precision": "bf16", "prompt": PROMPT, "script_sha256": sha(Path(__file__)),
              "split_manifest_sha256": sha(audit / "split_manifest.json"),
              "original_index_sha256": sha(audit / "original_sample_index.jsonl"),
              "adapter_config_sha256": sha(args.adapter / "adapter_config.json") if args.adapter else None,
              "adapter_weights_sha256": sha(args.adapter / "adapter_model.safetensors") if args.adapter else None,
              "packages": {name: importlib.metadata.version(name) for name in ["torch", "transformers", "peft"]}}
    if getattr(args, "split", "validation") == "evaluation":
        config["split"] = "evaluation"
    if contexts is not None:
        config["revision_contexts_sha256"] = args.revision_contexts_sha256
        config["compiler_feedback"] = args.compiler_feedback
        if getattr(args, "revision_variant", None) is not None:
            config["revision_variant"] = args.revision_variant
    metadata = directory / "run_meta.json"
    if metadata.exists() and load(metadata) != config:
        raise ValueError("Validation generation configuration changed; use a new output directory")
    save(metadata, config)
    pending = [pid for pid in selected if not (directory / pid / "generation.json").exists()]
    if not pending:
        print(f"{args.method}: all {len(selected)} generations already recorded", flush=True)
        return
    set_seed(42)
    tokenizer = AutoTokenizer.from_pretrained(model_id, revision=revision)
    model = AutoModelForCausalLM.from_pretrained(model_id, revision=revision,
        torch_dtype=torch.bfloat16, attn_implementation="sdpa", device_map={"": 0}, use_safetensors=True)
    if args.adapter:
        from peft import PeftModel
        model = PeftModel.from_pretrained(model, str(args.adapter), is_trainable=False)
    model.eval()
    generation = copy.deepcopy(model.generation_config)
    generation.do_sample = False
    generation.num_beams = 1
    generation.temperature = None
    generation.top_p = None
    generation.top_k = None
    generation.pad_token_id = tokenizer.eos_token_id
    for number, pid in enumerate(pending, 1):
        folder = directory / pid
        folder.mkdir(parents=True, exist_ok=True)
        prompt = (contexts[pid]["feedback_prompt" if args.compiler_feedback else "retry_prompt"]
                  if contexts is not None else PROMPT.format(statement=index[pid]["problem_statement"]))
        (folder / "prompt.txt").write_text(prompt)
        chat = tokenizer.apply_chat_template([{"role": "user", "content": prompt}], tokenize=False, add_generation_prompt=True)
        encoded = tokenizer(chat, return_tensors="pt").to("cuda:0")
        length = encoded["input_ids"].shape[1]
        result = {"problem_id": pid, "method": args.method, "input_tokens": length,
                  "generated_tokens": 0, "status": "context_limit"}
        if contexts is not None:
            result["first_attempt_generated_tokens"] = contexts[pid]["first_generated_tokens"]
        if length + max_new_tokens <= model.config.max_position_embeddings:
            try:
                torch.cuda.synchronize()
                started = time.perf_counter()
                with torch.inference_mode():
                    generated = model.generate(**encoded, generation_config=generation, max_new_tokens=max_new_tokens)
                torch.cuda.synchronize()
                result["generation_seconds"] = time.perf_counter() - started
                tokens = generated[0, length:]
                text = tokenizer.decode(tokens, skip_special_tokens=True)
                (folder / "raw_response.txt").write_text(text)
                result.update(generated_tokens=len(tokens), hit_token_limit=len(tokens) >= max_new_tokens)
                try:
                    transform = getattr(args, "completion_transform", None)
                    code = transform(pid, text) if transform is not None else extract_code(text)
                except ValueError as exc:
                    result.update(status="invalid_output", error=str(exc))
                else:
                    if code is None:
                        result["status"] = "no_patch"
                    else:
                        source = folder / "solution.cpp"
                        source.write_text(code)
                        result.update(status="generated", source_sha256=sha(source))
                del tokens, generated
            except torch.cuda.OutOfMemoryError as exc:
                result.update(status="generation_oom", error=str(exc)[:1000])
                torch.cuda.empty_cache()
        if contexts is not None:
            result["total_generated_tokens"] = result["first_attempt_generated_tokens"] + result["generated_tokens"]
        save(folder / "generation.json", result)
        print(f"{args.method} [{number}/{len(pending)}] {pid}: {result['status']}", flush=True)


def summarize(rows, selected):
    per_method = {}
    for method in ["base", "trained"]:
        own = [r for r in rows if r["method"] == method]
        passed = [r for r in own if r["status"] == "sample_pass"]
        per_method[method] = {"attempted": len(own), "statuses": dict(Counter(r["status"] for r in own)),
                              "sample_passes": len(passed), "pass_percent_of_selected": 100 * len(passed) / len(selected),
                              "generated_tokens": sum(r["generated_tokens"] for r in own)}
    by_key = {(r["method"], r["problem_id"]): r for r in rows}
    common = [pid for pid in selected if all(by_key.get((m, pid), {}).get("status") == "sample_pass" for m in ["base", "trained"])]
    reductions = [100 * (by_key[("base", pid)]["weighted_instruction_count"] - by_key[("trained", pid)]["weighted_instruction_count"]) / by_key[("base", pid)]["weighted_instruction_count"] for pid in common]
    return {"scope": f"{len(selected)}_problem_validation_not_final_evaluation", "selected_validation_ids": selected,
            "expected_attempts": 2 * len(selected), "attempted": len(rows), "per_method": per_method,
            "common_passing_ids": common, "common_passing_count": len(common),
            "mean_paired_instruction_reduction_percent": statistics.mean(reductions) if reductions else None,
            "median_paired_instruction_reduction_percent": statistics.median(reductions) if reductions else None,
            "results": rows,
            "limitations": ["Original sample only; not full correctness", "Validation, not final held-out evaluation",
                            "Human-relative timings from separate runs are not paired before/after significance tests"]}


def evaluate(root, output, index, humans, selected, meta):
    compiler = subprocess.run(["g++", "--version"], capture_output=True, text=True, check=True).stdout.splitlines()[0]
    target = subprocess.run(["g++", "-dumpmachine"], capture_output=True, text=True, check=True).stdout.strip()
    if compiler != meta["compiler"]["version"] or target != meta["compiler"]["target"]:
        raise ValueError("Use the audited host compiler")
    metas = {}
    for method in ["base", "trained"]:
        run_meta = load(output / method / "run_meta.json")
        if run_meta["validation_ids"] != selected:
            raise ValueError("Validation generation selection mismatch")
        metas[method] = run_meta
    for key in ["model", "revision", "seed", "do_sample", "max_new_tokens", "precision", "prompt", "script_sha256", "split_manifest_sha256", "original_index_sha256", "packages"]:
        if metas["base"][key] != metas["trained"][key]:
            raise ValueError(f"Before/after validation differs on {key}")
    save(output / "evaluation_meta.json", {"compiler": compiler, "target": target, "flags": FLAGS,
         "weights": meta["assembly"]["weights"], "host": platform.node(),
         "warmups": 3, "repeats": 25, "script_sha256": sha(Path(__file__))})
    rows = []
    allowed = os.sched_getaffinity(0)
    os.sched_setaffinity(0, {min(allowed)})
    try:
        with tempfile.TemporaryDirectory(prefix="grpo-pilot-val-") as temporary:
            work = Path(temporary)
            for pid in selected:
                row, human = index[pid], humans[pid]
                native = row["original_sample"]
                timeout = min(max(float(row["time_limit"]) / 1000 * 2, 2), 15)
                memory_mb = max(64, math.ceil(float(row.get("memory_limit", 262144)) / 1024))
                hbinary, hscore = compile_source(safe_path(root, f"Project_CodeNet/data/{pid}/C++/{human['submission_id']}.cpp"), work, "human", meta["assembly"]["weights"])
                if hbinary is None or hscore["weighted_instruction_count"] != float(human["weighted_instruction_count"]):
                    raise ValueError(f"Human reference failed score reproduction: {pid}")
                if run_once(hbinary, native, root, work, timeout, memory_mb)["status"] != "sample_pass":
                    raise ValueError(f"Human sample failed: {pid}")
                for method in ["base", "trained"]:
                    folder = output / method / pid
                    record = load(folder / "generation.json")
                    result = {"problem_id": pid, "method": method, "status": record["status"],
                              "generated_tokens": record["generated_tokens"], "input_tokens": record["input_tokens"],
                              "human_weighted_instruction_count": hscore["weighted_instruction_count"]}
                    if record["status"] == "generated":
                        source = folder / "solution.cpp"
                        if sha(source) != record["source_sha256"]:
                            raise ValueError("Validation source changed")
                        binary, score = compile_source(source, work, "candidate", meta["assembly"]["weights"])
                        result.update(score)
                        if binary is not None:
                            checked = run_once(binary, native, root, work, timeout, memory_mb)
                            result.update(checked)
                            if checked["status"] == "sample_pass":
                                pairs = []
                                rng = random.Random(42)
                                for repeat in range(28):
                                    order = ["human", "candidate"]
                                    rng.shuffle(order)
                                    pair = {"repeat": repeat - 3, "order": order}
                                    for name in order:
                                        pair[name] = run_once(hbinary if name == "human" else binary, native, root, work, timeout, memory_mb)
                                        if pair[name]["status"] != "sample_pass":
                                            raise ValueError("Unstable repeated execution")
                                    if repeat >= 3:
                                        pairs.append(pair)
                                save(folder / "measurements.json", pairs)
                                result["timing"] = paired_stats(pairs, 42)
                    save(folder / "evaluation.json", result)
                    rows.append(result)
                    save(output / "comparison_summary.json", summarize(rows, selected))
                    print(f"Validation [{len(rows)}/{2*len(selected)}] {method}/{pid}: {result['status']}", flush=True)
    finally:
        os.sched_setaffinity(0, allowed)
    summary = summarize(rows, selected)
    for method, stats in summary["per_method"].items():
        print(f"{method}: sample pass {stats['sample_passes']}/{len(selected)}", flush=True)
    print(f"Matched passing problems: {summary['common_passing_count']}", flush=True)
    print(f"Saved: {output / 'comparison_summary.json'}", flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("phase", choices=["preflight", "generate", "evaluate"])
    parser.add_argument("--dataset-root", type=Path, required=True)
    parser.add_argument("--output", type=Path, required=True)
    parser.add_argument("--method", choices=["base", "trained"])
    parser.add_argument("--adapter", type=Path)
    parser.add_argument("--validation-count", type=int, default=20)
    parser.add_argument("--split", choices=["validation", "evaluation"], default="validation")
    parser.add_argument("--model", default=MODEL)
    parser.add_argument("--revision", default=REVISION)
    args = parser.parse_args()
    root, output = args.dataset_root.resolve(), args.output.resolve()
    if args.split == "evaluation" and (args.phase == "evaluate" or args.validation_count != 100):
        parser.error("Held-out generation requires all 100 IDs and the separate all-original-example evaluator")
    index, humans, training, selected, meta, audit = prepare(root, args.validation_count, args.split)
    if args.adapter:
        args.adapter = args.adapter.resolve()
        for name in ["adapter_config.json", "adapter_model.safetensors"]:
            if not (args.adapter / name).is_file():
                raise ValueError(f"Missing saved adapter file: {args.adapter / name}")
    if args.phase == "preflight":
        print(f"Verified {len(selected)} {args.split} IDs; zero overlap with pilot training IDs.")
        print("No model imported, downloaded, trained or changed.")
        return
    manifest = {"training_ids": training, "validation_ids": selected,
                "split_manifest_sha256": sha(audit / "split_manifest.json")}
    if args.split == "evaluation":
        manifest["split"] = args.split
    if args.phase == "generate" and (not args.method or (args.method == "trained") != (args.adapter is not None)):
        parser.error("Use --method base without adapter or --method trained with --adapter")
    output.mkdir(parents=True, exist_ok=True)
    with (output / ".validation.lock").open("a") as lock:
        fcntl.flock(lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
        manifest_file = output / "pilot_selection.json"
        if manifest_file.exists() and load(manifest_file) != manifest:
            raise ValueError("Validation selection changed; use a separate output directory")
        save(manifest_file, manifest)
        if args.phase == "generate":
            generate(args, index, selected, audit, output)
        else:
            evaluate(root, output, index, humans, selected, meta)


if __name__ == "__main__":
    main()
