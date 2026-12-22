#!/usr/bin/env python3
"""Distil GPT-OSS-120B's lean CodeNet answers into Qwen2.5-Coder-14B (a fresh rank-8 LoRA).

Why: on MultiPL-E every Qwen variant captures about 28% of the best known instruction cut, GPT-OSS about 72%
(PROJECT_HANDOFF h124). The 14B model lacks the faster algorithms; RL on its own samples cannot add them.

Phases
  setup   RUN SOURCE (host). Copy prepared.json, plan.json and seeds/ from SOURCE, a training-split best-of-8 run
          that used the efficient prompt, and write run_meta.json, so the frozen bestof score / summary and
          scaletest pool run unchanged on the teacher's answers. Score with SOURCE's BESTOF_* settings.
  teacher RUN (vLLM image, 2 GPUs). GPT-OSS-120B answers each plan prompt (greedy + 8 samples, final channel
          only) in the best-of-8 layout. Resumable: problems whose 9 answers exist are skipped.
  train   RUN POOL OUT (GRPO overlay, 1 GPU). Per problem, the leanest teacher program that passes every test
          (originals, human-agreement, large inputs) and executes >= 2% fewer instructions than the seed at full
          scale. Target = that program in one cpp code block. Fresh rank-8 LoRA with the sft_warmup recipe
          (2e-5, 3 epochs, assistant-only loss). Training split only; validation and evaluation are not used.
"""

import argparse
import hashlib
import json
import os
import sys
import time
from pathlib import Path
from types import SimpleNamespace

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent / "bestof_tools"))
import bestof  # noqa: E402  (standard library only at import time)

TEACHER = "openai/gpt-oss-120b"
TEACHER_TOKENS = 12288


def setup(args):
    run, source = args.run, args.source
    if run.exists():
        raise SystemExit(f"{run} already exists")
    prepared = bestof.load(source / "prepared.json")
    if prepared.get("split") != "training":
        raise SystemExit("The source run must be on the training split")
    run.mkdir(parents=True)
    for name in ("prepared.json", "plan.json"):
        (run / name).write_bytes((source / name).read_bytes())
    (run / "seeds").mkdir()
    for path in (source / "seeds").iterdir():
        (run / "seeds" / path.name).write_bytes(path.read_bytes())
    meta = {"model": TEACHER, "teacher": True, "adapter_sha256": prepared["adapter_sha256"],
            "plan_sha256": bestof.sha(run / "plan.json"), "draws": bestof.DRAWS,
            "draw_offset": int(prepared.get("draw_offset", 0)), "temperature": bestof.TEMPERATURE,
            "top_p": bestof.TOP_P, "max_new_tokens": TEACHER_TOKENS, "source_run": str(source),
            "note": "adapter_sha256 is the source run's generator; answers come from GPT-OSS-120B"}
    bestof.save(run / "run_meta.json", meta)
    print(f"Set up {run} from {source}: {len(bestof.load(run / 'plan.json')['problems'])} problems", flush=True)


