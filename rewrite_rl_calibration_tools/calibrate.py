"""Score shared rollouts for the correctness and optimization reward arms."""

import argparse
import os
import random
import subprocess
import tempfile
from collections import Counter
from pathlib import Path
from types import SimpleNamespace

import step1c_weighted_asm as scorer
from best_of_four_human_rewrite import verify_candidate
from calibrate_human_rewrite_grpo import reward, PROBLEMS, DRAWS, PROMPT_LIMIT, COMPLETION_LIMIT
from grpo_reference_preflight import SCORER_SHA, inputs, load, save, sha
from map_assembly import compile_candidates
from optimize_human_solutions import tested_build
from original_example_suite import load_suite, training_selection, verified_cases
from rewrite_assisted_tools.pilot import MODEL, REVISION, build_prompt
from sampled_rewrite_generation import generate_samples


def summarize(rows):
    all_candidates = [row for group in rows.values() for row in group]
    return {
        "groups": len(rows), "attempts": len(all_candidates),
        "correct_candidates": sum(row["correctness_reward"] == 1 for row in all_candidates),
        "verified_improvements": sum(row["full_reward"] > 1 for row in all_candidates),
        "groups_with_no_correct_candidate": sum(
            all(row["correctness_reward"] == -1 for row in group) for group in rows.values()),
        "groups_with_correctness_signal": sum(
            len({row["correctness_reward"] for row in group}) > 1 for group in rows.values()),
        "groups_with_full_reward_signal": sum(
            len({row["full_reward"] for row in group}) > 1 for group in rows.values()),
        "groups_with_optimization_signal_among_correct_candidates": sum(
            len({row["full_reward"] for row in group if row["correctness_reward"] == 1}) > 1
            for group in rows.values()),
        "statuses": dict(Counter(row["status"] for row in all_candidates)),
        "runtime_gates": dict(Counter(row.get("runtime_gate", "not_timed") for row in all_candidates)),
    }


def check_compiler(metadata):
    version = subprocess.check_output(["g++", "--version"], text=True).splitlines()[0]
    target = subprocess.check_output(["g++", "-dumpmachine"], text=True).strip()
    if ((version, target) != (metadata["compiler"]["version"], metadata["compiler"]["target"])
            or sha(Path(scorer.__file__)) != SCORER_SHA):
        raise ValueError("Use the audited NYU host GCC and instruction scorer")


def prepare(args, ranked, screened, pool, index, fingerprints, weights):
    args.run.mkdir(parents=True, exist_ok=False)
    (args.run / "seeds").mkdir()
    sampled = sorted(pool)
    random.Random(42).shuffle(sampled)
    records = {}
    for pid in sampled[:2 * PROBLEMS]:
        uses_higher_count = pid in screened
        record = screened[pid] if uses_higher_count else ranked[pid]
        source = (args.screen / "before" / f"{pid}.cpp" if uses_higher_count
                  else args.ranked / f"{pid}.seed.cpp")
        if sha(source) != record["seed_sha256"]:
            raise ValueError(f"Seed source changed: {pid}")
        saved = args.run / "seeds" / f"{pid}.cpp"
        saved.write_bytes(source.read_bytes())
        path = saved.with_suffix(".s")
        subprocess.run(["g++", *scorer.FLAGS, "-S", str(saved), "-o", str(path)], timeout=120, check=True)
        assembly = path.read_text()
        count = scorer.score_assembly(assembly, weights)[1]
        if count != record["seed_count"]:
            raise ValueError(f"Audited seed count did not reproduce: {pid}")
        statement = index[pid]["problem_statement"]
        program = saved.read_text()
        prompts = [{"assembly": "full", "prompt": build_prompt(statement, program, assembly, count)}]
        for variant in compile_candidates(saved, assembly):
            context = ("Selected excerpts from the original assembly. Other regions omitted.\n\n"
                       + variant["assembly"])
            prompts.append({"assembly": f"excerpts_{variant['width']}",
                            "prompt": build_prompt(statement, program, context, count)})
        records[pid] = {
            "seed_sha256": sha(saved), "seed_count": count, "prompt_options": prompts,
            "seed_source": "higher_count" if uses_higher_count else "fastest_ranked",
        }
    save(args.run / "pool.json", {**fingerprints, "pool_ids": sorted(pool), "candidates": records})
    print(f"Eligible RL pool: {len(pool)} problems. Prepared {len(records)} for token screening.", flush=True)


