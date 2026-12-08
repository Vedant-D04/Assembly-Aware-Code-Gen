"""Train and check Qwen on a fixed snapshot, with a separately scored assisted retry."""

import argparse
import json
import random
import subprocess
import tempfile
from pathlib import Path
from types import SimpleNamespace

import step1c_weighted_asm as scorer
from grpo_compiler_feedback import MODEL, REVISION
from grpo_diagnostic import compile_source
from grpo_pilot_validation import generate
from grpo_reference_preflight import SCORER_SHA, inputs, load, save, sha
from original_example_suite import load_suite, verified_cases
from recheck_original_examples import check_examples

COUNT = 20
TRAIN_CAP = 3072
OUTPUT_CAP = 3072
EPOCHS = 3
PROMPT = """Rewrite the accepted C++17 to reduce the weighted static assembly instruction count on
x86-64 under g++ -O3. Multiplication counts as 3, division as 10, and other instructions as 1.
You may make coordinated changes. Preserve the algorithm, all valid-input behavior and output
order, and keep runtime within 2.5% of the original. Static count and runtime measure different
things, so avoid introducing extra work on hot paths. Briefly state what changed and what must
stay correct, then return one complete C++17 program in a cpp code block.
"""


def digest_text(text):
    import hashlib
    return hashlib.sha256(text.encode()).hexdigest()


def build_prompt(problem, before_cpp, before_asm, count):
    return (f"{PROMPT}\nProblem statement:\n{problem}\n\nStarting count: {count:g}\n\n"
            f"Accepted C++:\n{before_cpp}\n\nOriginal compiler assembly:\n{before_asm}")


def files_for(source, pid, record):
    folder = source / "pairs" / pid
    files = {name: (folder / name).read_text() for name in ("before.cpp", "before.s", "after.cpp", "after.s")}
    for key, filename in (("before_sha256", "before.cpp"), ("after_sha256", "after.cpp")):
        if digest_text(files[filename]) != record[key]:
            raise ValueError(f"Source fingerprint mismatch: {pid}/{filename}")
    return files


def annotation_text(row):
    return "\n".join(f"Change: {edit['what_changed']}\nPreserve: {edit['must_preserve']}"
                     for edit in row["changes"])


def first_contexts(records):
    return {row["problem_id"]: {"retry_prompt": row["prompt"], "first_generated_tokens": 0}
            for row in records}


def training_length(tokenizer, row):
    messages = [{"role": "user", "content": row["prompt"]},
                {"role": "assistant", "content": row["solution"]}]
    rendered = tokenizer.apply_chat_template(messages, tokenize=False, add_generation_prompt=False)
    return len(tokenizer(rendered, add_special_tokens=False, truncation=False, verbose=False)["input_ids"])


