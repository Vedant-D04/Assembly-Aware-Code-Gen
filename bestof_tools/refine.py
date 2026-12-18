"""Compiler-feedback refinement: one more attempt per answer, told what the compiler, tests and counter said.

Used two ways:
  * training split: harvest. Wins found after feedback become chosen answers for the *single-shot* prompt in
    the next DPO round (expert iteration), so the trained model learns to get there without the loop.
  * validation split: an inference-time result (supporting evidence only; the headline is single-shot greedy).

Phases (same paths and flags as bestof.py; run through run_bestof.sh as refine-<phase>)
  prepare   host CPU. Reads a scored best-of-8 run or an earlier refine round (--source). Per problem it keeps up
            to --per-problem distinct answers, best first: the cheapest real win (asked to go lower), then
            correct answers that did not win (unchanged, raised, too slow, failed hidden tests), then wrong
            answers, then compile errors. Each gets a feedback prompt: the original prompt, the previous answer,
            and what the verifier found.
  generate  vLLM container. One sampled answer per feedback prompt (temperature 0.7, top-p 0.95).
  score     host CPU, array. The frozen verifier against the same seed, plus the human-agreement tests.
  summary   host CPU. Problems with a real win before and after this round, and what each kind of answer became.
"""

import argparse
import os
import statistics
import sys
import tempfile
import time
from collections import Counter
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import bestof  # noqa: E402

REFINE_PROMPT_LIMIT = 6144
REFINE_COMPLETION_LIMIT = 2048
RUNTIME_BOUND = float(os.environ.get("DPO_RUNTIME_BOUND", "1.025"))
CORRECT_NOT_WIN = ("weighted_count_unchanged", "weighted_count_increased", "no_patch")
PROFILE_INSTRUCTION = ("Write a faster version that executes fewer instructions on large inputs. Keep the output "
                       "identical for every valid input. Focus on the hot lines: if the work grows faster than the "
                       "input, use a better algorithm or data structure; otherwise make the hot loops and input/output "
                       "cheaper. Return only the complete C++17 program in one cpp code block.")
INSTRUCTION = ("Write an improved version. Keep the output identical for every valid input, keep runtime within "
               "2.5% of the starting program, and make the weighted count lower than the starting count. "
               "Return only the complete C++17 program in one cpp code block.")


def real_win(row):
    """Same rule as dpo.is_real_win (kept here so generate needs no host modules)."""
    interval = row.get("paired_interval_95") or [None, None]
    return (bestof.is_win(row) and bestof.passes_strong(row) and interval[1] is not None
            and interval[1] <= RUNTIME_BOUND)


def item_seed(pid, round_number, slot):
    return 7 + int(pid[1:]) + round_number * 1_000_000 + slot * 1000


def fmt(count):
    return f"{count:g}"


def feedback(row, seed_count, difftest_ready):
    """What the verifier found, in plain words. None means the answer is not worth a retry."""
    status = row.get("status")
    count = row.get("weighted_count")
    strong = row.get("strong") or {}
    hidden_fail = difftest_ready and bestof.passes_originals(row) and not bestof.passes_strong(row)
    if real_win(row):
        return (f"It is correct and its weighted count fell from {fmt(seed_count)} to {fmt(count)}. "
                f"Lower the count further without changing behavior or slowing it down.")
    if hidden_fail:
        first = strong.get("first_failure") or {}
        detail = f" ({first.get('kind') or first.get('status')})" if isinstance(first, dict) and first else ""
        return ("It passes the sample tests but disagrees with accepted solutions on a hidden test" + detail +
                ". Fix the behavior first, then keep the count below " + fmt(seed_count) + ".")
    if status == "verified_improvement":  # cleared the gate but not the stricter 1.025 upper bound
        return (f"Its weighted count fell from {fmt(seed_count)} to {fmt(count)}, but its runtime is not clearly "
                f"within 2.5% of the starting program. Keep the lower count and avoid slower constructs.")
    if status in ("weighted_count_unchanged", "no_patch"):
        return (f"It is correct, but its weighted count is still {fmt(seed_count)}: nothing changed in the "
                f"compiled code. Make a change that removes instructions from the hot path.")
    if status == "weighted_count_increased":
        return (f"It is correct, but its weighted count rose from {fmt(seed_count)} to {fmt(count)}. "
                f"Undo what added instructions and find a change that lowers it.")
    if row.get("wall_time_ratio") is not None:
        return (f"Its weighted count fell from {fmt(seed_count)} to {fmt(count)}, but it ran "
                f"{100 * (row['wall_time_ratio'] - 1):.1f}% slower than the starting program. Keep runtime "
                f"within 2.5%.")
    if status == "original_example_fail":
        bad = [e for e in row.get("examples", []) if e.get("status") != "sample_pass"]
        what = f"sample test {bad[0].get('number', '')} ({bad[0].get('status')})" if bad else "a sample test"
        return f"It compiled but failed {what}. Fix the behavior first."
    if status == "compile_error":
        error = (row.get("compiler_error") or "").strip()[:1200]
        return "It did not compile." + (f" Compiler output:\n{error}" if error else "")
    if status in ("timing_recheck_failed", "cleanup_failed"):
        return "It failed when re-run during timing. Fix the behavior first."
    return None


