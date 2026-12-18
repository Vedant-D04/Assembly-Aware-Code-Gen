#!/usr/bin/env python3
"""Step 4: preference training (DPO plus an NLL term) from the step 3 adapter.

Phases
  pack     Mac. Zip the lowest weighted-count accepted human per training and validation problem, as
           recorded by the Qwen 14B baseline comparison (data/qwen14b_baseline/comparison.csv).
           The evaluation split is left out. Validation humans are only checked, as a ceiling for
           the validation results; they never enter training.
  humans   NYU CPU, array. For each problem of a scored best-of-8 run (training or validation), verify human candidates
           (the lowest-count human plus the difftest humans) against that problem's seed with the
           same checks as a model sample: original examples, weighted count, runtime gate, and the
           human-agreement tests. One file per problem in OUT/humans/.
  train    NYU GPU (GRPO overlay, one A100). Build preference pairs, then train.

Pairs, per training problem
  chosen    the lowest-count real win: verified improvement over the seed, passes the human-agreement
            tests, upper bound of the paired runtime ratio interval at most 1.01. Taken from the model's
            own samples or from the verified humans, whichever is cheaper.
  rejected  up to --direction-pairs model samples that pass the human-agreement tests but raise the
            weighted count (teaches direction), plus up to --correctness-pairs samples that fail the
            original examples, do not compile, or fail the human-agreement tests (protects correctness).
  Both answers are written as one ```cpp block, so the preference is about the code alone.
  Each prompt plus answer must fit --token-cap tokens (4,096, the SFT cap).

Loss, per pair (policy pi, frozen reference = the step 3 adapter before any update)
  z = beta * ((log pi(c) - log ref(c)) - (log pi(r) - log ref(r)))
  loss = -log sigmoid(z) + alpha * mean token NLL of the chosen answer
The step 3 LoRA itself keeps training, so vLLM still sees one rank-8 adapter. Chosen and rejected run
as separate single-sequence passes (the DPO gradient weight is computed first without gradients), so
peak memory matches the SFT runs on one A100 40 GB.
"""

import argparse
import csv
import hashlib
import json
import math
import os
import random
import sys
import tempfile
import time
import zipfile
from collections import Counter
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import bestof  # noqa: E402

RUNTIME_BOUND = float(os.environ.get("DPO_RUNTIME_BOUND", "1.025"))  # the verifier gate (HUMAN_RUNTIME_THRESHOLD)
CORRECTNESS_FAIL = ("original_example_fail", "compile_error")


def statement_of(rewrite_prompt):
    """The problem statement inside a bestof rewrite prompt (bestof_pilot.build_prompt layout)."""
    start = rewrite_prompt.index("Problem statement:\n") + len("Problem statement:\n")
    return rewrite_prompt[start:rewrite_prompt.index("\n\nStarting count:", start)]


def code_block(code):
    return f"```cpp\n{code.strip()}\n```"


def is_real_win(row):
    interval = row.get("paired_interval_95") or [None, None]
    return (bestof.is_win(row) and bestof.passes_strong(row) and interval[1] is not None
            and interval[1] <= RUNTIME_BOUND)


# ---------------------------------------------------------------------------
# pack (Mac)


def pack(args):
    training = set(Path(args.training_ids).read_text().split())
    validation = set(Path(args.validation_ids).read_text().split())
    split_of = {**{pid: "training" for pid in training}, **{pid: "validation" for pid in validation}}
    rows = list(csv.DictReader(open(args.comparison)))
    output = Path(args.output)
    if output.exists():
        raise SystemExit(f"Refusing to overwrite {output}")
    manifest = {"source": "qwen14b_baseline comparison.csv human_best_submission_id",
                "comparison_sha256": bestof.sha(args.comparison), "evaluation_split_excluded": True,
                "problems": {}}
    with zipfile.ZipFile(output, "w", zipfile.ZIP_DEFLATED) as archive:
        for row in sorted(rows, key=lambda r: r["problem_id"]):
            pid, sid = row["problem_id"], row["human_best_submission_id"]
            if pid not in split_of or not sid:
                continue
            source = Path(args.codenet_root) / f"Project_CodeNet/data/{pid}/C++/{sid}.cpp"
            data = source.read_bytes()
            archive.writestr(f"dpo_humans/Project_CodeNet/data/{pid}/C++/{sid}.cpp", data)
            manifest["problems"][pid] = {"split": split_of[pid], "submission_id": sid, "sha256": hashlib.sha256(data).hexdigest(),
                                         "baseline_weighted_count": float(row["human_best_weighted_count"])}
        archive.writestr("dpo_humans/manifest.json", json.dumps(manifest, indent=2, sort_keys=True) + "\n")
    print(f"Packed {len(manifest['problems'])} lowest-count humans into {output}: "
          f"{dict(Counter(r['split'] for r in manifest['problems'].values()))}")
    print(f"SHA-256 {bestof.sha(output)}")


