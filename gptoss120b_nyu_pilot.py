#!/usr/bin/env python3
"""Generate and verify local GPT-OSS training rewrites."""

import argparse
import os
import random
import subprocess
import time
from pathlib import Path

from grpo_reference_preflight import SCORER_SHA, inputs, load, save, sha
from groq_rewrite_pilot import evaluate
from original_example_suite import load_suite, training_selection
from step2_qwen14b_baseline import extract_code

MODEL = "openai/gpt-oss-120b"
CAP = 6144
SEED = 42


def generate(args, problems):
    import torch
    import vllm
    from openai_harmony import HarmonyEncodingName, Role, load_harmony_encoding
    from transformers import AutoTokenizer

    smoke = load(args.smoke)
    if (smoke["status"], smoke["model"], smoke["completion_budget_tested"]) != ("passed", MODEL, CAP):
        raise ValueError("Expected a passing GPT-OSS-120B smoke test")
    if torch.cuda.device_count() != 2:
        raise RuntimeError("Expected two Slurm-assigned GPUs")
    pending = {
        pid: row for pid, row in problems.items()
        if not (args.run / "completions" / pid / "generation.json").is_file()
    }
    print(f"Selected {len(problems)}; saved {len(problems) - len(pending)}; pending {len(pending)}", flush=True)
    if not pending:
        return vllm.__version__
    tokenizer = AutoTokenizer.from_pretrained(MODEL)
    encoding = load_harmony_encoding(HarmonyEncodingName.HARMONY_GPT_OSS)
    prompts = {
        pid: tokenizer.apply_chat_template(
            [{"role": "user", "content": row["prompt"]}],
            tokenize=True, return_dict=False, add_generation_prompt=True, reasoning_effort="medium",
        )
        for pid, row in problems.items()
    }
    context = max(map(len, prompts.values())) + CAP
    if context > smoke["prompt_tokens"] + CAP:
        raise ValueError("Pilot prompt exceeds the smoke-tested context")
    engine = vllm.LLM(
        model=MODEL, tensor_parallel_size=2, quantization="mxfp4",
        gpu_memory_utilization=0.95, max_model_len=context, max_num_seqs=1,
        max_num_batched_tokens=2048, enable_chunked_prefill=True, enforce_eager=True,
        generation_config="vllm",
    )
    stop_ids = encoding.stop_tokens_for_assistant_actions()
    sampling = vllm.SamplingParams(
        temperature=0.2, max_tokens=CAP, seed=SEED,
        stop_token_ids=stop_ids,
    )
    for number, pid in enumerate(problems, 1):
        if pid not in pending:
            continue
        tokens = prompts[pid]
        folder = args.run / "completions" / pid
        folder.mkdir(parents=True, exist_ok=True)
        started = time.monotonic()
        output = engine.generate([{"prompt_token_ids": tokens}], sampling, use_tqdm=False)[0].outputs[0]
        row = {
            "status": "response_truncated" if output.finish_reason == "length" else "invalid_output",
            "input_tokens": len(tokens), "generated_tokens": len(output.token_ids),
            "finish_reason": output.finish_reason, "seconds": round(time.monotonic() - started, 2),
        }
        if output.finish_reason == "stop":
            try:
                completion = list(output.token_ids)
                if completion and completion[-1] in stop_ids:
                    completion.pop()
                messages = encoding.parse_messages_from_completion_tokens(completion, Role.ASSISTANT)
                final = "\n".join(block.text for msg in messages if msg.channel == "final" for block in msg.content)
                (folder / "raw_response.txt").write_text(final)
                code = extract_code(final)
            except (ValueError, RuntimeError) as exc:
                row["error"] = str(exc)
            else:
                source = folder / "solution.cpp"
                source.write_text(code)
                row.update(status="generated", source_sha256=sha(source))
        save(folder / "generation.json", row)
        print(f"[{number}/{len(problems)}] {pid}: {row['status']}; "
              f"{row['generated_tokens']} tokens in {row['seconds']}s", flush=True)
    return vllm.__version__


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("phase", choices=("generate", "evaluate"))
    for name in ("screen", "run", "dataset-root", "example-suite"):
        parser.add_argument("--" + name, type=Path, required=True)
    parser.add_argument("--smoke", type=Path)
    parser.add_argument("--batch", type=int)
    parser.add_argument("--groq-pilot", type=Path)
    args = parser.parse_args()
    index, _, _, metadata, audit = inputs(args.dataset_root.resolve(), 1, SEED)
    suite_path = args.example_suite.resolve()
    suite = load_suite(suite_path, audit)
    screen = args.screen / "rewrite_manifest.json"
    data = load(screen)
    if (data["split"] != "training" or data["arm"] != "higher-count"
            or data["suite_sha256"] != sha(suite_path)
            or data["selected_ids"] != training_selection(suite, 0, SEED)
            or set(data["problems"]) != set(data["selected_ids"]) - data["skipped"].keys()):
        raise ValueError("Expected the completed higher-count training screen")
    if args.batch is None:
        ids = sorted(random.Random(SEED).sample(sorted(data["problems"]), 5))
    else:
        from groq_rewrite_batch import MODEL as GROQ_MODEL, REVISION, choose_batch

        pilot_manifest = args.groq_pilot / "rewrite_manifest.json"
        provider = load(args.groq_pilot / "completions" / "run_meta.json")
        if ((provider["model"], provider["revision"]) != (GROQ_MODEL, REVISION)
                or provider["revision_contexts_sha256"] != sha(pilot_manifest)):
            raise ValueError("Groq pilot provenance mismatch")
        ids, _, _ = choose_batch(data, load(pilot_manifest), load(args.groq_pilot / "rewrite_summary.json"),
                                 provider, args.batch)
    problems = {pid: data["problems"][pid] for pid in ids}
    provenance = {"source": "nyu_vllm", "model": MODEL, "screen_sha256": sha(screen),
                  "seed": SEED, "selected_ids": ids, "completion_cap": CAP, "reasoning_effort": "medium"}
    if args.batch is not None:
        provenance.update(batch=args.batch, groq_pilot_sha256=sha(pilot_manifest))
    record = args.run / "pilot_manifest.json"
    if args.phase == "generate":
        args.run.mkdir(parents=True, exist_ok=args.batch is not None)
        if record.is_file():
            saved = load(record)
            if any(saved[key] != value for key, value in provenance.items()):
                raise ValueError("Saved generation does not match the selected problems")
        else:
            save(record, provenance)
        version = generate(args, problems)
        save(record, {**provenance, "vllm_version": version})
        return
    saved = load(record)
    if any(saved[key] != value for key, value in provenance.items()):
        raise ValueError("Saved generation does not match the selected pilot")
    compiler = subprocess.check_output(["g++", "--version"], text=True).splitlines()[0]
    target = subprocess.check_output(["g++", "-dumpmachine"], text=True).strip()
    scorer = Path(__file__).with_name("step1c_weighted_asm.py")
    if ((compiler, target) != (metadata["compiler"]["version"], metadata["compiler"]["target"])
            or sha(scorer) != SCORER_SHA):
        raise ValueError("Use the audited NYU host compiler and assembly scorer")
    os.sched_setaffinity(0, {min(os.sched_getaffinity(0))})
    pilot_data = {**data, "selected_ids": ids, "skipped": {}, "problems": problems}
    evaluate(args, pilot_data, index, suite, suite_path, metadata["assembly"]["weights"],
             before_root=args.screen / "before")
    for filename in ("verified_pairs.json", "rewrite_summary.json"):
        path = args.run / filename
        save(path, {**load(path), "teacher_provenance": saved})


if __name__ == "__main__":
    main()