def tier(row, difftest_ready):
    if real_win(row):
        return 0
    if bestof.passes_originals(row):
        return 1
    if row.get("status") in ("original_example_fail", "timing_recheck_failed", "cleanup_failed"):
        return 2
    return 3


def source_answers(source, pid):
    """(folder, score row, original single-shot prompt, seed run) for every scored answer of a source run."""
    score = bestof.load(source / "scores" / f"{pid}.json")
    if (source / "refine.json").exists():
        plan = bestof.load(source / "refine.json")
        items = plan["items"].get(pid, [])
        return [(source / "cand" / pid / item["key"], row, item["original_prompt"])
                for item, row in zip(items, score["candidates"])], score, Path(plan["seed_run"])
    plan = bestof.load(source / "plan.json")
    return [(folder, row, plan["problems"][pid]["retry_prompt"])
            for (_, _, folder), row in zip(bestof.candidate_folders(source, pid), score["candidates"])], score, source


def source_meta(source):
    if (source / "refine.json").exists():
        plan = bestof.load(source / "refine.json")
        return plan, plan["round"], Path(plan["seed_run"]), plan["adapter_sha256"], set(plan["prior_win_ids"])
    prepared = bestof.load(source / "prepared.json")
    return bestof.load(source / "plan.json"), 0, source, prepared["adapter_sha256"], set()