# ---------------------------------------------------------------------------
# humans (NYU CPU)


def human_candidates(pid, args):
    """Lowest-count human first, then the difftest humans; duplicates by content are dropped."""
    out, seen = [], set()
    low = bestof.load(args.min_humans / "manifest.json")["problems"].get(pid)
    if low:
        out.append(("lowest_count", low["submission_id"],
                    args.min_humans / f"Project_CodeNet/data/{pid}/C++/{low['submission_id']}.cpp", low["sha256"]))
    diff = bestof.load(args.diff_humans / "humans.json")["problems"].get(pid, {})
    for human in diff.get("humans", []):
        out.append(("difftest", human["submission_id"],
                    args.diff_humans / f"Project_CodeNet/data/{pid}/C++/{human['submission_id']}.cpp", human["sha256"]))
    unique = []
    for kind, sid, path, digest in out:
        if bestof.sha(path) != digest:
            raise ValueError(f"Human source changed: {path}")
        text = path.read_text(errors="replace")
        if text in seen:
            continue
        seen.add(text)
        unique.append((kind, sid, text, digest))
    return unique


def humans(args):
    from ablate_sampled_endl import replace_endl
    from mine_local_optimization_patches import check_patch
    from optimize_human_solutions import tested_build
    from original_example_suite import verified_cases
    sys.path.append(str(bestof.PROJECT / "difftest_tools"))
    from difftest import check_program

    index, suite, metadata, _, _ = bestof.host_inputs(args)
    weights = metadata["assembly"]["weights"]
    run = args.bestof_run
    prepared, plan = bestof.load(run / "prepared.json"), bestof.load(run / "plan.json")
    split = prepared.get("split")
    if split not in ("training", "validation"):
        raise ValueError("The evaluation split stays reserved")
    difftest = bestof.load(args.difftest / "manifest.json")
    os.sched_setaffinity(0, {min(os.sched_getaffinity(0))})
    out = args.out / "humans"
    out.mkdir(parents=True, exist_ok=True)
    suite_root = args.example_suite.parent
    ids = sorted(plan["problems"])[args.shard::args.shards]
    for number, pid in enumerate(ids, 1):
        target = out / f"{pid}.json"
        if target.exists():
            continue
        if suite["problems"][pid].get("split") != split:
            raise ValueError(f"{pid} is not in the {split} split")
        seed = plan["problems"][pid]
        source = run / "seeds" / f"{pid}.cpp"
        if bestof.sha(source) != seed["seed_sha256"]:
            raise ValueError(f"Seed changed: {pid}")
        seed_text = source.read_text()
        cases = verified_cases(suite_root, suite["problems"][pid])
        entry = difftest["problems"].get(pid)
        ready = entry is not None and entry.get("status") == "ready"
        record = {"problem_id": pid, "seed_count": seed["seed_count"], "difftest_ready": ready, "candidates": []}
        with tempfile.TemporaryDirectory(prefix="dpo-humans-") as tmp:
            work = Path(tmp)
            baseline, built = tested_build(source, work, "seed", cases, suite_root, index[pid], weights)
            if baseline is None or built["weighted_instruction_count"] != seed["seed_count"]:
                raise ValueError(f"Seed did not reproduce: {pid}")
            skip = frozenset()
            if ready:
                seed_dir = work / "seed-strong"
                seed_dir.mkdir()
                failed = check_program(source, entry, args.difftest, seed_dir).get("failed_tests", [])
                skip = frozenset(name for name in failed if name.startswith("generated-"))
            for number_h, (kind, sid, text, digest) in enumerate(human_candidates(pid, args)):
                folder = work / f"human-{number_h}"
                folder.mkdir()
                (folder / "solution.cpp").write_text(text)
                bestof.save(folder / "generation.json", {"status": "generated", "generated_tokens": 0,
                                                          "input_tokens": 0,
                                                          "source_sha256": bestof.sha(folder / "solution.cpp")})
                scratch = work / f"scratch-{number_h}"
                scratch.mkdir()
                result, _ = check_patch(folder, seed_text, baseline, seed["seed_count"], cases, suite_root,
                                        scratch, index[pid], weights)
                result.update(kind=kind, submission_id=sid, original_sha256=digest)
                if ready and result.get("passes_original_examples"):
                    result["strong"] = bestof.strong_check(check_program, text, entry, args.difftest, scratch, skip)
                    cleaned, edits = replace_endl(text)
                    if result["status"] == "verified_improvement" and edits:
                        result["strong_scored_program"] = bestof.strong_check(check_program, cleaned, entry,
                                                                              args.difftest, scratch, skip)
                result["real_win"] = is_real_win(result)
                record["candidates"].append(result)
        bestof.save(target, record)
        wins = sum(c["real_win"] for c in record["candidates"])
        print(f"[{number}/{len(ids)}] {pid}: {Counter(c['status'] for c in record['candidates'])}; real wins {wins}",
              flush=True)


