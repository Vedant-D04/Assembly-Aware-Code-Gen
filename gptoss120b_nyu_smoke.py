#!/usr/bin/env python3
"""Check gpt-oss-120b loading and single-request memory on the NYU training prompts."""

import argparse
import json
import time
from pathlib import Path

MODEL = "openai/gpt-oss-120b"
COMPLETION_CAP = 6144


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("manifest", type=Path)
    parser.add_argument("output", type=Path)
    args = parser.parse_args()
    manifest = json.loads(args.manifest.read_text())
    if manifest["split"] != "training" or manifest["arm"] != "higher-count":
        raise ValueError("Expected the higher-count training manifest")

    import torch
    from transformers import AutoTokenizer
    from vllm import LLM, SamplingParams

    if torch.cuda.device_count() != 2:
        raise RuntimeError("Expected exactly two Slurm-assigned GPUs")
    tokenizer = AutoTokenizer.from_pretrained(MODEL)
    longest_id, longest_tokens = None, []
    for problem_id, row in sorted(manifest["problems"].items()):
        tokens = tokenizer.apply_chat_template(
            [{"role": "user", "content": row["prompt"]}],
            tokenize=True,
            return_dict=False,
            add_generation_prompt=True,
            reasoning_effort="medium",
        )
        if len(tokens) > len(longest_tokens):
            longest_id, longest_tokens = problem_id, tokens
    if longest_id is None:
        raise ValueError("Training manifest contains no prompts")
    context = len(longest_tokens) + COMPLETION_CAP
    print(f"Longest training prompt: {longest_id}, {len(longest_tokens)} tokens")
    print(f"Loading {MODEL} across two GPUs; context budget: {context} tokens")
    started = time.monotonic()
    engine = LLM(
        model=MODEL,
        tensor_parallel_size=2,
        quantization="mxfp4",
        gpu_memory_utilization=0.95,
        max_model_len=context,
        max_num_seqs=1,
        max_num_batched_tokens=2048,
        enable_chunked_prefill=True,
        enforce_eager=True,
        generation_config="vllm",
    )
    load_time = time.monotonic() - started
    print(f"Model loaded in {load_time:.1f}s; starting rewrite")
    prompt = {"prompt_token_ids": longest_tokens}
    started = time.monotonic()
    result = engine.generate(
        [prompt], SamplingParams(temperature=0.2, max_tokens=COMPLETION_CAP, skip_special_tokens=False),
        use_tqdm=False,
    )[0].outputs[0]
    latency = time.monotonic() - started
    args.output.mkdir(parents=True, exist_ok=True)
    (args.output / "rewrite.txt").write_text(result.text)
    generated = len(result.token_ids)
    print(f"Rewrite finished: {generated} output tokens, stop={result.finish_reason}, {latency:.1f}s")

    if generated < COMPLETION_CAP:
        print(f"Stress-testing the full {COMPLETION_CAP}-token budget without early stopping")
        stress = engine.generate(
            [prompt], SamplingParams(temperature=0.0, max_tokens=COMPLETION_CAP, ignore_eos=True),
            use_tqdm=False,
        )[0].outputs[0]
        if len(stress.token_ids) != COMPLETION_CAP:
            raise RuntimeError(f"Stress test stopped at {len(stress.token_ids)} tokens")

    summary = {
        "status": "passed",
        "model": MODEL,
        "problem_id": longest_id,
        "prompt_tokens": len(longest_tokens),
        "rewrite_tokens": generated,
        "rewrite_finish_reason": result.finish_reason,
        "rewrite_seconds": round(latency, 2),
        "load_seconds": round(load_time, 2),
        "completion_budget_tested": COMPLETION_CAP,
        "concurrent_requests": 1,
    }
    (args.output / "summary.json").write_text(json.dumps(summary, indent=2) + "\n")
    print(json.dumps(summary, indent=2))


if __name__ == "__main__":
    main()