def prepare(args):
    source = args.source
    plan, previous, seed_run, adapter_sha, prior = source_meta(source)
    if bestof.fingerprints(args)["adapter_sha256"] != adapter_sha:
        raise ValueError("Refine with the same adapter that wrote the source answers")
    split = bestof.load(seed_run / "prepared.json")["split"]
    if split not in ("training", "validation"):
        raise ValueError("The evaluation split stays reserved")
    seed_plan = bestof.load(seed_run / "plan.json")
    ids = sorted(seed_plan["problems"])
    missing = [pid for pid in ids if not (source / "scores" / f"{pid}.json").exists()]
    if missing:
        raise ValueError(f"{len(missing)} problems are not scored in {source}, e.g. {missing[:5]}")
    round_number = previous + 1
    items, wins_before, kinds = {}, set(prior), Counter()
    if getattr(args, "profile", None):
        # Execution-profile feedback (scaletest_tools/scaletest.py profile): the answers and notes come from there.
        for pid in ids:
            answers, score, _ = source_answers(source, pid)
            by_folder = {str(folder): (row, original) for folder, row, original in answers}
            for folder, row, original in answers:
                if real_win(row):
                    wins_before.add(pid)
            path = args.profile / f"{pid}.json"
            if not path.exists():
                continue
            chosen = []
            for entry in bestof.load(path).get("items", []):
                row, original = by_folder[entry["parent"]]
                text = (Path(entry["parent"]) / "solution.cpp").read_text()
                prompt = (f"{original}\n\nYour previous answer:\n```cpp\n{text.strip()}\n```\n\n"
                          f"Feedback from running it on large inputs:\n{entry['note']}\n\n{PROFILE_INSTRUCTION}")
                slot = len(chosen)
                t = tier(row, score["difftest_ready"])
                chosen.append({"key": f"r{round_number}-{slot}", "slot": slot, "prompt": prompt,
                               "original_prompt": original, "parent": entry["parent"],
                               "parent_status": row.get("status"), "parent_tier": t,
                               "parent_count": row.get("weighted_count"),
                               "sample_seed": item_seed(pid, round_number, slot)})
                kinds[t] += 1
            if chosen:
                items[pid] = chosen
    for pid in ([] if getattr(args, "profile", None) else ids):
        answers, score, _ = source_answers(source, pid)
        ready = score["difftest_ready"]
        seed_count = score["seed_count"]
        ranked, seen = [], set()
        for folder, row, original in answers:
            if real_win(row):
                wins_before.add(pid)
            path = folder / "solution.cpp"
            if not path.exists() or row.get("status") == "response_truncated":
                continue
            text = path.read_text()
            if text in seen:
                continue
            seen.add(text)
            note = feedback(row, seed_count, ready)
            if note is None:
                continue
            ranked.append((tier(row, ready), row.get("weighted_count") or float("inf"), str(folder), text, note,
                           row, original))
        ranked.sort(key=lambda r: r[:3])
        chosen, wins_taken = [], 0
        for t, _, folder, text, note, row, original in ranked:
            if len(chosen) == args.per_problem:
                break
            if t == 0:
                if wins_taken:
                    continue
                wins_taken += 1
            prompt = (f"{original}\n\nYour previous answer:\n```cpp\n{text.strip()}\n```\n\n"
                      f"Feedback from compiling, testing and counting it:\n{note}\n\n{INSTRUCTION}")
            slot = len(chosen)
            chosen.append({"key": f"r{round_number}-{slot}", "slot": slot, "prompt": prompt,
                           "original_prompt": original, "parent": folder, "parent_status": row.get("status"),
                           "parent_tier": t, "parent_count": row.get("weighted_count"),
                           "sample_seed": item_seed(pid, round_number, slot)})
            kinds[t] += 1
        if chosen:
            items[pid] = chosen
    args.run.mkdir(parents=True, exist_ok=False)
    refine = {**bestof.fingerprints(args), "round": round_number,
              "feedback": "execution_profile" if getattr(args, "profile", None) else "compiler_tests_count", "source": str(source), "seed_run": str(seed_run),
              "split": split, "per_problem": args.per_problem, "prior_win_ids": sorted(wins_before),
              "seed_sha256": {pid: seed_plan["problems"][pid]["seed_sha256"] for pid in ids},
              "seed_count": {pid: seed_plan["problems"][pid]["seed_count"] for pid in ids}, "items": items}
    bestof.save(args.run / "refine.json", refine)
    print(f"Round {round_number} on {split}: {sum(map(len, items.values()))} feedback prompts for {len(items)} "
          f"problems; parents by tier (0 win, 1 correct, 2 wrong, 3 no compile) {dict(sorted(kinds.items()))}; "
          f"{len(wins_before)}/{len(ids)} problems already have a real win", flush=True)


