#!/usr/bin/env python3
"""Compare standard and assembly-aware prompting for Qwen2.5-Coder-1.5B.

This runner keeps the baseline model, decoding, compiler, tests, and scoring
protocol unchanged. It changes only the prompt and writes each mode to its
own output directory.

Consumes HPC audit outputs:
  - split_manifest.json: provides validated dataset splits
  - original_sample_index.jsonl: provides problems with original samples
  - human_references.csv: provides recalculated human reference scores

Run a small trial first:
    python3 -u step2_qwen15b_prompting.py --mode standard --split validation --sample 5 --resume
    python3 -u step2_qwen15b_prompting.py --mode assembly-aware --split validation --sample 5 --resume
"""

import argparse
import csv
import fcntl
import hashlib
import importlib.metadata
import json
import math
import random
import re
import subprocess
import sys
from pathlib import Path

import step2_qwen15b_baseline as baseline


PROMPTS = {
    "standard": baseline.PROMPT,
}
ASSEMBLY_INSTRUCTIONS = """After ensuring correctness, prefer a compact implementation that compiles to a
low weighted static assembly instruction count with GCC -O3. Avoid unnecessary
operations, branches, memory accesses, and expensive multiplication or division
when doing so does not compromise correctness. The weighted count is a static
heuristic, not a runtime guarantee."""
PROMPT_MARKER = "Return only the complete C++17 source code."
if PROMPT_MARKER not in baseline.PROMPT:
    raise ValueError("Baseline prompt format changed; assembly-aware prompt cannot be constructed safely")
PROMPTS["assembly_aware"] = baseline.PROMPT.replace(
    PROMPT_MARKER,
    f"{ASSEMBLY_INSTRUCTIONS}\n\nReturn only the complete C++17 source code.",
    1,
)


def parse_args():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--root", type=Path, default=Path(__file__).resolve().parent)
    parser.add_argument("--mode", choices=sorted(PROMPTS), required=True)
    parser.add_argument("--split", choices=("validation", "training", "evaluation"), default="validation",
                        help="Dataset split from audit proposal (validation is 100-problem held-out)")
    parser.add_argument("--output", type=Path,
                        help="Output directory; defaults to data/qwen15b_prompting/<mode>")
    parser.add_argument("--sample", type=int, help="Randomly select this many problems from the split")
    parser.add_argument("--seed", type=int, default=42)
    parser.add_argument("--resume", action="store_true")
    parser.add_argument("--precision", choices=["bf16", "fp16", "4bit"], default="bf16")
    parser.add_argument("--max-new-tokens", type=int, default=4096)
    parser.add_argument("--base-revision", default="main")
    args = parser.parse_args()
    if (args.sample is not None and args.sample < 1) or args.max_new_tokens < 1:
        parser.error("Sample size and max-new-tokens must be positive")
    return args


def load_audit_outputs(root, split):
    """Load HPC audit outputs: split manifest, original samples, recalculated references."""
    audit_dir = root / "data/dataset_audit_nyu"
    split_manifest = audit_dir / "split_manifest.json"
    original_index = audit_dir / "original_sample_index.jsonl"
    human_csv = audit_dir / "human_references.csv"
    audit_meta = audit_dir / "audit_metadata.json"
    
    missing = []
    for path, name in [(split_manifest, "split_manifest.json"),
                       (original_index, "original_sample_index.jsonl"),
                       (human_csv, "human_references.csv"),
                       (audit_meta, "audit_metadata.json")]:
        if not path.is_file():
            missing.append(name)
    if missing:
        raise ValueError(f"HPC audit outputs missing: {missing}. Expected in {audit_dir}")
    
    # Load split manifest
    manifest = json.loads(split_manifest.read_text())
    if split not in manifest or "problems" not in manifest[split]:
        raise ValueError(f"Split {split!r} not in manifest or missing problem list")
    split_problems = set(manifest[split]["problems"])
    
    # Load original sample index with full problem data
    problems = {}
    for line in original_index.read_text().strip().split('\n'):
        if line.strip():
            row = json.loads(line)
            problems[row["problem_id"]] = row
    
    # Verify split problems exist in index
    missing_in_index = split_problems - problems.keys()
    if missing_in_index:
        raise ValueError(f"Split {split!r} problems missing from original_sample_index: {sorted(missing_in_index)[:5]}")
    
    # Load recalculated human references
    with human_csv.open() as handle:
        humans = {row["problem_id"]: row for row in csv.DictReader(handle)}
    
    # Verify all split problems have passing human references
    missing_humans = []
    failed_humans = []
    for pid in split_problems:
        if pid not in humans:
            missing_humans.append(pid)
        elif humans[pid].get("status", "").lower() != "correct":
            failed_humans.append((pid, humans[pid].get("status", "unknown")))
    
    if missing_humans:
        raise ValueError(f"Split {split!r} missing human references: {missing_humans[:5]}")
    if failed_humans and split == "validation":
        raise ValueError(f"Validation split has failed references (should be 100% passing): {failed_humans[:5]}")
    
    # Load audit metadata for compiler verification
    audit_metadata = json.loads(audit_meta.read_text())
    
    return split_manifest, original_index, human_csv, audit_metadata, problems, humans, sorted(split_problems)


