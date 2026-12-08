"""Freeze 182 before-only prompts and their audited accepted seeds."""

import argparse
from collections import Counter
from pathlib import Path

from grpo_reference_preflight import inputs, load, save, sha
from original_example_suite import load_suite, training_selection
from rewrite_assisted_tools.pilot import MODEL, REVISION, build_prompt

PROMPT_CAP = 4096
COMPLETION_CAP = 1536


def pick_prompt(tokenizer, statement, source, assembly, count, variants):
    options = [("full", assembly)]
    for variant in variants:
        partial = "Selected excerpts from the original assembly. Other regions omitted.\n\n"
        options.append((f"excerpts_{variant['width']}", partial + variant["assembly"]))
    lengths = {}
    for mode, context in options:
        prompt = build_prompt(statement, source, context, count)
        chat = tokenizer.apply_chat_template([{"role": "user", "content": prompt}],
                                             tokenize=False, add_generation_prompt=True)
        lengths[mode] = len(tokenizer(chat, add_special_tokens=False, verbose=False)["input_ids"])
        if lengths[mode] <= PROMPT_CAP:
            return {"retry_prompt": prompt, "assembly_mode": mode, "prompt_tokens": lengths[mode]}, lengths
    return None, lengths


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ("dataset-root", "example-suite", "review", "excerpt-map", "parent", "output"):
        parser.add_argument("--" + name, type=Path, required=True)
    args = parser.parse_args()
    index, _, _, _, audit = inputs(args.dataset_root, 1, 42)
    suite = load_suite(args.example_suite, audit)
    suite_hash = sha(args.example_suite)
    review_path = args.review / "pair_manifest.json"
    review_hash = sha(review_path)
    pairs = load(review_path)["pairs"]
    map_data = load(args.excerpt_map)
    parent_run = args.parent
    parent = load(parent_run / "training/sft_metadata.json")
    if (len(pairs) != 182 or not set(pairs) <= set(training_selection(suite, 0, 42))
            or map_data["manifest_sha256"] != review_hash or not map_data["pairs"].keys() <= pairs.keys()
            or parent["status"] != "completed" or not parent["coverage"]["complete"]
            or not parent["adapter_parameters_changed"] or parent["coverage"]["unique_problems"] != 167
            or not set(parent["provenance"]["selected_training_ids"]) <= pairs.keys()
            or parent["config"]["learning_rate"] != 2e-5
            or (parent["model"], parent["revision"]) != (MODEL, REVISION)
            or parent["provenance"]["review_manifest_sha256"] != review_hash
            or parent["provenance"]["example_suite_sha256"] != suite_hash):
        raise ValueError("Expected the 182 audited pair IDs and the completed 2e-5 starting adapter")
    from transformers import AutoConfig, AutoTokenizer

    tokenizer = AutoTokenizer.from_pretrained(MODEL, revision=REVISION, local_files_only=True, use_fast=True)
    context = AutoConfig.from_pretrained(MODEL, revision=REVISION, local_files_only=True).max_position_embeddings
    if PROMPT_CAP + COMPLETION_CAP > context:
        raise ValueError("Prompt and completion budgets exceed the model context")
    args.output.mkdir(exist_ok=False)
    prepared, over_budget = {}, {}
    for pid, pair in sorted(pairs.items()):
        folder = args.review / "pairs" / pid
        source, assembly = folder / "before.cpp", folder / "before.s"
        source_hash, assembly_hash = sha(source), sha(assembly)
        if not pair["count_reproduced"] or source_hash != pair["before_sha256"]:
            raise ValueError(f"Verified before program has changed: {pid}")
        mapping = map_data["pairs"].get(pid)
        if mapping and (mapping["before_sha256"], mapping["before_asm_sha256"]) != (source_hash, assembly_hash):
            raise ValueError(f"Assembly mapping does not match the before inputs: {pid}")
        count = pair["audited_weighted_counts"]["before"]
        row, lengths = pick_prompt(tokenizer, index[pid]["problem_statement"], source.read_text(),
                                   assembly.read_text(), count, mapping["variants"] if mapping else [])
        if row is None:
            over_budget[pid] = lengths
            continue
        prepared[pid] = {**row, "seed_sha256": source_hash, "seed_count": count, "before_asm_sha256": assembly_hash}
        (args.output / f"{pid}.seed.cpp").write_bytes(source.read_bytes())
    counts = dict(Counter(row["assembly_mode"] for row in prepared.values()))
    print(f"Before-only preflight: {len(prepared)}/182 fit; prompt formats {counts}", flush=True)
    save(args.output / "preflight.json", {"fitted": len(prepared), "over_budget": over_budget,
                                          "prompt_cap": PROMPT_CAP, "completion_cap": COMPLETION_CAP})
    if over_budget:
        raise ValueError(f"All 182 problems are required. Over-budget IDs: {', '.join(over_budget)}")
    save(args.output / "manifest.json", {
        "split": "training", "suite_sha256": suite_hash, "review_manifest_sha256": review_hash,
        "parent_adapter_sha256": sha(parent_run / "training/adapter/adapter_model.safetensors"),
        "excerpt_map_sha256": sha(args.excerpt_map), "problems": prepared,
    })


if __name__ == "__main__":
    main()