def teacher(args):
    import vllm
    from openai_harmony import HarmonyEncodingName, Role, load_harmony_encoding
    from transformers import AutoTokenizer

    run = args.run
    plan, prepared = bestof.load(run / "plan.json"), bestof.load(run / "prepared.json")
    draws = bestof.draw_numbers(prepared)
    folders = lambda pid: [("greedy", None, run / "greedy" / pid)] + [
        ("trained", d, run / "samples" / pid / f"sample-{d}") for d in draws]
    todo = [pid for pid in sorted(plan["problems"]) if any(not (f / "generation.json").exists()
                                                            for _, _, f in folders(pid))]
    print(f"{len(todo)} of {len(plan['problems'])} problems to do, reasoning {args.reasoning}", flush=True)
    if not todo:
        return
    tokenizer = AutoTokenizer.from_pretrained(TEACHER)
    encoding = load_harmony_encoding(HarmonyEncodingName.HARMONY_GPT_OSS)
    stops = encoding.stop_tokens_for_assistant_actions()
    prompts = {pid: tokenizer.apply_chat_template([{"role": "user", "content": plan["problems"][pid]["retry_prompt"]}],
                                                  tokenize=True, return_dict=False, add_generation_prompt=True,
                                                  reasoning_effort=args.reasoning) for pid in todo}
    engine = vllm.LLM(model=TEACHER, quantization="mxfp4", tensor_parallel_size=args.tensor_parallel,
                      gpu_memory_utilization=0.92, max_model_len=max(map(len, prompts.values())) + TEACHER_TOKENS,
                      max_num_seqs=args.batch, enable_chunked_prefill=True, generation_config="vllm", seed=42)
    for start in range(0, len(todo), args.chunk):
        chunk, started = todo[start:start + args.chunk], time.perf_counter()
        batch, params, targets = [], [], []
        for pid in chunk:
            for method, draw, folder in folders(pid):
                if (folder / "generation.json").exists():
                    continue
                batch.append({"prompt_token_ids": prompts[pid]})
                params.append(vllm.SamplingParams(
                    temperature=0.0 if draw is None else bestof.TEMPERATURE, top_p=1.0 if draw is None else bestof.TOP_P,
                    max_tokens=TEACHER_TOKENS, seed=bestof.sample_seed(pid, draw or 0), stop_token_ids=stops))
                targets.append((pid, method, draw, folder))
        results = engine.generate(batch, params, use_tqdm=False)
        for (pid, method, draw, folder), result in zip(targets, results):
            candidate = result.outputs[0]
            ids = list(candidate.token_ids)
            if ids and ids[-1] in stops:
                ids.pop()
            text = ""
            if candidate.finish_reason == "stop":
                try:
                    messages = encoding.parse_messages_from_completion_tokens(ids, Role.ASSISTANT)
                    text = "\n".join(b.text for m in messages if m.channel == "final" for b in m.content)
                except Exception:  # noqa: BLE001
                    text = ""
            output = SimpleNamespace(text=text, token_ids=candidate.token_ids, finish_reason=candidate.finish_reason)
            row = plan["problems"][pid]
            bestof.write_candidate(folder, pid, method, row["retry_prompt"], len(prompts[pid]), output, draw)
        print(f"{start + len(chunk)}/{len(todo)} problems ({time.perf_counter() - started:.0f}s for this chunk)",
              flush=True)


def select(run, pool_dir, tokenizer, cap):
    from sft_data import encode_reference

    plan = bestof.load(run / "plan.json")
    records, report = [], {}
    for pid in sorted(plan["problems"]):
        path = pool_dir / f"{pid}.json"
        if not path.exists():
            report[pid] = {"status": "not_pooled"}
            continue
        record = bestof.load(path)
        top = str(record.get("top_scale"))
        options = []
        for digest, program in (record.get("programs") or {}).items():
            if not str(program.get("from", "")).startswith(("greedy", "trained", "sample")):
                continue  # teacher answers only, not humans or refine rounds
            ratio = (program.get("instruction_ratio") or {}).get(top)
            tests_ok = program.get("tests") and all(t["status"] == "ok" and t.get("correct") for t in program["tests"])
            if tests_ok and ratio is not None and 0 < ratio < 0.98:
                arm, _, draw = str(program["from"]).partition("-")  # the pool drops the text; read it back
                path = run / "greedy" / pid / "solution.cpp" if arm == "greedy" else \
                    run / "samples" / pid / f"sample-{draw}" / "solution.cpp"
                program = {**program, "text": path.read_text()}
                options.append((ratio, len(program["text"]), digest, program))
        if not options:
            report[pid] = {"status": "no_lean_teacher_answer", "status_pool": record.get("status")}
            continue
        prompt = plan["problems"][pid]["retry_prompt"]
        for ratio, _, digest, program in sorted(options, key=lambda o: o[:2]):
            code = program["text"]
            if hashlib.sha256(code.encode()).hexdigest() != digest:
                raise ValueError(f"Pool text does not match its sha: {pid}")
            answer = "```cpp\n" + code.rstrip() + "\n```"
            if bestof.extract_code(answer) != code.rstrip() + "\n":
                continue
            item = {"problem_id": f"{pid}#teacher", "prompt": prompt, "solution": answer,
                    "human_submission_id": None, "source_sha256": digest, "statement_sha256": None,
                    "original_examples": None}
            length = len(encode_reference(tokenizer, item, 10 ** 9)["input_ids"])
            if length <= cap:
                records.append(item)
                report[pid] = {"status": "selected", "instruction_ratio": ratio, "tokens": length,
                               "from": program.get("from"), "options": len(options)}
                break
        else:
            report[pid] = {"status": "over_token_cap", "options": len(options)}
    return records, report