def generate(args):
    import vllm
    from transformers import AutoTokenizer, GenerationConfig
    from vllm.lora.request import LoRARequest

    refine = bestof.load(args.run / "refine.json")
    if refine["adapter_sha256"] != bestof.fingerprints(args)["adapter_sha256"]:
        raise ValueError("Adapter changed since prepare")
    if args.adapter:
        bestof.check_adapter(args.adapter)
    tokenizer = AutoTokenizer.from_pretrained(bestof.MODEL, revision=bestof.REVISION, local_files_only=True)
    defaults = GenerationConfig.from_pretrained(bestof.MODEL, revision=bestof.REVISION, local_files_only=True)
    repetition = float(getattr(defaults, "repetition_penalty", None) or 1.0)
    eos = defaults.eos_token_id
    stops = sorted(set(eos if isinstance(eos, list) else [eos]) - {None})
    todo = [(pid, item) for pid, rows in sorted(refine["items"].items()) for item in rows
            if not (args.run / "cand" / pid / item["key"] / "generation.json").exists()]
    if not todo:
        print("All refinements already recorded", flush=True)
        return
    engine = vllm.LLM(model=bestof.MODEL, revision=bestof.REVISION, tokenizer_revision=bestof.REVISION,
                      dtype="bfloat16", tensor_parallel_size=args.tensor_parallel,
                      max_model_len=REFINE_PROMPT_LIMIT + REFINE_COMPLETION_LIMIT, gpu_memory_utilization=0.90,
                      seed=42, generation_config="vllm",
                      **(dict(enable_lora=True, max_loras=1, max_lora_rank=8) if args.adapter else {}))
    lora = (LoRARequest("adapter-" + refine["adapter_sha256"][:12], 1, str(args.adapter)) if args.adapter else None)
    common = dict(max_tokens=REFINE_COMPLETION_LIMIT, repetition_penalty=repetition, stop_token_ids=stops)
    step = args.chunk * 4
    for start in range(0, len(todo), step):
        chunk = todo[start:start + step]
        prompts, params, targets = [], [], []
        for pid, item in chunk:
            folder = args.run / "cand" / pid / item["key"]
            chat = tokenizer.apply_chat_template([{"role": "user", "content": item["prompt"]}],
                                                 tokenize=False, add_generation_prompt=True)
            ids = tokenizer(chat, verbose=False)["input_ids"]
            if len(ids) > REFINE_PROMPT_LIMIT:
                folder.mkdir(parents=True, exist_ok=True)
                (folder / "prompt.txt").write_text(item["prompt"])
                bestof.save(folder / "generation.json", {"problem_id": pid, "status": "prompt_too_long",
                                                         "input_tokens": len(ids), "generated_tokens": 0})
                continue
            prompts.append({"prompt_token_ids": ids})
            params.append(vllm.SamplingParams(temperature=bestof.TEMPERATURE, top_p=bestof.TOP_P, top_k=-1,
                                              seed=item["sample_seed"], **common))
            targets.append((pid, item, len(ids)))
        started = time.perf_counter()
        outputs = engine.generate(prompts, params, lora_request=lora, use_tqdm=False) if prompts else []
        for (pid, item, tokens), result in zip(targets, outputs):
            bestof.write_candidate(args.run / "cand" / pid / item["key"], pid, "refine", item["prompt"], tokens,
                                   result.outputs[0])
        print(f"Refined {len(targets)} answers [{start + len(chunk)}/{len(todo)}] in "
              f"{time.perf_counter() - started:.0f}s", flush=True)


def score(args):
    from ablate_sampled_endl import replace_endl
    from best_of_four_human_rewrite import verify_candidate
    from optimize_human_solutions import tested_build
    from original_example_suite import verified_cases
    sys.path.append(str(bestof.PROJECT / "difftest_tools"))
    from difftest import check_program

    index, suite, metadata, _, _ = bestof.host_inputs(args)
    weights = metadata["assembly"]["weights"]
    refine = bestof.load(args.run / "refine.json")
    seed_run = Path(refine["seed_run"])
    difftest = bestof.load(args.difftest / "manifest.json")
    os.sched_setaffinity(0, {min(os.sched_getaffinity(0))})
    out = args.run / "scores"
    out.mkdir(exist_ok=True)
    suite_root = args.example_suite.parent
    ids = sorted(refine["seed_count"])[args.shard::args.shards]
    for number, pid in enumerate(ids, 1):
        target = out / f"{pid}.json"
        if target.exists():
            continue
        source = seed_run / "seeds" / f"{pid}.cpp"
        if bestof.sha(source) != refine["seed_sha256"][pid]:
            raise ValueError(f"Seed changed: {pid}")
        seed_count = refine["seed_count"][pid]
        cases = verified_cases(suite_root, suite["problems"][pid])
        entry = difftest["problems"].get(pid)
        ready = entry is not None and entry.get("status") == "ready"
        record = {"problem_id": pid, "seed_count": seed_count, "difftest_ready": ready, "candidates": []}
        items = refine["items"].get(pid, [])
        if items:
            with tempfile.TemporaryDirectory(prefix="refine-score-") as tmp:
                work = Path(tmp)
                baseline, built = tested_build(source, work, "seed", cases, suite_root, index[pid], weights)
                if baseline is None or built["weighted_instruction_count"] != seed_count:
                    raise ValueError(f"Seed did not reproduce: {pid}")
                skip = frozenset()
                if ready:
                    seed_dir = work / "seed-strong"
                    seed_dir.mkdir()
                    failed = check_program(source, entry, args.difftest, seed_dir).get("failed_tests", [])
                    skip = frozenset(name for name in failed if name.startswith("generated-"))
                for item in items:
                    folder = args.run / "cand" / pid / item["key"]
                    scratch = work / item["key"]
                    scratch.mkdir()
                    seed = {"retry_prompt": item["prompt"], "seed_count": seed_count}
                    result = verify_candidate(folder, pid, 0, seed, source, baseline, cases, scratch, index[pid],
                                              suite_root, weights)
                    result.update(key=item["key"], parent_status=item["parent_status"], parent_tier=item["parent_tier"])
                    if ready and result.get("passes_original_examples") and (folder / "solution.cpp").exists():
                        text = (folder / "solution.cpp").read_text()
                        result["strong"] = bestof.strong_check(check_program, text, entry, args.difftest, scratch, skip)
                        cleaned, edits = replace_endl(text)
                        if result["status"] == "verified_improvement" and edits:
                            result["strong_scored_program"] = bestof.strong_check(check_program, cleaned, entry,
                                                                                  args.difftest, scratch, skip)
                    result["real_win"] = real_win(result)
                    record["candidates"].append(result)
        bestof.save(target, record)
        print(f"[{number}/{len(ids)}] {pid}: {Counter(c['status'] for c in record['candidates'])}", flush=True)