def ceiling(args):
    """Compare verified human wins with the model's wins on the same seeds (no compiling)."""
    import statistics
    run = args.bestof_run
    plan = bestof.load(run / "plan.json")
    rows, missing = {}, []
    for pid in sorted(plan["problems"]):
        h, m = args.out / "humans" / f"{pid}.json", run / "scores" / f"{pid}.json"
        if not h.exists() or not m.exists():
            missing.append(pid)
            continue
        rows[pid] = (bestof.load(h), bestof.load(m))
    if missing:
        raise ValueError(f"{len(missing)} problems lack human checks or scores: {missing[:5]}")

    def best(cands):
        wins = [c["count_reduction_percent"] for c in cands if is_real_win(c)]
        return max(wins) if wins else None

    report = {"problems": len(rows), "human_status": Counter(), "lowest_count_human_status": Counter()}
    sets = {"human": set(), "lowest_count_human": set(), "greedy": set(), "best_of_8": set()}
    reductions = {k: [] for k in sets}
    for pid, (human, model) in rows.items():
        for c in human["candidates"]:
            report["human_status"][c["status"]] += 1
            if c["kind"] == "lowest_count":
                report["lowest_count_human_status"][c["status"]] += 1
        options = {"human": human["candidates"],
                   "lowest_count_human": [c for c in human["candidates"] if c["kind"] == "lowest_count"],
                   "greedy": model["candidates"][:1], "best_of_8": model["candidates"][1:]}
        for key, cands in options.items():
            value = best(cands)
            if value is not None:
                sets[key].add(pid)
                reductions[key].append(value)
    report.update({f"real_wins_{k}": len(v) for k, v in sets.items()})
    report["median_best_reduction_percent"] = {k: statistics.median(v) if v else None for k, v in reductions.items()}
    report["human_only"] = len(sets["human"] - sets["best_of_8"] - sets["greedy"])
    report["model_only"] = len((sets["best_of_8"] | sets["greedy"]) - sets["human"])
    report["either"] = len(sets["human"] | sets["best_of_8"] | sets["greedy"])
    report["human_status"] = dict(report["human_status"].most_common())
    report["lowest_count_human_status"] = dict(report["lowest_count_human_status"].most_common())
    bestof.save(args.out / "ceiling.json", report)
    print(json.dumps(report, indent=1), flush=True)


# ---------------------------------------------------------------------------
# pairs and training (NYU GPU)