def snapshot(args, index, suite, suite_path):
    from sft_data import encode_reference
    from transformers import AutoConfig, AutoTokenizer

    manifest_path = args.review / "pair_manifest.json"
    manifest = load(manifest_path)
    manifest_hash = sha(manifest_path)
    train_jsonl = args.work / "gptoss120b/datasets/sft-57462-v1/training.jsonl"
    if len(manifest["pairs"]) != 182 or manifest["training_sha256"] != sha(train_jsonl):
        raise ValueError("Expected the audited 182-pair training export")

    tokenizer = AutoTokenizer.from_pretrained(MODEL, revision=REVISION, use_fast=True, local_files_only=True)
    context_limit = AutoConfig.from_pretrained(MODEL, revision=REVISION, local_files_only=True).max_position_embeddings
    ids = sorted(manifest["pairs"])
    rng = random.Random(42)
    rng.shuffle(ids)
    eligible, rejected = [], {}
    for pid in ids:
        pair = manifest["pairs"][pid]
        annotation_path = args.review / "annotations" / f"{pid}.json"
        if not annotation_path.is_file():
            continue
        annotation = load(annotation_path)
        if annotation["manifest_sha256"] != manifest_hash or suite["problems"][pid]["split"] != "training":
            raise ValueError(f"Unexpected annotation provenance: {pid}")
        if not pair["count_reproduced"] or annotation["status"] != "annotated":
            continue
        files = files_for(args.review, pid, pair)
        rationale = annotation_text(annotation)
        target_code = files["after.cpp"].rstrip()
        if "```" in target_code or "```" in rationale:
            rejected[pid] = "embedded fence"
            continue
        prompt = build_prompt(index[pid]["problem_statement"], files["before.cpp"], files["before.s"],
                              pair["audited_weighted_counts"]["before"])
        row = {"problem_id": pid, "prompt": prompt, "solution": f"{rationale}\n\n```cpp\n{target_code}\n```",
               "human_submission_id": None, "source_sha256": pair["after_sha256"],
               "statement_sha256": digest_text(index[pid]["problem_statement"]),
               "original_examples": len(suite["problems"][pid]["cases"])}
        length = training_length(tokenizer, row)
        if length > min(TRAIN_CAP, context_limit):
            rejected[pid] = length
            continue
        feature = encode_reference(tokenizer, row, min(TRAIN_CAP, context_limit))
        if len(feature["input_ids"]) != length:
            raise ValueError(f"Length precheck disagrees with the trainer for {pid}")
        eligible.append({**row, "pair": pair, "rationale": rationale, "training_tokens": length,
                         "before_asm_sha256": digest_text(files["before.s"]),
                         "after_asm_sha256": digest_text(files["after.s"])})
    save(args.run / "selection_audit.json", {
        "eligible_ids": sorted(row["problem_id"] for row in eligible),
        "excluded": rejected, "train_cap": min(TRAIN_CAP, context_limit),
    })
    if len(eligible) < COUNT:
        raise ValueError(f"Only {len(eligible)} directly accepted annotations fit {TRAIN_CAP} tokens")
    rows = sorted(eligible[:COUNT], key=lambda row: row["problem_id"])
    save(args.run / "snapshot.json", {"records": rows, "review_manifest_sha256": manifest_hash,
                                      "example_suite_sha256": sha(suite_path), "eligible": len(eligible),
                                      "excluded": rejected, "train_cap": TRAIN_CAP})
    save(args.run / "first_contexts.json", first_contexts(rows))
    (args.run / "selected_lessons.txt").write_text("\n\n".join(
        f"=== {row['problem_id']} | {row['training_tokens']} training tokens ===\n{row['rationale']}" for row in rows))
    print(f"Frozen {len(rows)} of {len(eligible)} eligible pairs: {', '.join(first_contexts(rows))}", flush=True)
    print(f"Longest complete training sequence: {max(row['training_tokens'] for row in rows)} tokens", flush=True)


def adapter_for(args, snapshot_hash):
    if args.arm == "base":
        return None
    output = args.run / args.arm / "training"
    status = load(output / "sft_metadata.json")
    if (status["status"] != "completed" or not status["coverage"]["complete"]
            or not status["adapter_parameters_changed"]
            or status["provenance"]["snapshot_sha256"] != snapshot_hash):
        raise ValueError("Expected a completed adapter from the frozen training snapshot")
    return output / "adapter"


def train_adapter(args, records, snapshot_hash):
    from sft_warmup import train

    train(SimpleNamespace(output=args.run / args.arm / "training", model=MODEL, revision=REVISION,
                          epochs=EPOCHS, sharded=False),
          records, {"selected_training_ids": list(first_contexts(records)), "snapshot_sha256": snapshot_hash})


def generation(args, snapshot_hash, index, audit):
    stage = args.run / args.arm / args.round
    contexts_path = args.run / "first_contexts.json" if args.round == "first" else stage / "contexts.json"
    contexts = load(contexts_path)
    if not contexts:
        print(f"{args.arm}: no failed first attempts to retry", flush=True)
        return
    cfg = SimpleNamespace(method=args.arm, model=MODEL, revision=REVISION, max_new_tokens=OUTPUT_CAP,
                          adapter=adapter_for(args, snapshot_hash), compiler_feedback=False,
                          revision_contexts=contexts, revision_contexts_sha256=sha(contexts_path),
                          revision_variant=f"assisted_pilot_{args.round}")
    generate(cfg, index, sorted(contexts), audit, stage)