def summary(args):
    refine = bestof.load(args.run / "refine.json")
    ids = sorted(refine["seed_count"])
    missing = [pid for pid in ids if not (args.run / "scores" / f"{pid}.json").exists()]
    if missing:
        raise SystemExit(f"{len(missing)} problems are not scored yet, e.g. {missing[:5]}")
    before = set(refine["prior_win_ids"])
    new_wins, transitions, reductions = set(), Counter(), []
    names = {0: "win", 1: "correct_no_win", 2: "wrong", 3: "no_compile"}
    for pid in ids:
        score = bestof.load(args.run / "scores" / f"{pid}.json")
        best = None
        for row in score["candidates"]:
            after = "win" if row["real_win"] else ("correct_no_win" if bestof.passes_originals(row) else "failed")
            transitions[f"{names[row['parent_tier']]} -> {after}"] += 1
            if row["real_win"]:
                new_wins.add(pid)
                best = max(best or 0, row["count_reduction_percent"])
        if best is not None:
            reductions.append(best)
    after = before | new_wins
    report = {"round": refine["round"], "split": refine["split"], "problems": len(ids),
              "feedback_prompts": sum(map(len, refine["items"].values())),
              "problems_with_real_win_before": len(before), "problems_with_real_win_this_round": len(new_wins),
              "newly_won_problems": len(new_wins - before), "problems_with_real_win_after": len(after),
              "median_best_reduction_this_round_percent": statistics.median(reductions) if reductions else None,
              "transitions": dict(sorted(transitions.items()))}
    bestof.save(args.run / "refine_summary.json", report)
    print(bestof.json.dumps(report, indent=1), flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("phase", choices=("prepare", "generate", "score", "summary"))
    parser.add_argument("--run", type=Path, required=True, help="This refine round's folder")
    parser.add_argument("--source", type=Path, help="prepare: scored best-of-8 run or earlier refine round")
    for name in ("dataset-root", "example-suite", "seeds", "difftest", "adapter"):
        parser.add_argument("--" + name, type=Path)
    parser.add_argument("--split", default="validation", choices=("training", "validation"))
    parser.add_argument("--per-problem", type=int, default=4)
    parser.add_argument("--profile", type=Path, help="prepare: scaletest profile-<run> folder (execution-profile feedback)")
    parser.add_argument("--tensor-parallel", type=int, default=2)
    parser.add_argument("--chunk", type=int, default=25)
    parser.add_argument("--shard", type=int, default=0)
    parser.add_argument("--shards", type=int, default=1)
    args = parser.parse_args()
    if args.adapter is not None and str(args.adapter) == "none":
        args.adapter = None
    if args.phase == "prepare" and args.source is None:
        parser.error("prepare needs --source")
    {"prepare": prepare, "generate": generate, "score": score, "summary": summary}[args.phase](args)


if __name__ == "__main__":
    main()