def build_pairs(args, tokenizer):
    from sft_data import encode_reference

    run = args.bestof_run
    prepared, plan = bestof.load(run / "prepared.json"), bestof.load(run / "plan.json")
    if prepared.get("split") != "training":
        raise ValueError("Preference data must come from the training split")
    pairs, report = [], {}
    dynamic = getattr(args, "dynamic_pool", None)
    win_ratio = getattr(args, "dynamic_win_ratio", 0.98)

    def fits(pid, prompt, answer):
        record = {"problem_id": pid, "prompt": prompt, "solution": answer}
        return len(encode_reference(tokenizer, record, 10 ** 9)["input_ids"]) <= args.token_cap

    for pid in sorted(plan["problems"]):
        humans_dir = getattr(args, "humans_dir", None) or args.out / "humans"
        score_path, human_path = run / "scores" / f"{pid}.json", humans_dir / f"{pid}.json"
        if not score_path.exists() or not human_path.exists():
            raise ValueError(f"Missing scores or human checks for {pid}")
        score, human = bestof.load(score_path), bestof.load(human_path)
        if human.get("seed_count", score["seed_count"]) != score["seed_count"]:
            raise ValueError(f"Human checks were made against a different seed: {pid}")
        prompt = plan["problems"][pid]["retry_prompt"]
        chosen_pool, direction, unchanged, correctness, static_only = [], [], [], [], []
        texts = set()
        pool_record = None
        if dynamic:
            pool_path = dynamic / "pool" / f"{pid}.json"
            pool_record = bestof.load(pool_path) if pool_path.exists() else {"status": "missing"}
            if pool_record.get("status") != "scored":
                report[pid] = {"status": f"no_large_tests ({pool_record.get('status')})"}
                continue

        def dynamic_entry(text):
            return pool_record["programs"].get(hashlib.sha256(text.encode()).hexdigest())

        def dynamic_ratio(text):
            entry = dynamic_entry(text)
            if not entry or entry.get("verdict") not in ("survives", "not_cheaper_at_scale"):
                return None
            return (entry.get("instruction_ratio") or {}).get(str(pool_record["top_scale"]))

        def classify(text, source, row):
            """Static labels by default; with --dynamic-pool, strong-correct programs are labelled by executed
            instructions on the large tests relative to the seed."""
            if dynamic and bestof.passes_strong(row):
                entry = dynamic_entry(text)
                if entry is None or entry.get("verdict") == "not_rebuilt":
                    return
                verdict = entry.get("verdict")
                ratio = (entry.get("instruction_ratio") or {}).get(str(pool_record["top_scale"]))
                source = {**source, "instruction_ratio": ratio, "verdict": verdict}
                if verdict in ("fails_large_input", "wrong_on_large_input"):
                    correctness.append((text, source))
                elif verdict == "complexity_regression":
                    direction.append((text, source))
                elif ratio is not None and ratio <= win_ratio:
                    chosen_pool.append((ratio, text, source))
                elif ratio is not None:  # no real gain (above the win ratio)
                    (static_only if bestof.is_win(row) else direction).append((text, source))
                return
            if not dynamic and is_real_win(row):
                chosen_pool.append((row["weighted_count"], text, source))
            elif not dynamic and bestof.passes_strong(row) and row["status"] == "weighted_count_increased":
                direction.append((text, source))
            elif row["status"] in ("weighted_count_unchanged", "no_patch") and bestof.passes_originals(row):
                unchanged.append((text, source))
            elif row["status"] in CORRECTNESS_FAIL or (score["difftest_ready"] and bestof.passes_originals(row)
                                                       and not bestof.passes_strong(row)):
                correctness.append((text, source))
        if getattr(args, "prompt_mode", "rewrite") == "scratch":
            # Teach lean code from the problem statement alone: same verified programs, statement-only prompt,
            # and the ordinary (seed) human program as the first "correct but heavier" rejected answer.
            prompt = bestof.scratch_prompt(statement_of(prompt))
            seed_text = (run / "seeds" / f"{pid}.cpp").read_text()
            texts.add(seed_text)
            unchanged.append((seed_text, {"from": "seed", "status": "seed_program"}))
        for (arm, draw, folder), row in zip(bestof.candidate_folders(run, pid), score["candidates"]):
            path = folder / "solution.cpp"
            if not path.exists():
                continue
            text = path.read_text()
            if text in texts:
                continue
            texts.add(text)
            source = {"from": f"{arm}-{draw}", "status": row["status"]}
            classify(text, source, row)
        # Expert iteration: answers from compiler-feedback rounds, relabeled to the single-shot prompt.
        for refine_dir in getattr(args, "refine_dirs", None) or []:
            refine = bestof.load(refine_dir / "refine.json")
            if refine["seed_sha256"].get(pid) != plan["problems"][pid]["seed_sha256"]:
                raise ValueError(f"Refine round {refine_dir} used a different seed: {pid}")
            items = refine["items"].get(pid, [])
            rows = bestof.load(refine_dir / "scores" / f"{pid}.json")["candidates"]
            for item, row in zip(items, rows):
                path = refine_dir / "cand" / pid / item["key"] / "solution.cpp"
                if not path.exists():
                    continue
                text = path.read_text()
                if text in texts:
                    continue
                texts.add(text)
                source = {"from": f"refine-{item['key']}", "status": row["status"]}
                classify(text, source, row)
        for row in human["candidates"]:
            if dynamic:
                if not bestof.passes_strong(row):
                    continue
                kind, sid = row["kind"], row["submission_id"]
                root = args.min_humans if kind == "lowest_count" else args.diff_humans
                path_text = (root / f"Project_CodeNet/data/{pid}/C++/{sid}.cpp").read_text(errors="replace")
                ratio = dynamic_ratio(path_text)
                if ratio is not None and ratio <= win_ratio:
                    chosen_pool.append((ratio, path_text, {"from": f"human-{kind}-{sid}", "status": row["status"],
                                                           "instruction_ratio": ratio}))
                continue
            if is_real_win(row):  # recomputed, so the bound can change after the human checks
                kind, sid = row["kind"], row["submission_id"]
                root = args.min_humans if kind == "lowest_count" else args.diff_humans
                path = root / f"Project_CodeNet/data/{pid}/C++/{sid}.cpp"
                if bestof.sha(path) != row["original_sha256"]:
                    raise ValueError(f"Human source changed after checking: {path}")
                path_text = path.read_text(errors="replace")
                chosen_pool.append((row["weighted_count"], path_text, {"from": f"human-{kind}-{sid}",
                                                                       "status": row["status"]}))
        if not chosen_pool:
            report[pid] = {"status": "no_chosen", "direction": len(direction), "correctness": len(correctness),
                           "static_only": len(static_only)}
            continue
        chosen = None
        for count, text, source in sorted(chosen_pool, key=lambda c: (c[0], c[2]["from"])):
            if fits(pid, prompt, code_block(text)):
                chosen = (count, text, source)
                break
        if chosen is None:
            report[pid] = {"status": "chosen_over_token_cap"}
            continue
        count, chosen_text, chosen_source = chosen
        picked = []
        for kind, pool, limit in (("static_only", static_only, getattr(args, "static_only_pairs", 0)),
                                  ("direction", direction, args.direction_pairs),
                                  ("unchanged", unchanged, getattr(args, "unchanged_pairs", 0)),
                                  ("correctness", correctness, args.correctness_pairs)):
            taken = 0
            for text, source in pool:
                if taken == limit:
                    break
                if fits(pid, prompt, code_block(text)):
                    picked.append((kind, text, source))
                    taken += 1
        for kind, text, source in picked:
            pairs.append({"problem_id": pid, "kind": kind, "prompt": prompt, "chosen": code_block(chosen_text),
                          "rejected": code_block(text), "chosen_from": chosen_source["from"],
                          "rejected_from": source["from"], "rejected_status": source["status"],
                          "chosen_weighted_count": None if dynamic else count,
                          "chosen_instruction_ratio": count if dynamic else None, "seed_count": score["seed_count"]})
        report[pid] = {"status": "paired" if picked else "chosen_but_no_rejected",
                       "chosen_from": chosen_source["from"], "pairs": Counter(k for k, _, _ in picked)}
    return pairs, report