def choose(prompts, tokenizer):
    selected = {}
    for pid, row in prompts.items():
        for option in row["prompt_options"]:
            prompt = option["prompt"]
            chat = tokenizer.apply_chat_template([{"role": "user", "content": prompt}],
                                                 tokenize=False, add_generation_prompt=True)
            tokens = len(tokenizer(chat, verbose=False)["input_ids"])
            if tokens <= PROMPT_LIMIT:
                selected[pid] = {key: row[key] for key in ("seed_sha256", "seed_count", "seed_source")}
                selected[pid].update(retry_prompt=prompt, input_tokens=tokens, assembly=option["assembly"])
                break
        if len(selected) == PROBLEMS:
            return selected
    raise ValueError(f"Only {len(selected)} / {PROBLEMS} calibration prompts fit the token budget")


def evaluate(args, plan, index, suite, weights):
    meta = load(args.run / "trained/run_meta.json")
    plan_file = args.run / "calibration_plan.json"
    seeds = plan["seeds"]
    expected = {
        "revision_contexts_sha256": sha(plan_file), "adapter_weights_sha256": plan["adapter_sha256"],
        "validation_ids": sorted(seeds), "draws": DRAWS, "do_sample": True, "max_new_tokens": COMPLETION_LIMIT,
        "model": MODEL, "revision": REVISION, "temperature": 0.7, "top_p": 0.95,
    }
    if len(seeds) != PROBLEMS or any(meta.get(key) != value for key, value in expected.items()):
        raise ValueError("Calibration generations do not match the frozen plan")
    os.sched_setaffinity(0, {min(os.sched_getaffinity(0))})
    results = {}
    for pid, seed in seeds.items():
        source = args.run / "seeds" / f"{pid}.cpp"
        if sha(source) != seed["seed_sha256"]:
            raise ValueError(f"Seed changed: {pid}")
        cases = verified_cases(args.example_suite.parent, suite["problems"][pid])
        results[pid] = []
        with tempfile.TemporaryDirectory(prefix="rewrite-rl-calibration-") as tmp:
            work = Path(tmp)
            baseline, score = tested_build(source, work, "seed", cases, args.example_suite.parent,
                                           index[pid], weights)
            if baseline is None or score["weighted_instruction_count"] != seed["seed_count"]:
                raise ValueError(f"Verifier seed did not reproduce: {pid}")
            for draw in range(1, DRAWS + 1):
                scratch = work / f"sample-{draw}"
                scratch.mkdir()
                folder = args.run / "trained" / pid / f"sample-{draw}"
                result = verify_candidate(folder, pid, draw, seed, source, baseline, cases,
                                          scratch, index[pid], args.example_suite.parent, weights)
                result["full_reward"] = reward(result, seed["seed_count"])
                result["correctness_reward"] = 1 if result["full_reward"] >= 1 else -1
                results[pid].append(result)
        print(f"{pid}: correctness {[c['correctness_reward'] for c in results[pid]]}; "
              f"full {[round(c['full_reward'], 3) for c in results[pid]]}", flush=True)
    summary = summarize(results)
    output = args.run / "reward_calibration.json"
    save(output, {"summary": summary, "problems": results, "plan_sha256": sha(plan_file)})
    print(summary, flush=True)
    print(f"Saved {output}", flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("phase", choices=("prepare", "generate", "evaluate"))
    for name in ("dataset-root", "example-suite", "ranked", "screen", "sft", "review", "run"):
        parser.add_argument("--" + name, type=Path, required=True)
    args = parser.parse_args()
    index, _, _, metadata, audit = inputs(args.dataset_root, 1, 42)
    suite = load_suite(args.example_suite, audit)
    train_ids = set(training_selection(suite, 0, 42))
    ranked_file = args.ranked / "manifest.json"
    screen_file = args.screen / "rewrite_manifest.json"
    review_file = args.review / "pair_manifest.json"
    ranked, screen, review = load(ranked_file), load(screen_file), load(review_file)
    excluded = set(review["pairs"])
    pool = train_ids - excluded
    suite_hash = sha(args.example_suite)
    trained = load(args.sft / "training/sft_metadata.json")
    adapter = args.sft / "training/adapter"
    seen = set(trained["provenance"]["selected_training_ids"])
    if (len(train_ids) != 538 or len(excluded) != 182 or len(pool) != 356 or not excluded <= train_ids
            or set(ranked["problems"]) != train_ids or not set(screen["problems"]) <= train_ids
            or ranked["split"] != "training" or screen["split"] != "training" or screen["arm"] != "higher-count"
            or ranked["suite_sha256"] != suite_hash or screen["suite_sha256"] != suite_hash
            or screen["ranked_manifest_sha256"] != sha(ranked_file)
            or trained["status"] != "completed" or not trained["coverage"]["complete"]
            or not trained["adapter_parameters_changed"] or len(seen) != 167 or not seen <= excluded
            or trained["config"]["learning_rate"] != 2e-5
            or (trained["model"], trained["revision"]) != (MODEL, REVISION)
            or trained["provenance"]["review_manifest_sha256"] != sha(review_file)):
        raise ValueError("Expected the completed 2e-5 adapter and the disjoint 356-problem training pool")
    fingerprints = {
        "screen_sha256": sha(screen_file), "ranked_sha256": sha(ranked_file), "review_sha256": sha(review_file),
        "example_suite_sha256": suite_hash, "adapter_sha256": sha(adapter / "adapter_model.safetensors"),
    }
    weights = metadata["assembly"]["weights"]
    if args.phase in ("prepare", "evaluate"):
        check_compiler(metadata)
    if args.phase == "prepare":
        prepare(args, ranked["problems"], screen["problems"], pool, index, fingerprints, weights)
        return
    prepared_path = args.run / "pool.json"
    prepared = load(prepared_path)
    if (any(prepared[key] != value for key, value in fingerprints.items())
            or set(prepared["pool_ids"]) != pool or not set(prepared["candidates"]) <= pool):
        raise ValueError("Prepared calibration pool did not match its audited inputs")
    plan_path = args.run / "calibration_plan.json"
    if args.phase == "generate":
        from transformers import AutoTokenizer

        tokenizer = AutoTokenizer.from_pretrained(MODEL, revision=REVISION, local_files_only=True)
        seeds = choose(prepared["candidates"], tokenizer)
        save(plan_path, {**fingerprints, "seeds": seeds, "pool_sha256": sha(prepared_path)})
        cfg = SimpleNamespace(method="trained", model=MODEL, revision=REVISION, adapter=adapter, draws=DRAWS,
                              max_new_tokens=COMPLETION_LIMIT, revision_contexts=seeds,
                              revision_contexts_sha256=sha(plan_path))
        generate_samples(cfg, sorted(seeds), audit, args.run)
        return
    plan = load(plan_path)
    if (any(plan[key] != value for key, value in fingerprints.items()) or plan["pool_sha256"] != sha(prepared_path)
            or not set(plan["seeds"]) <= set(prepared["candidates"])):
        raise ValueError("Calibration plan changed")
    evaluate(args, plan, index, suite, weights)


if __name__ == "__main__":
    main()