def train(args):
    from collections import Counter
    from transformers import AutoTokenizer

    prepared = bestof.load(args.run / "prepared.json")
    if prepared.get("split") != "training":
        raise ValueError("Distillation data must come from the training split")
    tokenizer = AutoTokenizer.from_pretrained(bestof.MODEL, revision=bestof.REVISION, use_fast=True,
                                              local_files_only=True)
    records, report = select(args.run, args.pool_dir, tokenizer, args.token_cap)
    counts = dict(Counter(r["status"] for r in report.values()))
    ratios = sorted(r["instruction_ratio"] for r in report.values() if r["status"] == "selected")
    args.out.mkdir(parents=True, exist_ok=False)
    provenance = {"teacher": TEACHER, "teacher_run": str(args.run), "pool_dir": str(args.pool_dir),
                  "plan_sha256": bestof.sha(args.run / "plan.json"), "selection_counts": counts,
                  "selection": {"rule": "leanest teacher program passing all tests with instruction ratio < 0.98 "
                                        "vs the seed at full scale", "token_cap": args.token_cap},
                  "median_selected_ratio": ratios[len(ratios) // 2] if ratios else None,
                  "records": len(records), "selected_training_ids": [r["problem_id"] for r in records]}
    bestof.save(args.out / "selection.json", {**provenance, "problems": report})
    bestof.save(args.out / "dataset.json", {**provenance, "records": records})
    provenance["dataset_sha256"] = bestof.sha(args.out / "dataset.json")
    print(f"Selected {len(records)} teacher programs {counts}; median ratio {provenance['median_selected_ratio']}",
          flush=True)
    if args.select_only:
        return
    if len(records) < 20:
        raise ValueError("Too few lean teacher programs to train on")
    from sft_warmup import train as sft_train
    sft_train(SimpleNamespace(output=args.out / "training", model=bestof.MODEL, revision=bestof.REVISION,
                              epochs=args.epochs, sharded=False, assistant_logits_only=True,
                              ordered_first_epoch=False, learning_rate=args.learning_rate),
              records, provenance)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("phase", choices=("setup", "teacher", "train"))
    parser.add_argument("--run", type=Path, required=True)
    parser.add_argument("--source", type=Path, help="setup: training best-of-8 run to copy the plan from")
    parser.add_argument("--pool-dir", type=Path, help="train: scaletest pool folder for the teacher run")
    parser.add_argument("--out", type=Path, help="train: output folder")
    parser.add_argument("--reasoning", default="medium", choices=("low", "medium", "high"))
    parser.add_argument("--tensor-parallel", type=int, default=2)
    parser.add_argument("--batch", type=int, default=64)
    parser.add_argument("--chunk", type=int, default=40)
    parser.add_argument("--token-cap", type=int, default=4096)
    parser.add_argument("--learning-rate", type=float, default=2e-5)
    parser.add_argument("--epochs", type=int, default=3)
    parser.add_argument("--select-only", action="store_true")
    args = parser.parse_args()
    {"setup": setup, "teacher": teacher, "train": train}[args.phase](args)


if __name__ == "__main__":
    main()
