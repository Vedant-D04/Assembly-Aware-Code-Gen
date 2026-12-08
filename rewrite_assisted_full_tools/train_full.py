"""Audit assembly lengths and train a fresh LoRA on the requested verified cohort."""

import argparse
import difflib
import json
import math
import re
from collections import Counter
from pathlib import Path
from types import SimpleNamespace

import step1c_weighted_asm as scorer
from assembly_context import compact_readonly_byte_tables
from grpo_reference_preflight import SCORER_SHA, inputs, load, save, sha
from original_example_suite import load_suite, verified_cases
from pilot import MODEL, REVISION, annotation_text, build_prompt, digest_text, files_for, training_length
from rewrite_pair_review_tools.review import validate
from stage_plan import PROVENANCE

PAIR_COUNT = 182
EPOCHS = 3
TOKEN_CAP = 4096


def changed_before_lines(before, after):
    diff = difflib.SequenceMatcher(None, before.splitlines(), after.splitlines(), autojunk=False)
    return {line for tag, start, end, _, _ in diff.get_opcodes()
            if tag in {"replace", "delete"} for line in range(start + 1, end + 1)}


def prepare(args):
    from sft_data import encode_reference
    from transformers import AutoConfig, AutoTokenizer

    index, _, _, metadata, audit = inputs(args.project / "grpo_inputs", 1, 42)
    suite_path = args.work / "grpo/original-examples-v2/manifest.json"
    suite = load_suite(suite_path, audit)
    manifest_path = args.review / "pair_manifest.json"
    recovery_path = args.review / "annotation_format_recovery_extended.json"
    export_path = args.work / "gptoss120b/datasets/sft-57462-v1/training.jsonl"
    hashes = {
        "review_manifest_sha256": sha(manifest_path),
        "example_suite_sha256": sha(suite_path),
        "annotation_recovery_sha256": sha(recovery_path),
        "training_export_sha256": sha(export_path),
    }
    manifest = load(manifest_path)
    recovery = load(recovery_path)
    excerpts = {}
    if args.excerpt_map:
        data = load(args.excerpt_map)
        if data["manifest_sha256"] != hashes["review_manifest_sha256"]:
            raise ValueError("Excerpt map belongs to another dataset")
        hashes["excerpt_map_sha256"] = sha(args.excerpt_map)
        excerpts = data["pairs"]
    pairs = manifest["pairs"]
    export_ids = [json.loads(line)["problem_id"] for line in export_path.read_text().splitlines()]
    if (len(pairs) != PAIR_COUNT or len(export_ids) != PAIR_COUNT or set(pairs) != set(export_ids)
            or manifest["training_sha256"] != hashes["training_export_sha256"]
            or recovery["manifest_sha256"] != hashes["review_manifest_sha256"]
            or recovery["pending"] or recovery["unresolved"] or sha(Path(scorer.__file__)) != SCORER_SHA):
        raise ValueError("Expected the full audited and structurally recovered 182-pair export")
    selected = set(pairs)
    ordered_full, ordered_excerpts, ordered_blocked = [], [], []
    if args.ordered_plan:
        plan = load(args.ordered_plan)
        ordered_full = plan["stage1_full_assembly_ids"]
        ordered_excerpts = plan["stage2_excerpt_ids"]
        ordered_blocked = plan["blocked_ids"]
        ordered = ordered_full + ordered_excerpts
        selected = set(ordered)
        if (any(plan[key] != hashes[key] for key in PROVENANCE)
                or plan["excerpt_map_sha256"] != hashes["excerpt_map_sha256"] or plan["token_cap"] != TOKEN_CAP
                or (len(ordered_full), len(ordered_excerpts), len(ordered_blocked)) != (59, 108, 15)
                or len(set(ordered + ordered_blocked)) != PAIR_COUNT
                or set(ordered + ordered_blocked) != pairs.keys()):
            raise ValueError("Expected the audited order and matching assembly excerpt map")
        hashes["ordered_plan_sha256"] = sha(args.ordered_plan)
    if args.stage1_plan:
        stage = load(args.stage1_plan)
        selected = set(stage["stage1_full_assembly_ids"])
        if (any(stage[key] != hashes[key] for key in PROVENANCE)
                or stage["token_cap"] != TOKEN_CAP or len(selected) != 59 or not selected <= pairs.keys()):
            raise ValueError("Expected the frozen 59-pair full-assembly stage")
        hashes["stage1_plan_sha256"] = sha(args.stage1_plan)
    tokenizer = AutoTokenizer.from_pretrained(MODEL, revision=REVISION, use_fast=True, local_files_only=True)
    config = AutoConfig.from_pretrained(MODEL, revision=REVISION, local_files_only=True)
    cap = min(TOKEN_CAP, config.max_position_embeddings)
    records, lengths, over_budget = [], {}, {}
    weights = metadata["assembly"]["weights"]

    for pid in (ordered_full + ordered_excerpts if args.ordered_plan else sorted(selected)):
        pair = pairs[pid]
        problem = suite["problems"][pid]
        if problem["split"] != "training":
            raise ValueError(f"Non-training pair: {pid}")
        annotation = load(args.review / "annotations" / f"{pid}.json")
        if annotation["manifest_sha256"] != hashes["review_manifest_sha256"]:
            raise ValueError(f"Annotation belongs to another manifest: {pid}")
        if annotation["status"] == "annotated":
            lesson, annotation_source = annotation, "direct"
        elif annotation["status"] == "needs_review":
            lesson, annotation_source = recovery["recovered"][pid], "format_recovery"
        else:
            raise ValueError(f"Unexpected annotation status: {pid}")
        changes = validate({"changes": lesson["changes"]}, pair["hunks"], text_limit=None)
        rationale = annotation_text({"changes": changes})
        files = files_for(args.review, pid, pair)
        before_score = scorer.score_assembly(files["before.s"], weights)
        _, before_count, _ = before_score
        _, after_count, _ = scorer.score_assembly(files["after.s"], weights)
        lower, upper = pair["audited_runtime_ratio_interval_95"]
        if (not pair["count_reproduced"] or pair["audited_weighted_counts"] !=
                {"before": before_count, "after": after_count}
                or not 0 < after_count < before_count or not math.isfinite(upper)
                or not 0 < lower <= upper <= 1.025):
            raise ValueError(f"Verified count or runtime gate did not reproduce: {pid}")

        statement = index[pid]["problem_statement"]
        code = files["after.cpp"]
        # Keep any embedded fences within the supervised answer.
        fence = "`" * max(3, 1 + max(map(len, re.findall(r"`+", rationale + code)), default=0))
        row = {
            "problem_id": pid,
            "prompt": build_prompt(statement, files["before.cpp"], files["before.s"], before_count),
            "solution": f"{rationale}\n\n{fence}cpp\n{code.rstrip()}\n{fence}",
            "human_submission_id": None,
            "source_sha256": pair["after_sha256"],
            "statement_sha256": digest_text(statement),
            "original_examples": len(verified_cases(suite_path.parent, problem)),
        }
        full_length = training_length(tokenizer, row)
        length, tables = full_length, []
        if full_length > cap and not args.stage1_plan:
            assembly, tables = compact_readonly_byte_tables(files["before.s"])
            if tables:
                if scorer.score_assembly(assembly, weights) != before_score:
                    raise ValueError(f"Data compaction changed the instruction score: {pid}")
                row["prompt"] = build_prompt(statement, files["before.cpp"], assembly, before_count)
                length = training_length(tokenizer, row)
        excerpt_audit = None
        if length > cap and pid in excerpts:
            mapping = excerpts[pid]
            if (mapping["before_sha256"] != pair["before_sha256"]
                    or mapping["before_asm_sha256"] != digest_text(files["before.s"])):
                raise ValueError(f"Excerpt inputs changed: {pid}")
            excerpt_audit = {"status": "no_verified_mapping"}
            options = []
            for variant in mapping["variants"]:
                assembly = ("Selected excerpts from the original assembly. "
                            "The omitted regions are not shown.\n\n" + variant["assembly"])
                prompt = build_prompt(statement, files["before.cpp"], assembly, before_count)
                tokens = training_length(tokenizer, {**row, "prompt": prompt})
                options.append({"instructions_per_window": variant["width"], "tokens": tokens})
                if tokens > cap:
                    continue
                row["prompt"], length = prompt, tokens
                changed = changed_before_lines(files["before.cpp"], files["after.cpp"])
                covered = changed & set(variant["mapped_source_lines"])
                excerpt_audit = {
                    "status": "fits", "instructions_shown": variant["instructions_shown"],
                    "changed_before_lines": len(changed), "changed_before_lines_covered": len(covered),
                }
                (args.run / "excerpt_prompts" / f"{pid}.txt").write_text(prompt)
                break
            if options and excerpt_audit["status"] != "fits":
                excerpt_audit["status"] = "exceeds_budget"
            excerpt_audit["options"] = options
        lengths[pid] = {
            "training_tokens_with_full_assembly": full_length,
            "training_tokens": length, "annotation_source": annotation_source, "compacted_tables": tables,
            "excerpt_audit": excerpt_audit,
        }
        if length > cap:
            over_budget[pid] = length
            continue
        if args.ordered_plan:
            using_excerpt = bool(excerpt_audit and excerpt_audit["status"] == "fits")
            if (pid in ordered_excerpts) != using_excerpt or (pid in ordered_full and full_length > cap):
                raise ValueError(f"Training input format changed from the audited plan: {pid}")
        if len(encode_reference(tokenizer, row, cap)["input_ids"]) != length:
            raise ValueError(f"Tokenization length mismatch: {pid}")
        records.append(row)

    annotation_counts = dict(Counter(row["annotation_source"] for row in lengths.values()))
    context_overflow = {pid: row["training_tokens"] for pid, row in lengths.items()
                        if row["training_tokens"] > config.max_position_embeddings}
    longest = max(row["training_tokens"] for row in lengths.values())
    compacted = [pid for pid, row in lengths.items() if row["compacted_tables"]]
    excerpt_counts = dict(Counter(row["excerpt_audit"]["status"] for row in lengths.values()
                                  if row["excerpt_audit"] is not None))
    provenance = {**hashes, "selected_training_ids": [row["problem_id"] for row in records],
                  "assembly_input": "full_unless_large_literal_rodata_table", "compacted_problem_ids": compacted,
                  "token_cap": cap, "annotation_counts": annotation_counts,
                  "excerpt_status_counts": excerpt_counts,
                  "full_assembly_first_epoch_ids": ordered_full, "pending_pair_ids": ordered_blocked,
                  "over_budget": over_budget, "longest_sequence_tokens": longest,
                  "model_context_tokens": config.max_position_embeddings, "over_model_context": context_overflow}
    report = args.run / "preflight.json"
    save(report, {**provenance, "pairs": lengths})
    print(f"Preflight: {len(records)}/{len(selected)} fit the {cap}-token training budget, "
          f"{len(compacted)} use read-only table summaries, "
          f"{len(context_overflow)} exceed the {config.max_position_embeddings}-token model context, "
          f"longest {longest} tokens", flush=True)
    print(f"Saved {report}", flush=True)
    if args.excerpt_map:
        print(f"Excerpt results: {excerpt_counts}", flush=True)
        for pid, row in lengths.items():
            result = row["excerpt_audit"]
            if result and result["status"] == "fits":
                print(f"{pid}: {row['training_tokens']} tokens; context includes "
                      f"{result['changed_before_lines_covered']}/{result['changed_before_lines']} "
                      "changed original source lines", flush=True)
    if args.preflight_only:
        return records, provenance
    if len(records) != len(selected):
        raise ValueError(f"All {len(selected)} selected pairs are required; {len(over_budget)} exceed {cap} tokens "
                         f"after the read-only table check. See {report}.")
    snapshot = args.run / "snapshot.json"
    save(snapshot, {**provenance, "records": records})
    provenance["snapshot_sha256"] = sha(snapshot)
    return records, provenance


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ("work", "project", "review", "run"):
        parser.add_argument("--" + name, type=Path, required=True)
    parser.add_argument("--preflight-only", action="store_true")
    parser.add_argument("--excerpt-map", type=Path)
    parser.add_argument("--stage1-plan", type=Path)
    parser.add_argument("--ordered-plan", type=Path)
    parser.add_argument("--learning-rate", type=float, default=2e-5)
    args = parser.parse_args()
    if not math.isfinite(args.learning_rate) or args.learning_rate <= 0:
        parser.error("Learning rate must be finite and positive")
    if args.excerpt_map and not (args.preflight_only or args.ordered_plan):
        parser.error("Use either CPU preflight or the audited ordered plan with excerpts")
    if args.stage1_plan and args.excerpt_map:
        parser.error("Stage 1 requires complete assembly")
    if args.ordered_plan and (not args.excerpt_map or args.stage1_plan):
        parser.error("Ordered training requires the audited excerpt map and a single plan")
    args.run.mkdir(parents=True, exist_ok=False)
    if args.excerpt_map:
        (args.run / "excerpt_prompts").mkdir()
    records, provenance = prepare(args)
    if args.preflight_only:
        return

    from sft_warmup import train

    if args.ordered_plan:
        print("Epoch 1: 59 full-assembly pairs followed by 108 excerpt pairs. "
              "Later epochs shuffle all 167. One LoRA adapter and optimizer schedule.", flush=True)
    print(f"Peak learning rate: {args.learning_rate:g}", flush=True)
    train(SimpleNamespace(output=args.run / "training", model=MODEL, revision=REVISION,
                          epochs=EPOCHS, sharded=False, assistant_logits_only=True,
                          ordered_first_epoch=bool(args.ordered_plan), learning_rate=args.learning_rate),
          records, provenance)


if __name__ == "__main__":
    main()