def validate_dataset(root, problems, humans, eligible, audit_metadata):
    """Validate that all problems use original samples only."""
    test_hasher = hashlib.sha256()
    
    # Verify compiler compatibility
    compiler = subprocess.run(
        ["g++", "--version"], capture_output=True, text=True, timeout=10, check=True
    ).stdout.splitlines()[0]
    target = subprocess.run(
        ["g++", "-dumpmachine"], capture_output=True, text=True, timeout=10, check=True
    ).stdout.strip()
    
    recorded_compiler = audit_metadata.get("compiler", "unknown")
    recorded_target = audit_metadata.get("target", "unknown")
    
    if compiler != recorded_compiler or target != recorded_target:
        raise ValueError(
            f"Compiler mismatch. Audit: {recorded_compiler} / {recorded_target}, "
            f"Current: {compiler} / {target}. Use the original HPC compiler."
        )
    
    # Validate problems and original samples
    for pid in eligible:
        if not re.fullmatch(r"p\d{5}", pid):
            raise ValueError(f"Unexpected problem ID: {pid}")
        
        problem = problems[pid]
        
        # Verify problem has problem statement
        if not problem.get("problem_statement"):
            raise ValueError(f"{pid}: missing problem_statement")
        
        # Verify original sample exists
        public_tests = problem.get("public_tests", [])
        if not public_tests:
            raise ValueError(f"{pid}: no original sample in public_tests")
        
        # For original sample evaluation, public_tests must have exactly 1 test (original)
        # and private_tests must be empty
        if len(public_tests) != 1:
            raise ValueError(f"{pid}: expected 1 original sample, got {len(public_tests)}")
        if problem.get("private_tests"):
            raise ValueError(f"{pid}: should not have private_tests (only original sample)")
        
        # Verify original sample files exist
        test = public_tests[0]
        for key in ("input_path", "output_path"):
            path = root / test[key]
            if not path.is_file():
                raise ValueError(f"Missing original sample test: {path}")
            test_hasher.update(test[key].encode())
            test_hasher.update(baseline.digest(path).encode())
        
        # Verify human reference is passing
        human = humans[pid]
        if human.get("status", "").lower() != "correct":
            raise ValueError(f"{pid}: human reference status is {human.get('status')}, expected 'correct'")
        if float(human["weighted_instruction_count"]) <= 0:
            raise ValueError(f"{pid}: invalid human weighted score")
    
    return test_hasher.hexdigest()


def validate_dataset(root, problems, humans, eligible, audit_metadata):
    """Validate that all problems use original samples only."""
    test_hasher = hashlib.sha256()
    
    # Verify compiler compatibility
    compiler = subprocess.run(
        ["g++", "--version"], capture_output=True, text=True, timeout=10, check=True
    ).stdout.splitlines()[0]
    target = subprocess.run(
        ["g++", "-dumpmachine"], capture_output=True, text=True, timeout=10, check=True
    ).stdout.strip()
    
    recorded_compiler = audit_metadata.get("compiler", "unknown")
    recorded_target = audit_metadata.get("target", "unknown")
    
    if compiler != recorded_compiler or target != recorded_target:
        raise ValueError(
            f"Compiler mismatch. Audit: {recorded_compiler} / {recorded_target}, "
            f"Current: {compiler} / {target}. Use the original HPC compiler."
        )
    
    # Validate problems and original samples
    for pid in eligible:
        if not re.fullmatch(r"p\d{5}", pid):
            raise ValueError(f"Unexpected problem ID: {pid}")
        
        problem = problems[pid]
        
        # Verify problem has problem statement
        if not problem.get("problem_statement"):
            raise ValueError(f"{pid}: missing problem_statement")
        
        # Verify original sample exists
        public_tests = problem.get("public_tests", [])
        if not public_tests:
            raise ValueError(f"{pid}: no original sample in public_tests")
        
        # For original sample evaluation, public_tests must have exactly 1 test (original)
        # and private_tests must be empty
        if len(public_tests) != 1:
            raise ValueError(f"{pid}: expected 1 original sample, got {len(public_tests)}")
        if problem.get("private_tests"):
            raise ValueError(f"{pid}: should not have private_tests (only original sample)")
        
        # Verify original sample files exist
        test = public_tests[0]
        for key in ("input_path", "output_path"):
            path = root / test[key]
            if not path.is_file():
                raise ValueError(f"Missing original sample test: {path}")
            test_hasher.update(test[key].encode())
            test_hasher.update(baseline.digest(path).encode())
        
        # Verify human reference is passing
        human = humans[pid]
        if human.get("status", "").lower() != "correct":
            raise ValueError(f"{pid}: human reference status is {human.get('status')}, expected 'correct'")
        if float(human["weighted_instruction_count"]) <= 0:
            raise ValueError(f"{pid}: invalid human weighted score")
    
    return test_hasher.hexdigest()