def check_candidate(folder, pid, arm, prompt, cases, suite_root, problem, weights):
    row = load(folder / "generation.json")
    if ((row["problem_id"], row["method"]) != (pid, arm)
            or (folder / "prompt.txt").read_text() != prompt):
        raise ValueError(f"Candidate provenance mismatch: {folder}")
    if row.get("hit_token_limit"):
        return {"status": "response_truncated", "generated_tokens": row["generated_tokens"]}
    if row["status"] != "generated":
        return {"status": row["status"], "generated_tokens": row["generated_tokens"]}
    source = folder / "solution.cpp"
    if sha(source) != row["source_sha256"]:
        raise ValueError(f"Candidate source changed: {folder}")
    with tempfile.TemporaryDirectory(prefix="assisted-check-") as tmp:
        work = Path(tmp)
        binary, build = compile_source(source, work, "candidate", weights)
        if binary is None:
            return {**build, "generated_tokens": row["generated_tokens"]}
        (folder / "generated.s").write_bytes((work / "candidate.s").read_bytes())
        checks = check_examples(binary, cases, suite_root, work, problem)
    passed = all(check["status"] == "sample_pass" for check in checks)
    return {**build, "status": "sample_pass" if passed else "original_example_fail",
            "examples": checks, "generated_tokens": row["generated_tokens"]}


def assisted_prompt(record, files, failed, cases, suite_root, previous):
    evidence = failed.get("compiler_error", failed["status"])
    failure = next((row for row in failed.get("examples", []) if row["status"] != "sample_pass"), None)
    if failure is not None:
        case = next(case for case in cases if case["number"] == failure["number"])
        data = (suite_root / case["input_path"]).read_text()
        expected = (suite_root / case["output_path"]).read_text()
        evidence = (f"Example {failure['number']} ({failure['status']})\n"
                    f"Input excerpt:\n{data[:1200]}\nExpected output excerpt:\n{expected[:1000]}\n"
                    f"Actual output excerpt:\n{failure.get('actual_excerpt', '(no output captured)')}")
    return (f"{record['prompt']}\n\nPrevious attempt:\n{previous or '(no complete C++ extracted)'}"
            f"\n\nVerifier feedback:\n{evidence}\n\nVerified lesson:\n{record['rationale']}"
            f"\n\nVerified optimized C++ for this problem:\n{files['after.cpp']}"
            f"\n\nCompiler assembly for the verified rewrite:\n{files['after.s']}"
            "\n\nUse the verified reference and the failure evidence to return a correct complete C++17 "
            "program. Preserve the required behavior. Put the program in a cpp code block.")


