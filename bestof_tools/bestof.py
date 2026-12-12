"""Greedy versus best-of-8 for a rewrite adapter on the validation (or training) split.

Phases
  prepare   NYU host CPU. Copies the audited validation seeds, rebuilds their counts with host
            GCC, and builds the prompt options (full assembly first, then excerpts) exactly as
            the RL calibration did.
  generate  vLLM container on A100s. Picks the first prompt option that fits 3,072 tokens,
            then writes one greedy answer and eight sampled answers per problem.
  score     NYU host CPU, one pinned core per shard. Scores every candidate on the original
            examples, the weighted count and the runtime gate (the frozen verifier), then on
            the human-agreement tests. Writes one file per problem, so it can resume.
  summary   Merges the shard files into bestof_summary.json.

The generate phase imports only the standard library, vllm and transformers, so it runs in the
vLLM image without the project's host modules.
"""

import argparse
import hashlib
import json
import os
import re
import statistics
import subprocess
import sys
import tempfile
import time
from collections import Counter
from pathlib import Path

MODEL = "Qwen/Qwen2.5-Coder-14B-Instruct"
REVISION = "aedcc2d42b622764e023cf882b6652e646b95671"
PROMPT_LIMIT = 3072
COMPLETION_LIMIT = 4096
DRAWS = 8
TEMPERATURE = 0.7
TOP_P = 0.95
BUDGETS = (1, 2, 4, 8)
LARGE_SEED = 50  # seeds below this weighted count are usually already near-minimal
EXCERPT_PREFIX = "Selected excerpts from the original assembly. Other regions omitted.\n\n"
PROJECT = Path(__file__).resolve().parent.parent