def run(args):
    root = args.root.resolve()
    split_manifest, original_index, human_csv, audit_metadata, problems, humans, eligible = load_audit_outputs(
        root, args.split
    )
    tests_sha256 = validate_dataset(root, problems, humans, eligible, audit_metadata)
    output = ((root / args.output) if args.output else
              root / "data" / "qwen15b_prompting" / args.mode).resolve()
    output.mkdir(parents=True, exist_ok=True)

    lock = (output / ".lock").open("w")
    try:
        fcntl.flock(lock, fcntl.LOCK_EX | fcntl.LOCK_NB)
    except BlockingIOError as exc:
        raise ValueError(f"Another run is using {output}") from exc
    if not args.resume and (output / "run_meta.json").exists():
        raise ValueError(f"Results already exist: {output}; use --resume or another output")

    compiler = subprocess.run(
        ["g++", "--version"], capture_output=True, text=True, timeout=10, check=True
    ).stdout.splitlines()[0]
    target = subprocess.run(
        ["g++", "-dumpmachine"], capture_output=True, text=True, timeout=10, check=True
    ).stdout.strip()
    
    weights = audit_metadata.get("weights", {})
    for key in ("default", "multiply", "divide"):
        if key not in weights:
            raise ValueError(f"Audit metadata is missing weight {key}")
    if any(not isinstance(value, (int, float)) or not math.isfinite(value) or value <= 0
           for value in weights.values()):
        raise ValueError("Assembly weights must be finite positive numbers")

    selected = (sorted(random.Random(args.seed).sample(eligible, args.sample))
                if args.sample is not None else eligible)
    previous = json.loads((output / "run_meta.json").read_text()) if (output / "run_meta.json").exists() else None

    try:
        import torch
        from huggingface_hub import HfApi
        from transformers import AutoModelForCausalLM, AutoTokenizer, BitsAndBytesConfig
    except ImportError as exc:
        raise ValueError(f"Missing model dependency: {exc}") from exc
    if not torch.cuda.is_available():
        raise ValueError("CUDA GPU required; run inside the HPC GPU allocation")
    if args.precision == "bf16" and not torch.cuda.is_bf16_supported():
        raise ValueError("This GPU does not support bf16; use --precision fp16 or --precision 4bit")

    api = HfApi()
    base_sha = (previous["base_sha"] if previous and args.base_revision == "main"
                else api.model_info(baseline.BASE, revision=args.base_revision).sha)
    package_names = ("torch", "transformers", "accelerate", "huggingface-hub")
    versions = {name: importlib.metadata.version(name) for name in package_names}
    if args.precision == "4bit":
        versions["bitsandbytes"] = importlib.metadata.version("bitsandbytes")
    
    metadata = {
        "mode": args.mode,
        "split": args.split,
        "sample_size": args.sample,
        "selected_count": len(selected),
        "seed": args.seed,
        "selected_problem_ids": selected,
        "base": baseline.BASE,
        "base_sha": base_sha,
        "base_revision_requested": args.base_revision,
        "device_map": {"": 0},
        "compiler": compiler,
        "target": target,
        "flags": baseline.FLAGS,
        "weights": weights,
        "precision": args.precision,
        "max_new_tokens": args.max_new_tokens,
        "do_sample": False,
        "prompt_template": PROMPTS[args.mode],
        "split_manifest_sha256": baseline.digest(root / "data/dataset_audit_nyu/split_manifest.json"),
        "original_index_sha256": baseline.digest(root / "data/dataset_audit_nyu/original_sample_index.jsonl"),
        "human_references_sha256": baseline.digest(root / "data/dataset_audit_nyu/human_references.csv"),
        "audit_metadata_sha256": baseline.digest(root / "data/dataset_audit_nyu/audit_metadata.json"),
        "tests_sha256": tests_sha256,
        "scorer_sha256": baseline.digest(root / "step1c_weighted_asm.py"),
        "baseline_script_sha256": baseline.digest(Path(baseline.__file__).resolve()),
        "script_sha256": baseline.digest(Path(__file__)),
        "packages": versions,
        "audit_compiler": audit_metadata.get("compiler", "unknown"),
        "audit_target": audit_metadata.get("target", "unknown"),
    }
    if previous is not None and previous != metadata:
        raise ValueError("Run configuration changed; use the original settings or another output")
    baseline.atomic_json(output / "run_meta.json", metadata)

    pending = [pid for pid in selected
               if not (output / "problems" / pid / "result.json").exists()]
    print(f"Mode: {args.mode}; split: {args.split}; selected {len(selected)}; new attempts {len(pending)}; "
          f"total eligible {len(eligible)}", flush=True)
    print(f"Model: {baseline.BASE}@{base_sha}; weights: {weights}", flush=True)
    print(f"GPU: {torch.cuda.get_device_name(0)}; precision: {args.precision}", flush=True)
    if not pending:
        baseline.summarize(output, selected)
        return

    dtype = torch.bfloat16 if args.precision == "bf16" else torch.float16
    load_options = {
        "dtype": dtype, "device_map": {"": 0}, "revision": base_sha, "use_safetensors": True,
    }
    if args.precision == "4bit":
        load_options["quantization_config"] = BitsAndBytesConfig(
            load_in_4bit=True, bnb_4bit_quant_type="nf4",
            bnb_4bit_use_double_quant=True, bnb_4bit_compute_dtype=dtype,
        )
    tokenizer = AutoTokenizer.from_pretrained(baseline.BASE, revision=base_sha)
    try:
        model = AutoModelForCausalLM.from_pretrained(baseline.BASE, **load_options)
    except torch.cuda.OutOfMemoryError as exc:
        raise ValueError("GPU memory exhausted; use a larger GPU or --precision 4bit") from exc
    model.eval()
    context_limit = model.config.max_position_embeddings

    for number, pid in enumerate(pending, 1):
        problem = problems[pid]
        human = humans[pid]
        directory = output / "problems" / pid
        directory.mkdir(parents=True, exist_ok=True)
        
        prompt = PROMPTS[args.mode].format(statement=problem["problem_statement"])
        (directory / "prompt.txt").write_text(prompt)
        
        chat = tokenizer.apply_chat_template(
            [{"role": "user", "content": prompt}], tokenize=False, add_generation_prompt=True
        )
        inputs = tokenizer(chat, return_tensors="pt").to(model.get_input_embeddings().weight.device)
        input_tokens = inputs["input_ids"].shape[1]
        
        # Prepare evaluation row: use only original sample (1 public test, no private tests)
        eval_row = {
            "problem_id": pid,
            "public_tests": problem["public_tests"],
            "private_tests": [],
            "time_limit": problem.get("time_limit", 2000),
            "memory_limit": problem.get("memory_limit", 262144),
        }
        
        result = {
            "problem_id": pid,
            "mode": args.mode,
            "split": args.split,
            "human_best_submission_id": human.get("submission_id", ""),
            "human_best_weighted_count": float(human["weighted_instruction_count"]),
            "tests_passed": 0,
            "tests_total": 1,  # only original sample
            "input_tokens": input_tokens,
            "generated_tokens": 0,
        }
        
        if input_tokens + args.max_new_tokens > context_limit:
            result["status"] = "context_limit"
        else:
            with torch.inference_mode():
                generated = model.generate(
                    **inputs, max_new_tokens=args.max_new_tokens, do_sample=False,
                    num_beams=1, pad_token_id=tokenizer.eos_token_id,
                )
            tokens = generated[0, input_tokens:]
            text = tokenizer.decode(tokens, skip_special_tokens=True)
            (directory / "raw_response.txt").write_text(text)
            result["generated_tokens"] = len(tokens)
            result["hit_token_limit"] = len(tokens) >= args.max_new_tokens
            try:
                code = baseline.extract_code(text)
            except ValueError as exc:
                result.update(status="invalid_output", error=str(exc))
            else:
                source = directory / "solution.cpp"
                source.write_text(code)
                result.update(baseline.evaluate(source, eval_row, root, weights))
                if result["status"] == "correct":
                    score = result["weighted_instruction_count"]
                    human_score = result["human_best_weighted_count"]
                    result["qwen_minus_human"] = score - human_score
                    result["headroom_percent"] = 100 * (score - human_score) / score if score > 0 else None
            del generated, tokens
        baseline.atomic_json(directory / "result.json", result)
        print(f"[{number}/{len(pending)}] {pid}: {result['status']} "
              f"({result['tests_passed']}/{result['tests_total']} tests)", flush=True)
        baseline.summarize(output, selected)


if __name__ == "__main__":
    try:
        run(parse_args())
    except KeyboardInterrupt:
        sys.exit("Stopped. Completed results are saved; restart with --resume.")
    except (OSError, ValueError, KeyError, subprocess.SubprocessError) as exc:
        sys.exit(f"ERROR: {exc}")