def sequence(tokenizer, pid, prompt, answer):
    from sft_data import encode_reference
    feature = encode_reference(tokenizer, {"problem_id": pid, "prompt": prompt, "solution": answer}, 10 ** 9)
    labels = feature["labels"]
    start = next(i for i, v in enumerate(labels) if v != -100)
    return {"input_ids": feature["input_ids"], "labels": labels, "start": start}


def train(args):
    import importlib.metadata
    from transformers import AutoTokenizer

    tokenizer = AutoTokenizer.from_pretrained(bestof.MODEL, revision=bestof.REVISION, use_fast=True,
                                              local_files_only=True)
    out = args.out
    pairs, report = build_pairs(args, tokenizer)
    statuses = Counter(r["status"] for r in report.values())
    chosen_from = Counter(r["chosen_from"].split("-")[0] for r in report.values() if r["status"] == "paired")
    kinds = Counter(p["kind"] for p in pairs)
    base = str(args.parent_adapter) == "none"  # start a fresh rank-8 LoRA on the untrained model
    parent_meta = ({"status": "completed", "model": bestof.MODEL, "revision": bestof.REVISION,
                    "provenance": {"selected_training_ids": []}} if base else
                   bestof.load(args.parent_adapter.parent / "sft_metadata.json"))
    if parent_meta["status"] != "completed" or (parent_meta["model"], parent_meta["revision"]) != (
            bestof.MODEL, bestof.REVISION):
        raise ValueError("Expected the completed step 3 adapter")
    provenance = {
        "bestof_run": str(args.bestof_run), "bestof_plan_sha256": bestof.sha(args.bestof_run / "plan.json"),
        "parent_adapter": str(args.parent_adapter),
        "parent_adapter_sha256": ("base-model" if base else
                                  bestof.sha(args.parent_adapter / "adapter_model.safetensors")),
        "rules": {"runtime_bound": RUNTIME_BOUND, "token_cap": args.token_cap, "direction_pairs": args.direction_pairs,
                  "unchanged_pairs": args.unchanged_pairs, "humans_dir": str(args.humans_dir or args.out / "humans"),
                  "refine_dirs": [str(d) for d in args.refine_dirs], "prompt_mode": args.prompt_mode,
                  "correctness_pairs": args.correctness_pairs, "answer_format": "single cpp code block",
                  "dynamic_pool": str(args.dynamic_pool) if args.dynamic_pool else None,
                  "dynamic_win_ratio": args.dynamic_win_ratio if args.dynamic_pool else None,
                  "static_only_pairs": args.static_only_pairs},
        "problem_status": dict(statuses), "chosen_source": dict(chosen_from), "pair_kinds": dict(kinds),
        # Parent ids plus every problem with a pair; bestof prepare checks these against validation seeds.
        "selected_training_ids": sorted({*parent_meta["provenance"]["selected_training_ids"],
                                         *(p["problem_id"] for p in pairs)}),
    }
    pairs_path = out / ("pairs-preview.json" if args.pairs_only else "pairs.json")
    bestof.save(pairs_path, {**provenance, "pairs": pairs, "problems": report})
    print(json.dumps({"problems": dict(statuses), "chosen_source": dict(chosen_from), "pairs": dict(kinds)},
                     indent=1), flush=True)
    if args.pairs_only:
        return
    provenance["pairs_sha256"] = bestof.sha(pairs_path)
    (out / "training").mkdir(exist_ok=False)
    if len(pairs) < 50:
        raise ValueError(f"Only {len(pairs)} pairs; not training")

    import torch
    from torch.nn import functional as F
    from peft import PeftModel
    from transformers import AutoModelForCausalLM

    device = torch.device(getattr(args, "device", "cuda"))  # "cpu" only in the offline smoke test
    if device.type == "cuda" and (not torch.cuda.is_available() or not torch.cuda.is_bf16_supported()):
        raise ValueError("Need a BF16 GPU")
    random.seed(42)
    torch.manual_seed(42)
    model = AutoModelForCausalLM.from_pretrained(bestof.MODEL, revision=bestof.REVISION, torch_dtype=torch.bfloat16,
                                                 attn_implementation="sdpa", use_safetensors=True,
                                                 low_cpu_mem_usage=True, local_files_only=True).to(device)
    model.config.use_cache = False
    model.gradient_checkpointing_enable(gradient_checkpointing_kwargs={"use_reentrant": False})
    model.enable_input_require_grads()
    if base:
        from peft import LoraConfig, get_peft_model
        # Same shape as every earlier adapter, so vLLM serves it the same way. B starts at zero, so the policy
        # equals the base model before the first update and the reference log-probs are the base model's.
        model = get_peft_model(model, LoraConfig(task_type="CAUSAL_LM", r=8, lora_alpha=16, lora_dropout=0.0,
                                                 target_modules=["q_proj", "k_proj", "v_proj", "o_proj",
                                                                 "gate_proj", "up_proj", "down_proj"]))
    else:
        model = PeftModel.from_pretrained(model, str(args.parent_adapter), is_trainable=True)
    model.train()
    params = [p for p in model.parameters() if p.requires_grad]
    if not params:
        raise ValueError("No trainable adapter parameters")
    before = {n: p.detach().cpu().clone() for n, p in model.named_parameters() if p.requires_grad}

    encoded = [(sequence(tokenizer, p["problem_id"], p["prompt"], p["chosen"]),
                sequence(tokenizer, p["problem_id"], p["prompt"], p["rejected"])) for p in pairs]

    def peak():
        return torch.cuda.max_memory_allocated() / 1024 ** 3 if device.type == "cuda" else 0.0

    def logp(seq):
        ids = torch.tensor([seq["input_ids"]], device=device)
        labels = torch.tensor([seq["labels"]], device=device)
        start = seq["start"]
        logits = model(input_ids=ids, logits_to_keep=ids.shape[1] - start + 1).logits[:, :-1, :].float()
        targets = labels[:, start:]
        total = -F.cross_entropy(logits.reshape(-1, logits.shape[-1]), targets.reshape(-1), ignore_index=-100,
                                 reduction="sum")
        return total, int((targets != -100).sum())

    started = time.time()
    reference = []
    with torch.no_grad():
        for number, (c, r) in enumerate(encoded, 1):
            reference.append((float(logp(c)[0]), float(logp(r)[0])))
            if number % 50 == 0 or number == len(encoded):
                print(f"reference log-probs {number}/{len(encoded)} ({time.time() - started:.0f}s)", flush=True)
    bestof.save(out / "training" / "reference_logps.json", reference)

    optimizer = torch.optim.AdamW(params, lr=args.learning_rate, weight_decay=0.0)
    steps_per_epoch = math.ceil(len(pairs) / args.accumulation)
    total_steps = steps_per_epoch * args.epochs
    warmup = max(1, int(0.05 * total_steps))
    log = open(out / "training" / "train_log.jsonl", "a")
    step = 0
    window = []
    for epoch in range(args.epochs):
        order = list(range(len(pairs)))
        random.Random(42 + epoch).shuffle(order)
        optimizer.zero_grad(set_to_none=True)
        for position, index in enumerate(order, 1):
            c, r = encoded[index]
            ref_c, ref_r = reference[index]
            with torch.no_grad():
                pc, pr = float(logp(c)[0]), float(logp(r)[0])
            z = args.beta * ((pc - ref_c) - (pr - ref_r))
            weight = args.beta / (1 + math.exp(z)) if z > -50 else args.beta
            chosen_logp, chosen_tokens = logp(c)
            loss_c = -(weight * chosen_logp) - args.alpha * chosen_logp / chosen_tokens
            (loss_c / args.accumulation).backward()
            del chosen_logp, loss_c
            rejected_logp, _ = logp(r)
            (weight * rejected_logp / args.accumulation).backward()
            del rejected_logp
            dpo_loss = math.log1p(math.exp(-z)) if z > -50 else -z
            window.append({"dpo_loss": dpo_loss, "accuracy": float(z > 0), "margin": z / args.beta,
                           "chosen_nll": -pc / chosen_tokens, "kind": pairs[index]["kind"]})
            if position % args.accumulation == 0 or position == len(order):
                step += 1
                scale = min(1.0, step / warmup)
                for group in optimizer.param_groups:
                    group["lr"] = args.learning_rate * scale
                norm = float(torch.nn.utils.clip_grad_norm_(params, 1.0))
                optimizer.step()
                optimizer.zero_grad(set_to_none=True)
                entry = {"step": step, "epoch": epoch + position / len(order), "grad_norm": norm,
                         "lr": args.learning_rate * scale, "elapsed_s": round(time.time() - started),
                         **{k: sum(w[k] for w in window) / len(window)
                            for k in ("dpo_loss", "accuracy", "margin", "chosen_nll")}}
                log.write(json.dumps(entry) + "\n")
                log.flush()
                if step % 5 == 0 or step == total_steps:
                    print(json.dumps(entry), flush=True)
                window = []
        model.save_pretrained(str(out / "training" / f"epoch-{epoch + 1}"))
    changed = any(not torch.equal(p.detach().cpu(), before[n]) for n, p in model.named_parameters() if n in before)
    if not changed or step != total_steps:
        raise ValueError("Training did not finish with an adapter update")
    model.save_pretrained(str(out / "training" / "adapter"))
    tokenizer.save_pretrained(str(out / "training" / "adapter"))
    packages = {k: importlib.metadata.version(k) for k in ("torch", "transformers", "peft")}
    bestof.save(out / "training" / "sft_metadata.json", {
        "status": "completed", "training_method": "dpo_plus_chosen_nll_continuing_step3_lora",
        "model": bestof.MODEL, "revision": bestof.REVISION, "provenance": provenance,
        "config": {"beta": args.beta, "alpha": args.alpha, "learning_rate": args.learning_rate,
                   "epochs": args.epochs, "accumulation": args.accumulation, "warmup_steps": warmup,
                   "pairs": len(pairs), "optimizer_steps": step},
        "adapter_parameters_changed": changed, "packages": packages, "elapsed_s": round(time.time() - started),
        "max_gpu_memory_allocated_gib": peak()})
    print(f"Saved {out / 'training' / 'adapter'} after {step} steps, peak {peak():.1f} GiB", flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = parser.add_subparsers(dest="phase", required=True)
    p = sub.add_parser("pack")
    p.add_argument("--comparison", required=True, help="data/qwen14b_baseline/comparison.csv")
    p.add_argument("--training-ids", required=True, help="problem_splits/training_ids.txt")
    p.add_argument("--validation-ids", required=True, help="problem_splits/validation_ids.txt")
    p.add_argument("--codenet-root", required=True, help="Folder holding Project_CodeNet/")
    p.add_argument("--output", required=True)
    p = sub.add_parser("ceiling")
    p.add_argument("--bestof-run", type=Path, required=True)
    p.add_argument("--out", type=Path, required=True, help="Folder holding humans/")
    for name in ("humans", "train"):
        p = sub.add_parser(name)
        p.add_argument("--bestof-run", type=Path, required=True, help="Scored training best-of-8 run")
        p.add_argument("--out", type=Path, required=True)
        p.add_argument("--min-humans", type=Path, required=True, help="Extracted dpo_humans folder")
        p.add_argument("--diff-humans", type=Path, required=True, help="Extracted difftest_humans folder")
    p = sub.choices["humans"]
    for name in ("dataset-root", "example-suite", "difftest"):
        p.add_argument("--" + name, type=Path, required=True)
    p.add_argument("--shard", type=int, default=0)
    p.add_argument("--shards", type=int, default=1)
    p = sub.choices["train"]
    p.add_argument("--parent-adapter", type=Path, required=True, help="Step 3 adapter (sft2/training/adapter)")
    p.add_argument("--token-cap", type=int, default=4096)
    p.add_argument("--direction-pairs", type=int, default=2)
    p.add_argument("--correctness-pairs", type=int, default=1)
    p.add_argument("--unchanged-pairs", type=int, default=0,
                   help="Round 2: also reject correct answers that leave the count unchanged or copy the seed")
    p.add_argument("--humans-dir", type=Path, help="Reuse human checks from an earlier run on the same seeds")
    p.add_argument("--prompt-mode", choices=("rewrite", "scratch"), default="rewrite",
                   help="scratch: pair the same answers with a statement-only prompt (bestof.scratch_prompt)")
    p.add_argument("--refine-dirs", type=Path, nargs="*", default=[],
                   help="Scored refine rounds on this run's seeds; their real wins join the chosen pool")
    p.add_argument("--beta", type=float, default=0.1)
    p.add_argument("--alpha", type=float, default=1.0)
    p.add_argument("--learning-rate", type=float, default=5e-6)
    p.add_argument("--epochs", type=int, default=2)
    p.add_argument("--accumulation", type=int, default=8)
    p.add_argument("--pairs-only", action="store_true")
    p.add_argument("--dynamic-pool", type=Path,
                   help="scaletest output folder with pool/: label strong-correct programs by executed instructions "
                        "on large inputs instead of the static weighted count")
    p.add_argument("--dynamic-win-ratio", type=float, default=0.98,
                   help="chosen needs executed instructions <= this fraction of the seed's at the top scale")
    p.add_argument("--static-only-pairs", type=int, default=0,
                   help="with --dynamic-pool: also reject static wins whose executed instructions are above --dynamic-win-ratio")
    args = parser.parse_args()
    {"pack": pack, "humans": humans, "ceiling": ceiling, "train": train}[args.phase](args)


if __name__ == "__main__":
    main()