def sha(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def load(path):
    return json.loads(Path(path).read_text())


def save(path, value):
    path = Path(path)
    temp = path.with_suffix(".tmp")
    temp.write_text(json.dumps(value, indent=2) + "\n")
    temp.replace(path)


def sample_seed(pid, draw):
    """Same per-draw seed as sampled_rewrite_generation, which verify_candidate checks."""
    return 42 + int(pid[1:]) + draw * 100000


def extract_code(text):
    """Copy of step2_qwen14b_baseline.extract_code, so generate needs no host modules."""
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


SCRATCH_PROMPT = ("Solve the following problem in C++17. Read from standard input and write to standard output. "
                  "Return only the complete program in one cpp code block.\n\nProblem statement:\n")


def scratch_prompt(statement):
    """From-scratch task: the problem statement alone, no starting program, no assembly, no request to optimize.
    The seed then serves only as the reference the answer is scored against."""
    return SCRATCH_PROMPT + statement


# Prompted baseline for the from-scratch test: the same task, plus an explicit request for lean code with the
# habits the trained model picked up. If this prompt alone matches the trained model, training adds little.
EFFICIENT_PROMPT = ("Solve the following problem in C++17. Read from standard input and write to standard output. "
                    "Write the most efficient correct program you can: it will be judged on the size of the "
                    "assembly the compiler generates for it (a weighted instruction count in which multiplies and "
                    "divides cost more), and it must stay correct and no slower. Use fast input and output (for example scanf/printf, or "
                    "ios::sync_with_stdio(false) with cin.tie(nullptr)), use '\\n' instead of endl, and avoid "
                    "unnecessary containers, copies and work. "
                    "Return only the complete program in one cpp code block.\n\nProblem statement:\n")


def efficient_prompt(statement):
    return EFFICIENT_PROMPT + statement


# Generic prompted baseline: the teammate's assembly-aware instruction (qwen-1.5b-experiments,
# step2_qwen15b_prompting.py), which names no specific habits.
GENERIC_PROMPT = ("Solve the following problem in C++17. Read from standard input and write to standard output. "
                  "After ensuring correctness, prefer a compact implementation that compiles to a low weighted static "
                  "assembly instruction count with GCC -O3. Avoid unnecessary operations, branches, memory accesses, "
                  "and expensive multiplication or division when doing so does not compromise correctness. "
                  "Return only the complete program in one cpp code block.\n\nProblem statement:\n")


def check_adapter(adapter):
    config = load(adapter / "adapter_config.json")
    if config.get("r", 0) > 8 or config.get("modules_to_save"):
        raise ValueError("vLLM run expects a rank-8 LoRA adapter without modules_to_save")
    if (config.get("base_model_name_or_path") or MODEL) != MODEL:
        raise ValueError("Adapter was trained on a different base model")
    return config


# ---------------------------------------------------------------------------
# prepare (host CPU)


def host_inputs(args):
    from grpo_reference_preflight import SCORER_SHA, inputs
    from original_example_suite import load_suite
    import step1c_weighted_asm as scorer

    index, _, _, metadata, audit = inputs(args.dataset_root, 1, 42)
    suite = load_suite(args.example_suite, audit)
    version = subprocess.check_output(["g++", "--version"], text=True).splitlines()[0]
    target = subprocess.check_output(["g++", "-dumpmachine"], text=True).strip()
    if ((version, target) != (metadata["compiler"]["version"], metadata["compiler"]["target"])
            or sha(scorer.__file__) != SCORER_SHA):
        raise ValueError("Use the audited NYU host GCC and instruction scorer")
    return index, suite, metadata, audit, scorer


def fingerprints(args):
    return {
        "example_suite_sha256": sha(args.example_suite),
        "seed_manifest_sha256": sha(args.seeds / "manifest.json"),
        "difftest_manifest_sha256": sha(args.difftest / "manifest.json"),
        # BESTOF_ADAPTER=none runs the untrained base model as a baseline.
        "adapter_sha256": sha(args.adapter / "adapter_model.safetensors") if args.adapter else "base-model",
        "adapter_config_sha256": sha(args.adapter / "adapter_config.json") if args.adapter else "base-model",
    }


def draw_numbers(prepared):
    """Sample draw numbers. A draw offset gives fresh sampling seeds that verify_candidate still accepts."""
    offset = int(prepared.get("draw_offset", 0))
    return range(offset + 1, offset + DRAWS + 1)


def prepare(args):
    from bestof_map_assembly import compile_candidates
    from bestof_pilot import MODEL as PILOT_MODEL, REVISION as PILOT_REVISION, build_prompt

    if (PILOT_MODEL, PILOT_REVISION) != (MODEL, REVISION):
        raise ValueError("Model pin differs from the rewrite pilot")
    index, suite, metadata, audit, scorer = host_inputs(args)
    weights = metadata["assembly"]["weights"]
    if args.adapter:
        check_adapter(args.adapter)
    seeds = load(args.seeds / "manifest.json")
    difftest = load(args.difftest / "manifest.json")
    if args.split not in ("training", "validation"):
        raise ValueError("The evaluation split stays reserved")
    validation = sorted(pid for pid, row in suite["problems"].items() if row.get("split") == args.split)
    if (seeds["split"] != args.split or seeds["suite_sha256"] != sha(args.example_suite)
            or set(seeds["problems"]) - set(validation)):
        raise ValueError(f"Expected the audited {args.split} seeds for this example suite")
    training = (load(args.adapter.parent / "sft_metadata.json") if args.adapter else
                {"status": "completed", "model": MODEL, "revision": REVISION, "provenance": {"selected_training_ids": []}})
    # Self-generated records carry a "#self" suffix; compare bare problem IDs.
    seen = {pid.split("#")[0] for pid in training["provenance"]["selected_training_ids"]}
    if (training["status"] != "completed" or (training["model"], training["revision"]) != (MODEL, REVISION)
            or (args.split != "training" and seen & set(seeds["problems"]))):
        raise ValueError(f"Expected the completed adapter, trained on no {args.split} problem")
    mode = os.environ.get("BESTOF_PROMPT", "rewrite")  # "scratch": statement only, scored against the seed
    if mode not in ("rewrite", "scratch", "efficient", "generic"):
        raise ValueError(f"Unknown BESTOF_PROMPT {mode}")
    args.run.mkdir(parents=True, exist_ok=False)
    (args.run / "seeds").mkdir()
    problems, skipped = {}, {}
    for pid in validation:
        record = seeds["problems"].get(pid)
        if record is None:
            skipped[pid] = "no_audited_seed"
            continue
        if suite["problems"][pid].get("status") != "ready":
            skipped[pid] = "original_examples_not_ready"
            continue
        source = args.seeds / f"{pid}.seed.cpp"
        if sha(source) != record["seed_sha256"]:
            raise ValueError(f"Seed source changed: {pid}")
        saved = args.run / "seeds" / f"{pid}.cpp"
        saved.write_bytes(source.read_bytes())
        path = saved.with_suffix(".s")
        subprocess.run(["g++", *scorer.FLAGS, "-S", str(saved), "-o", str(path)], timeout=120, check=True)
        assembly = path.read_text()
        path.unlink()
        count = scorer.score_assembly(assembly, weights)[1]
        if count != record["seed_count"]:
            raise ValueError(f"Audited seed count did not reproduce: {pid}")
        statement = index[pid]["problem_statement"]
        program = saved.read_text()
        if mode == "scratch":
            options = [{"assembly": "none_from_scratch", "prompt": scratch_prompt(statement)}]
        elif mode == "efficient":
            options = [{"assembly": "none_from_scratch", "prompt": efficient_prompt(statement)}]
        elif mode == "generic":
            options = [{"assembly": "none_from_scratch", "prompt": GENERIC_PROMPT + statement}]
        else:
            options = [{"assembly": "full", "prompt": build_prompt(statement, program, assembly, count)}]
        for variant in (compile_candidates(saved, assembly) if mode == "rewrite" else []):
            options.append({"assembly": f"excerpts_{variant['width']}",
                            "prompt": build_prompt(statement, program, EXCERPT_PREFIX + variant["assembly"], count)})
        entry = difftest["problems"].get(pid, {})
        problems[pid] = {"seed_sha256": sha(saved), "seed_count": count, "prompt_options": options,
                         "difftest_status": entry.get("status", "absent")}
    save(args.run / "prepared.json", {**fingerprints(args), "model": MODEL, "revision": REVISION,
                                      "draw_offset": int(os.environ.get("BESTOF_DRAW_OFFSET", "0")),
                                      "prompt_mode": mode,
                                      "split": args.split, "validation_ids": validation, "problems": problems, "skipped": skipped})
    ready = sum(row["difftest_status"] == "ready" for row in problems.values())
    print(f"Prepared {len(problems)} of {len(validation)} {args.split} problems "
          f"({ready} with human-agreement tests). Skipped: {dict(Counter(skipped.values()))}", flush=True)


def prepare_from(args):
    """Reuse a finished run's seeds but take each prompt verbatim from an earlier run's prompt.txt.

    Used for a prompt A/B test with the engine, adapter, seeds and scoring held fixed.
    """
    source = load(args.source_run / "prepared.json")
    if any(source[key] != value for key, value in fingerprints(args).items()):
        raise ValueError("Source run used different inputs")
    args.run.mkdir(parents=True, exist_ok=False)
    (args.run / "seeds").mkdir()
    problems = {}
    for folder in sorted(args.prompt_dir.glob("p[0-9]*")):
        pid = folder.name
        if pid not in source["problems"] or not (folder / "prompt.txt").is_file():
            continue
        seed = args.source_run / "seeds" / f"{pid}.cpp"
        (args.run / "seeds" / f"{pid}.cpp").write_bytes(seed.read_bytes())
        row = dict(source["problems"][pid])
        if sha(args.run / "seeds" / f"{pid}.cpp") != row["seed_sha256"]:
            raise ValueError(f"Seed changed: {pid}")
        row["prompt_options"] = [{"assembly": "earlier_run_prompt", "prompt": (folder / "prompt.txt").read_text()}]
        problems[pid] = row
    if not problems:
        raise ValueError(f"No prompts found under {args.prompt_dir}")
    save(args.run / "prepared.json", {**{k: v for k, v in source.items() if k != "problems"},
                                      "problems": problems, "prompt_source": str(args.prompt_dir),
                                      "source_run": str(args.source_run)})
    print(f"Prepared {len(problems)} problems with prompts from {args.prompt_dir}", flush=True)


# ---------------------------------------------------------------------------
# generate (vLLM container)


def write_candidate(folder, pid, method, prompt, input_tokens, output, draw=None):
    folder.mkdir(parents=True, exist_ok=True)
    (folder / "prompt.txt").write_text(prompt)
    text = output.text
    (folder / "raw_response.txt").write_text(text)
    tokens = len(output.token_ids)
    result = {"problem_id": pid, "method": method, "input_tokens": input_tokens, "generated_tokens": tokens,
              "finish_reason": output.finish_reason, "hit_token_limit": output.finish_reason == "length",
              "engine": "vllm"}
    if draw is not None:
        result.update(draw=draw, sample_seed=sample_seed(pid, draw))
    try:
        code = extract_code(text)
    except ValueError as exc:
        result.update(status="invalid_output", error=str(exc))
    else:
        (folder / "solution.cpp").write_text(code)
        result.update(status="generated", source_sha256=sha(folder / "solution.cpp"))
    save(folder / "generation.json", result)


def generate(args):
    import vllm
    from transformers import AutoTokenizer, GenerationConfig
    from vllm.lora.request import LoRARequest

    prepared_path = args.run / "prepared.json"
    prepared = load(prepared_path)
    if any(prepared[key] != value for key, value in fingerprints(args).items()):
        raise ValueError("Inputs changed since prepare")
    if args.adapter:
        check_adapter(args.adapter)
    draws = draw_numbers(prepared)
    tokenizer = AutoTokenizer.from_pretrained(MODEL, revision=REVISION, local_files_only=True)
    defaults = GenerationConfig.from_pretrained(MODEL, revision=REVISION, local_files_only=True)
    # The HF runs kept the model's own generation defaults (repetition penalty, end tokens).
    repetition = float(getattr(defaults, "repetition_penalty", None) or 1.0)
    eos = defaults.eos_token_id
    stops = sorted(set(eos if isinstance(eos, list) else [eos]) - {None})

    plan_path = args.run / "plan.json"
    if plan_path.exists():
        plan = load(plan_path)
        if plan["prepared_sha256"] != sha(prepared_path):
            raise ValueError("plan.json belongs to a different prepare")
    else:
        chosen, too_long = {}, []
        for pid, row in sorted(prepared["problems"].items()):
            for option in row["prompt_options"]:
                chat = tokenizer.apply_chat_template([{"role": "user", "content": option["prompt"]}],
                                                     tokenize=False, add_generation_prompt=True)
                ids = tokenizer(chat, verbose=False)["input_ids"]
                if len(ids) <= PROMPT_LIMIT:
                    chosen[pid] = {"seed_sha256": row["seed_sha256"], "seed_count": row["seed_count"],
                                   "retry_prompt": option["prompt"], "assembly": option["assembly"],
                                   "input_tokens": len(ids), "difftest_status": row["difftest_status"]}
                    break
            else:
                too_long.append(pid)
        plan = {"prepared_sha256": sha(prepared_path), "prompt_limit": PROMPT_LIMIT,
                "problems": chosen, "prompt_too_long": too_long}
        save(plan_path, plan)
    config = {"model": MODEL, "revision": REVISION, "adapter_sha256": prepared["adapter_sha256"],
              "plan_sha256": sha(plan_path), "draws": DRAWS,
              "draw_offset": draws.start - 1, "temperature": TEMPERATURE, "top_p": TOP_P,
              "top_k": "disabled", "repetition_penalty": repetition, "stop_token_ids": stops,
              "max_new_tokens": COMPLETION_LIMIT, "greedy": True, "engine": "vllm",
              "vllm_version": vllm.__version__, "tensor_parallel_size": args.tensor_parallel,
              "script_sha256": sha(__file__)}
    meta_path = args.run / "run_meta.json"
    if meta_path.exists() and load(meta_path) != config:
        raise ValueError("Generation settings changed; use a new run directory")
    save(meta_path, config)
    print(f"{len(plan['problems'])} problems fit {PROMPT_LIMIT} prompt tokens; "
          f"{len(plan['prompt_too_long'])} do not: {plan['prompt_too_long']}", flush=True)

    def pending(pid):
        folders = [args.run / "greedy" / pid] + [args.run / "samples" / pid / f"sample-{d}"
                                                 for d in draws]
        return [f for f in folders if not (f / "generation.json").exists()]

    todo = [pid for pid in sorted(plan["problems"]) if pending(pid)]
    if not todo:
        print("All generations already recorded", flush=True)
        return
    engine = vllm.LLM(model=MODEL, revision=REVISION, tokenizer_revision=REVISION, dtype="bfloat16",
                      tensor_parallel_size=args.tensor_parallel, max_model_len=PROMPT_LIMIT + COMPLETION_LIMIT,
                      gpu_memory_utilization=0.90, seed=42, generation_config="vllm",
                      **(dict(enable_lora=True, max_loras=1, max_lora_rank=8) if args.adapter else {}))
    lora = LoRARequest("adapter-" + prepared["adapter_sha256"][:12], 1, str(args.adapter)) if args.adapter else None
    common = dict(max_tokens=COMPLETION_LIMIT, repetition_penalty=repetition, stop_token_ids=stops)
    for start in range(0, len(todo), args.chunk):
        chunk = todo[start:start + args.chunk]
        prompts, params, targets = [], [], []
        for pid in chunk:
            row = plan["problems"][pid]
            chat = tokenizer.apply_chat_template([{"role": "user", "content": row["retry_prompt"]}],
                                                 tokenize=False, add_generation_prompt=True)
            ids = tokenizer(chat, verbose=False)["input_ids"]
            if len(ids) != row["input_tokens"]:
                raise ValueError(f"Prompt tokenization changed: {pid}")
            if not (args.run / "greedy" / pid / "generation.json").exists():
                prompts.append({"prompt_token_ids": ids})
                params.append(vllm.SamplingParams(temperature=0.0, **common))
                targets.append((pid, None))
            for draw in draws:
                if not (args.run / "samples" / pid / f"sample-{draw}" / "generation.json").exists():
                    prompts.append({"prompt_token_ids": ids})
                    params.append(vllm.SamplingParams(temperature=TEMPERATURE, top_p=TOP_P, top_k=-1,
                                                      seed=sample_seed(pid, draw), **common))
                    targets.append((pid, draw))
        started = time.perf_counter()
        outputs = engine.generate(prompts, params, lora_request=lora, use_tqdm=False)
        for (pid, draw), result in zip(targets, outputs):
            row = plan["problems"][pid]
            if draw is None:
                write_candidate(args.run / "greedy" / pid, pid, "greedy", row["retry_prompt"],
                                row["input_tokens"], result.outputs[0])
            else:
                write_candidate(args.run / "samples" / pid / f"sample-{draw}", pid, "trained",
                                row["retry_prompt"], row["input_tokens"], result.outputs[0], draw)
        print(f"Generated {len(targets)} answers for {len(chunk)} problems "
              f"[{start + len(chunk)}/{len(todo)}] in {time.perf_counter() - started:.0f}s", flush=True)


# ---------------------------------------------------------------------------
# score (host CPU)


def candidate_folders(run, pid):
    prepared = run / "prepared.json"
    draws = draw_numbers(load(prepared) if prepared.exists() else {})
    return [("greedy", 0, run / "greedy" / pid)] + [
        ("sample", draw, run / "samples" / pid / f"sample-{draw}") for draw in draws]


def strong_check(check_program, source_text, entry, tests_root, work, skip):
    work = Path(tempfile.mkdtemp(prefix="strong-", dir=work))
    path = work / "strong.cpp"
    path.write_text(source_text)
    result = check_program(path, entry, tests_root, work, skip)
    return {key: result.get(key) for key in ("status", "original_passed", "original_total", "generated_passed",
                                             "generated_total", "generated_excluded", "passes_originals",
                                             "passes_generated", "first_failure")}


def score(args):
    from ablate_sampled_endl import replace_endl
    from best_of_four_human_rewrite import verify_candidate
    from optimize_human_solutions import tested_build
    from original_example_suite import verified_cases
    sys.path.append(str(PROJECT / "difftest_tools"))
    from difftest import check_program

    index, suite, metadata, _, _ = host_inputs(args)
    weights = metadata["assembly"]["weights"]
    prepared_path, plan_path = args.run / "prepared.json", args.run / "plan.json"
    prepared, plan, meta = load(prepared_path), load(plan_path), load(args.run / "run_meta.json")
    if (any(prepared[key] != value for key, value in fingerprints(args).items())
            or plan["prepared_sha256"] != sha(prepared_path) or meta["plan_sha256"] != sha(plan_path)
            or meta["adapter_sha256"] != prepared["adapter_sha256"]):
        raise ValueError("Generations do not match the prepared inputs")
    difftest = load(args.difftest / "manifest.json")
    os.sched_setaffinity(0, {min(os.sched_getaffinity(0))})
    out = args.run / "scores"
    out.mkdir(exist_ok=True)
    suite_root = args.example_suite.parent
    ids = sorted(plan["problems"])[args.shard::args.shards]
    for number, pid in enumerate(ids, 1):
        target = out / f"{pid}.json"
        if target.exists():
            continue
        seed = plan["problems"][pid]
        source = args.run / "seeds" / f"{pid}.cpp"
        if sha(source) != seed["seed_sha256"]:
            raise ValueError(f"Seed changed: {pid}")
        cases = verified_cases(suite_root, suite["problems"][pid])
        entry = difftest["problems"].get(pid)
        ready = entry is not None and entry.get("status") == "ready"
        record = {"problem_id": pid, "seed_count": seed["seed_count"], "difftest_ready": ready,
                  "assembly": seed["assembly"], "candidates": []}
        with tempfile.TemporaryDirectory(prefix="bestof-score-") as tmp:
            work = Path(tmp)
            baseline, built = tested_build(source, work, "seed", cases, suite_root, index[pid], weights)
            if baseline is None or built["weighted_instruction_count"] != seed["seed_count"]:
                raise ValueError(f"Seed did not reproduce: {pid}")
            skip = frozenset()
            if ready:
                # A generated test the seed itself fails is left out for this problem's rewrites.
                seed_dir = work / "seed-strong"
                seed_dir.mkdir()
                failed = check_program(source, entry, args.difftest, seed_dir).get("failed_tests", [])
                skip = frozenset(name for name in failed if name.startswith("generated-"))
                record["seed_failed_generated_tests"] = sorted(skip)
            for arm, draw, folder in candidate_folders(args.run, pid):
                scratch = work / f"{arm}-{draw}"
                scratch.mkdir()
                result = verify_candidate(folder, pid, draw, seed, source, baseline, cases, scratch,
                                          index[pid], suite_root, weights)
                result.update(arm=arm, draw=draw)
                if ready and result.get("passes_original_examples") and (folder / "solution.cpp").exists():
                    text = (folder / "solution.cpp").read_text()
                    result["strong"] = strong_check(check_program, text, entry, args.difftest, scratch, skip)
                    cleaned, edits = replace_endl(text)
                    if result["status"] == "verified_improvement" and edits:
                        result["strong_scored_program"] = strong_check(check_program, cleaned, entry,
                                                                       args.difftest, scratch, skip)
                record["candidates"].append(result)
        save(target, record)
        statuses = [c["status"] for c in record["candidates"]]
        print(f"[{number}/{len(ids)}] {pid}: greedy {statuses[0]}; samples {Counter(statuses[1:])}", flush=True)


# ---------------------------------------------------------------------------
# summary


def passes_originals(row):
    return bool(row.get("passes_original_examples"))


def passes_strong(row):
    strong = row.get("strong") or {}
    scored = row.get("strong_scored_program", strong)
    return passes_originals(row) and bool(strong.get("passes_generated")) and bool(scored.get("passes_generated"))


def is_win(row):
    return row.get("status") == "verified_improvement"


def arm_summary(groups, strong_ids):
    """groups maps pid to the candidate list one arm may choose from."""
    def best_reduction(rows, test):
        values = [r["count_reduction_percent"] for r in rows if test(r)]
        return max(values) if values else None

    wins = [best_reduction(rows, is_win) for rows in groups.values()]
    strong_wins = [best_reduction(rows, lambda r: is_win(r) and passes_strong(r))
                   for pid, rows in groups.items() if pid in strong_ids]
    wins = [w for w in wins if w is not None]
    strong_wins = [w for w in strong_wins if w is not None]
    return {
        "problems": len(groups),
        "correct_on_originals": sum(any(map(passes_originals, rows)) for rows in groups.values()),
        "verified_wins": len(wins),
        "median_best_reduction_percent": statistics.median(wins) if wins else None,
        "problems_with_strong_tests": len(strong_ids & set(groups)),
        "correct_on_strong_tests": sum(any(map(passes_strong, rows)) for pid, rows in groups.items()
                                       if pid in strong_ids),
        "strong_wins": len(strong_wins),
        "median_best_strong_reduction_percent": statistics.median(strong_wins) if strong_wins else None,
    }


def summary(args):
    plan = load(args.run / "plan.json")
    records = {}
    missing = []
    for pid in sorted(plan["problems"]):
        path = args.run / "scores" / f"{pid}.json"
        if path.exists():
            records[pid] = load(path)
        else:
            missing.append(pid)
    if missing:
        raise ValueError(f"{len(missing)} problems have no score yet: {missing[:10]}")
    strong_ids = {pid for pid, rec in records.items() if rec["difftest_ready"]}
    greedy = {pid: [rec["candidates"][0]] for pid, rec in records.items()}
    samples = {pid: rec["candidates"][1:] for pid, rec in records.items()}
    arms = {"greedy": arm_summary(greedy, strong_ids)}
    for k in BUDGETS:
        arms[f"best_of_{k}"] = arm_summary({pid: rows[:k] for pid, rows in samples.items()}, strong_ids)
    arms["greedy_plus_8"] = arm_summary({pid: greedy[pid] + samples[pid] for pid in records}, strong_ids)
    every = [row for rec in records.values() for row in rec["candidates"]]
    greedy_rows = [rec["candidates"][0] for rec in records.values()]
    sample_rows = [row for rec in records.values() for row in rec["candidates"][1:]]

    def per_candidate(rows):
        return {"candidates": len(rows), "statuses": dict(Counter(r["status"] for r in rows)),
                "pass_originals": sum(map(passes_originals, rows)),
                "originals_but_fail_strong": sum(passes_originals(r) and "strong" in r and not passes_strong(r)
                                                 for r in rows),
                "truncated": sum(r["status"] == "response_truncated" for r in rows)}

    strong_greedy = {pid for pid in strong_ids if passes_strong(greedy[pid][0])}
    strong_any8 = {pid for pid in strong_ids if any(map(passes_strong, samples[pid]))}
    large = {pid for pid, rec in records.items() if rec["seed_count"] >= LARGE_SEED}
    arms_large = {"greedy": arm_summary({p: greedy[p] for p in large}, strong_ids & large)}
    for k in BUDGETS:
        arms_large[f"best_of_{k}"] = arm_summary({p: samples[p][:k] for p in large}, strong_ids & large)
    report = {
        "problems_scored": len(records), "prompt_too_long": plan["prompt_too_long"],
        "arms": arms, f"arms_seed_count_{LARGE_SEED}_plus": arms_large,
        "per_candidate": {"greedy": per_candidate(greedy_rows), "samples": per_candidate(sample_rows),
                          "all": per_candidate(every)},
        "strong_correct_greedy_only": sorted(strong_greedy - strong_any8),
        "strong_correct_samples_only": sorted(strong_any8 - strong_greedy),
        "run_meta": load(args.run / "run_meta.json"),
    }
    save(args.run / "bestof_summary.json", report)
    print(json.dumps({"problems_scored": len(records), "arms": arms,
                      f"arms_seed_count_{LARGE_SEED}_plus": arms_large}, indent=2), flush=True)
    print(f"Saved {args.run / 'bestof_summary.json'}", flush=True)


def check(args):
    """Import every module the CPU phases use, so a stale NYU copy fails before any job is queued."""
    import importlib
    sys.path.append(str(PROJECT / "difftest_tools"))
    needs = {"bestof_map_assembly": ["compile_candidates"], "bestof_pilot": ["build_prompt", "MODEL", "REVISION"],
             "grpo_reference_preflight": ["SCORER_SHA", "inputs"], "original_example_suite": ["load_suite",
             "verified_cases"], "step1c_weighted_asm": ["FLAGS", "score_assembly"],
             "ablate_sampled_endl": ["replace_endl"], "best_of_four_human_rewrite": ["verify_candidate"],
             "optimize_human_solutions": ["tested_build"], "difftest": ["check_program"],
             "sft_data": ["encode_reference", "coverage_status"], "sft_warmup": ["train"]}
    for name, attrs in needs.items():
        module = importlib.import_module(name)
        missing = [a for a in attrs if not hasattr(module, a)]
        if missing:
            raise ImportError(f"{module.__file__} lacks {missing}")
        print(f"ok {name}: {module.__file__}", flush=True)
    import step1c_weighted_asm
    from grpo_reference_preflight import SCORER_SHA
    if sha(step1c_weighted_asm.__file__) != SCORER_SHA:
        raise ValueError("Instruction scorer differs from the audited one")
    print("imports ok", flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("phase", choices=("check", "prepare", "prepare-from", "generate", "score", "summary"))
    parser.add_argument("--run", type=Path, required=True)
    for name in ("dataset-root", "example-suite", "seeds", "difftest", "adapter"):
        parser.add_argument("--" + name, type=Path)
    parser.add_argument("--source-run", type=Path, help="prepare-from: finished best-of run to copy seeds from")
    parser.add_argument("--prompt-dir", type=Path, help="prepare-from: folder of <pid>/prompt.txt to reuse")
    parser.add_argument("--split", default="validation", choices=("training", "validation"))
    parser.add_argument("--tensor-parallel", type=int, default=2)
    parser.add_argument("--chunk", type=int, default=25, help="Problems per vLLM batch (resume granularity)")
    parser.add_argument("--shard", type=int, default=0)
    parser.add_argument("--shards", type=int, default=1)
    args = parser.parse_args()
    if args.adapter is not None and str(args.adapter) == "none":
        args.adapter = None
    if args.phase not in ("summary", "check") and None in (args.dataset_root, args.example_suite, args.seeds,
                                            args.difftest):
        parser.error("prepare, generate and score need every input path")
    if args.phase == "prepare-from" and None in (args.source_run, args.prompt_dir):
        parser.error("prepare-from needs --source-run and --prompt-dir")
    {"check": check, "prepare": prepare, "prepare-from": prepare_from, "generate": generate, "score": score,
     "summary": summary}[args.phase](args)


if __name__ == "__main__":
    main()