def evaluate(args, records, index, meta, suite, suite_path):
    compiler = subprocess.check_output(["g++", "--version"], text=True).splitlines()[0]
    target = subprocess.check_output(["g++", "-dumpmachine"], text=True).strip()
    if ((compiler, target) != (meta["compiler"]["version"], meta["compiler"]["target"])
            or sha(Path(scorer.__file__)) != SCORER_SHA):
        raise ValueError("Use the audited NYU host compiler and scorer")

    arm_path = args.run / args.arm
    stage = arm_path / args.round
    contexts_path = args.run / "first_contexts.json" if args.round == "first" else stage / "contexts.json"
    contexts = load(contexts_path)
    if args.round == "first" and contexts != first_contexts(records):
        raise ValueError("First-attempt prompts differ from the frozen training inputs")
    if args.round == "assisted":
        first = load(arm_path / "first/results.json")
        if set(contexts) != {pid for pid, row in first.items() if row["status"] != "sample_pass"}:
            raise ValueError("Assisted retry IDs differ from first-attempt failures")
    if contexts:
        config = load(stage / args.arm / "run_meta.json")
        expected = {"method": args.arm, "model": MODEL, "revision": REVISION, "do_sample": False,
                    "max_new_tokens": OUTPUT_CAP, "validation_ids": sorted(contexts),
                    "revision_contexts_sha256": sha(contexts_path)}
        if any(config.get(key) != value for key, value in expected.items()):
            raise ValueError("Candidate generation metadata does not match the run")
    results, retry = {}, {}
    for record in records:
        pid = record["problem_id"]
        if pid not in contexts:
            continue
        cases = verified_cases(suite_path.parent, suite["problems"][pid])
        folder = stage / args.arm / pid
        result = check_candidate(folder, pid, args.arm, contexts[pid]["retry_prompt"], cases, suite_path.parent,
                                 index[pid], meta["assembly"]["weights"])
        results[pid] = result
        print(f"{args.arm}/{args.round}/{pid}: {result['status']}", flush=True)
        if args.round == "first" and result["status"] != "sample_pass":
            files = files_for(args.review, pid, record["pair"])
            if digest_text(files["after.s"]) != record["after_asm_sha256"]:
                raise ValueError(f"Verified after-assembly changed: {pid}")
            previous = folder / "solution.cpp"
            if previous.is_file():
                value = load(folder / "generation.json")
                if value.get("source_sha256") != sha(previous):
                    raise ValueError(f"Previous rewrite changed: {pid}")
            previous_code = previous.read_text() if previous.is_file() else None
            retry[pid] = {"retry_prompt": assisted_prompt(record, files, result, cases, suite_path.parent, previous_code),
                          "first_generated_tokens": result["generated_tokens"]}
    save(stage / "results.json", results)
    if args.round == "first":
        next_path = arm_path / "assisted"
        next_path.mkdir(exist_ok=True)
        save(next_path / "contexts.json", retry)
        print(f"{args.arm}: {len(records)-len(retry)}/{len(records)} passed independently", flush=True)
        return
    independent = {pid for pid, row in first.items() if row["status"] == "sample_pass"}
    rescued = {pid for pid, row in results.items() if row["status"] == "sample_pass"}
    summary = {"arm": args.arm, "problems": len(records), "first_attempt_passes": len(independent),
               "assisted_retries": len(results), "assisted_recoveries": len(rescued),
               "passes_including_assistance": len(independent | rescued),
               "independent_passing_ids": sorted(independent), "rescued_ids": sorted(rescued),
               "unresolved_ids": sorted(set(first) - independent - rescued)}
    save(arm_path / "correctness_summary.json", summary)
    print(json.dumps(summary, indent=2), flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("phase", choices=("snapshot", "train", "generate", "evaluate"))
    for name in ("work", "project", "review", "run"):
        parser.add_argument("--" + name, type=Path, required=True)
    parser.add_argument("--arm", choices=("base", "trained"))
    parser.add_argument("--round", choices=("first", "assisted"))
    args = parser.parse_args()
    root = args.project / "grpo_inputs"
    index, _, _, meta, audit = inputs(root, 1, 42)
    suite_path = args.work / "grpo/original-examples-v2/manifest.json"
    suite = load_suite(suite_path, audit)
    if args.phase == "snapshot":
        snapshot(args, index, suite, suite_path)
        return
    path = args.run / "snapshot.json"
    frozen = load(path)
    records = frozen["records"]
    if (len({row["problem_id"] for row in records}) != COUNT
            or any(suite["problems"][row["problem_id"]]["split"] != "training" for row in records)
            or sha(suite_path) != frozen["example_suite_sha256"]):
        raise ValueError("Invalid frozen training snapshot")
    if not args.arm or (args.phase != "train" and not args.round):
        parser.error("Provide the arm and, for generation or evaluation, the round")
    if args.phase == "train":
        if args.arm != "trained":
            parser.error("Only the trained arm has a LoRA adapter")
        train_adapter(args, records, sha(path))
    elif args.phase == "generate":
        generation(args, sha(path), index, audit)
    else:
        evaluate(args, records, index, meta, suite, suite_path)


if __name__ == "__main__":
    main()
