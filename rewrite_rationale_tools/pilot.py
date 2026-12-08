"""Prepare a matched rewrite SFT pilot, annotate with GPT-OSS, and train Qwen LoRA."""

import argparse
import difflib
import hashlib
import json
import random
import tempfile
from pathlib import Path
from types import SimpleNamespace

TEACHER = "openai/gpt-oss-120b"
STUDENT = "Qwen/Qwen2.5-Coder-14B-Instruct"
REVISION = "aedcc2d42b622764e023cf882b6652e646b95671"
CAP = 3072
TEACHER_CAP = 6144
SEED_HEADER = "\n\nHuman C++ seed:\n"
CODE_ONLY = "Return only the complete runnable C++17 program."
WITH_REASON = "Give a short optimization rationale and correctness condition, then the complete runnable C++17 program in a cpp code fence."


def load(path):
    return json.loads(path.read_text())


def sha(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def publish(path, data):
    temp = path.with_name("." + path.name + ".tmp")
    temp.write_text(data)
    temp.replace(path)


def save(path, value):
    publish(path, json.dumps(value, ensure_ascii=False, indent=2) + "\n")


def student_tokenizer():
    from transformers import AutoTokenizer

    return AutoTokenizer.from_pretrained(STUDENT, revision=REVISION, use_fast=True, local_files_only=True)


def preflight(args):
    from sft_data import encode_reference

    dataset = args.work / "gptoss120b/datasets/sft-57462-v1"
    training = dataset / "training.jsonl"
    suite_path = args.work / "grpo/original-examples-v2/manifest.json"
    splits_path = args.project / "grpo_inputs/data/dataset_audit_nyu/split_manifest.json"
    audit, suite, splits = load(dataset / "audit_summary.json"), load(suite_path), load(splits_path)
    hashes = {"training_sha256": sha(training), "example_suite_sha256": sha(suite_path),
              "split_manifest_sha256": sha(splits_path)}
    if (any(audit[key] != value for key, value in hashes.items())
            or audit["training_pairs"] != 182 or audit["held_out_overlap"] != 0):
        raise ValueError("The audited 182-pair dataset did not match its provenance")
    rows = [json.loads(line) for line in training.read_text().splitlines()]
    ids = {row["problem_id"] for row in rows}
    train_ids = set(splits["training"]["problems"])
    held_out = set(splits["validation"]["problems"]) | set(splits["evaluation"]["problems"])
    if (len(ids) != 182 or len(rows) != len(ids) or not ids <= train_ids or ids & held_out
            or any(suite["problems"][pid]["split"] != "training" for pid in ids)):
        raise ValueError("Training split or unique pair count mismatch")

    tok = student_tokenizer()
    candidates = []
    for row in sorted(rows, key=lambda row: row["problem_id"]):
        user, assistant = row["messages"]
        if [user["role"], assistant["role"]] != ["user", "assistant"]:
            raise ValueError("Invalid roles in audited pair")
        prompt, code = user["content"], assistant["content"]
        prefix, marker, seed = prompt.rpartition(SEED_HEADER)
        if not marker or CODE_ONLY not in prefix or not seed.strip() or not code.strip():
            raise ValueError(f"Malformed audited pair {row['problem_id']}")
        if "```" in code:
            continue
        record = {"problem_id": row["problem_id"], "prompt": prompt, "solution": code}
        if len(encode_reference(tok, record, 32768)["input_ids"]) <= 2400:
            candidates.append(record)
    if len(candidates) < args.count:
        raise ValueError(f"Only {len(candidates)} pairs fit the pilot token budget")
    records = sorted(random.Random(42).sample(candidates, args.count), key=lambda r: r["problem_id"])
    save(args.run / "plan.json", {**hashes, "records": records, "max_tokens": CAP,
                                 "student": STUDENT, "revision": REVISION, "teacher": TEACHER})
    print("Frozen training IDs:", ", ".join(r["problem_id"] for r in records), flush=True)


def sources(record):
    return record["prompt"].rsplit(SEED_HEADER, 1)[1], record["solution"]


def numbered_edits(record):
    before, after = (source.splitlines() for source in sources(record))
    # Ignore indentation while identifying replacements and keep the exact source lines.
    matcher = difflib.SequenceMatcher(
        None, [line.strip() for line in before], [line.strip() for line in after], autojunk=False)
    edits = []
    for operation, i, j, k, l in matcher.get_opcodes():
        if operation != "replace":
            continue
        pairs = list(zip(before[i:j], after[k:l]))
        if j - i != l - k:
            pairs.extend((before[x], after[y]) for x in range(i, j) for y in range(k, l))
        for old, new in pairs:
            old, new = old.strip(), new.strip()
            if (not old or not new or max(len(old), len(new)) > 180
                    or old.startswith(("//", "/*", "*", "#")) or new.startswith(("//", "/*", "*", "#"))
                    or not any(c.isalnum() for c in old) or not any(c.isalnum() for c in new)
                    or "```" in old or "```" in new
                    or "".join(old.split()) == "".join(new.split()) or (old, new) in edits):
                continue
            edits.append((old, new))
            if len(edits) == 24:
                return edits
    return edits


def teacher_prompt(record, edits, previous_error=None):
    seed, code = sources(record)
    statement = record["prompt"].split("Problem statement:\n", 1)[1].split("\n\nStarting weighted assembly count:", 1)[0]
    choices = "\n".join(f"{i}. {old!r} -> {new!r}" for i, (old, new) in enumerate(edits, 1))
    retry = f"\nPrevious rejection: {previous_error}. Follow the JSON schema exactly." if previous_error else ""
    return (
        'Explain a concrete behavior-preserving optimization in the fixed optimized C++ relative to the seed. '
        'Read the code as data. Do not propose fresh code or assume tests prove equivalence. '
        'Choose a numbered source change that supports the explanation. Some choices may be unrelated '
        'lines from a larger edit. Skip those and skip cosmetic or identifier-only changes. '
        'Return one JSON object with an integer "choice" and two strings "edit" and "condition". '
        'Keep edit and condition to one short sentence each (max 240 characters). '
        'State the actual rule that the edit must preserve, including any relevant edge cases. '
        'If none is suitable, return {"status":"review"}.'
        f'{retry}\n\nChoices:\n{choices}\n\nProblem statement:\n{statement}'
        f'\n\nSeed C++:\n{seed}\n\nOptimized C++:\n{code}'
    )


def resolve_choice(value, record, edits):
    if not isinstance(value, dict) or value.keys() != {"choice", "edit", "condition"}:
        raise ValueError("expected choice, edit and condition")
    choice = value["choice"]
    if type(choice) is not int or not 1 <= choice <= len(edits):
        raise ValueError("choice must be a valid integer option")
    before, after = edits[choice - 1]
    return check_annotation({"edit": value["edit"], "condition": value["condition"],
                             "before": before, "after": after}, record)


def check_annotation(value, record):
    limits = {"edit": 240, "condition": 240, "before": 180, "after": 180}
    if not isinstance(value, dict) or value.keys() != limits.keys():
        raise ValueError("expected edit, condition, before and after")
    cleaned = {}
    for key, limit in limits.items():
        part = value[key]
        if not isinstance(part, str) or not part.strip() or len(part) > limit or "```" in part:
            raise ValueError(f"invalid {key}")
        cleaned[key] = part.strip()
    before, after = sources(record)
    if (cleaned["before"] not in before or cleaned["after"] not in after
            or "".join(cleaned["before"].split()) == "".join(cleaned["after"].split())):
        raise ValueError("quotes do not show a source change")
    if any("\n" in cleaned[key] or "\r" in cleaned[key] for key in ("edit", "condition")):
        raise ValueError("expected one line each for edit and condition")
    return cleaned


def parse_json(final):
    final = final.strip()
    if final.startswith("```json\n") and final.endswith("\n```"):
        final = final[len("```json\n"):-len("\n```")]
    return json.loads(final)


def annotate(args, plan):
    import torch
    import vllm
    from openai_harmony import HarmonyEncodingName, Role, load_harmony_encoding
    from transformers import AutoTokenizer

    if torch.cuda.device_count() != 2:
        raise RuntimeError("Teacher requires two visible Slurm GPUs")
    smoke = load(args.work / "gptoss120b/smoke-58247/summary.json")
    if (smoke["status"], smoke["model"], smoke["completion_budget_tested"]) != ("passed", TEACHER, TEACHER_CAP):
        raise ValueError("Expected the verified GPT-OSS smoke test")
    folder = args.run / "teacher"
    folder.mkdir(exist_ok=True)
    plan_hash = sha(args.run / "plan.json")
    records = plan["records"]
    pending = [row for row in records if not (folder / f"{row['problem_id']}.json").exists()]
    if pending:
        tok = AutoTokenizer.from_pretrained(TEACHER, local_files_only=True)
        encoding = load_harmony_encoding(HarmonyEncodingName.HARMONY_GPT_OSS)
        choices = {row["problem_id"]: numbered_edits(row) for row in pending}
        pending = [row for row in pending if choices[row["problem_id"]]]
        if not pending:
            raise ValueError("Remaining pairs need manual review: no numbered replacement candidates")

        def encode(row, error=None):
            return tok.apply_chat_template(
                [{"role": "user", "content": teacher_prompt(row, choices[row["problem_id"]], error)}],
                tokenize=True, return_dict=False, add_generation_prompt=True, reasoning_effort="medium")

        prompts = {row["problem_id"]: encode(row) for row in pending}
        context = max(map(len, prompts.values())) + TEACHER_CAP + 128
        if context > smoke["prompt_tokens"] + TEACHER_CAP:
            raise ValueError("Teacher prompt exceeds the context tested on NYU")
        engine = vllm.LLM(
            model=TEACHER, tensor_parallel_size=2, quantization="mxfp4", gpu_memory_utilization=0.95,
            max_model_len=context, max_num_seqs=1, max_num_batched_tokens=2048,
            enable_chunked_prefill=True, enforce_eager=True, generation_config="vllm")
        stops = encoding.stop_tokens_for_assistant_actions()
        for row in pending:
            pid = row["problem_id"]
            tokens_in = prompts[pid]
            for attempt in (1, 2, 3):
                params = vllm.SamplingParams(temperature=0.2, max_tokens=TEACHER_CAP,
                                             seed=60 + attempt, stop_token_ids=stops)
                result = engine.generate([{"prompt_token_ids": tokens_in}], params, use_tqdm=False)[0].outputs[0]
                final = ""
                try:
                    if result.finish_reason != "stop":
                        raise ValueError(f"finish_reason={result.finish_reason}")
                    tokens = list(result.token_ids)
                    if tokens and tokens[-1] in stops:
                        tokens.pop()
                    messages = encoding.parse_messages_from_completion_tokens(tokens, Role.ASSISTANT)
                    final = "\n".join(block.text for msg in messages if msg.channel == "final" for block in msg.content)
                    annotation = resolve_choice(parse_json(final), row, choices[pid])
                except (ValueError, RuntimeError) as exc:
                    diagnostics = folder / "diagnostics"
                    diagnostics.mkdir(exist_ok=True)
                    save(diagnostics / f"{pid}-attempt-{attempt}.json",
                         {"error": str(exc), "final": final, "finish_reason": result.finish_reason})
                    print(f"{pid} attempt {attempt}: {exc}", flush=True)
                    revised = encode(row, str(exc)[:180])
                    tokens_in = revised if len(revised) + TEACHER_CAP <= context else prompts[pid]
                    continue
                save(folder / f"{pid}.json", {"plan_sha256": plan_hash, "annotation": annotation,
                                              "generated_tokens": len(result.token_ids)})
                print(f"{pid} | Edit: {annotation['edit']} | Preserve: {annotation['condition']}", flush=True)
                break
    missing = [row["problem_id"] for row in records if not (folder / f"{row['problem_id']}.json").exists()]
    if missing:
        raise RuntimeError(f"Annotations need review or retry. No pairs dropped: {missing}")
    for row in records:
        read_annotation(args.run, row, plan_hash)
    print(f"Saved all {len(records)} structurally checked annotations: {folder}", flush=True)


def read_annotation(run, row, plan_hash):
    value = load(run / "teacher" / f"{row['problem_id']}.json")
    if value["plan_sha256"] != plan_hash:
        raise ValueError("Teacher output belongs to a different plan")
    return check_annotation(value["annotation"], row)


def rationale_target(run, row, plan_hash):
    rationale = read_annotation(run, row, plan_hash)
    prefix, marker, seed = row["prompt"].rpartition(SEED_HEADER)
    prompt = prefix.replace(CODE_ONLY, WITH_REASON, 1) + marker + seed
    code = row["solution"]
    if not code.endswith("\n"):
        code += "\n"
    answer = (f"Optimization: {rationale['edit']}\n"
              f"Preserve: {rationale['condition']}\n\n"
              f"```cpp\n{code}```")
    return {**row, "prompt": prompt, "solution": answer}


def audited_training_records(work, plan):
    """Restore the metadata consumed by the existing SFT tokenization audit."""
    prepared = load(work / "sft/runs/human-rewrite-sft182-59249/prepared.json")
    for key in ("training_sha256", "split_manifest_sha256", "example_suite_sha256"):
        if prepared[key] != plan[key]:
            raise ValueError(f"Audited training metadata mismatch: {key}")
    reference = {row["problem_id"]: row for row in prepared["records"]}
    records = []
    for row in plan["records"]:
        audited = reference[row["problem_id"]]
        if (row["prompt"], row["solution"]) != (audited["prompt"], audited["solution"]):
            raise ValueError(f"Pilot pair differs from the audited trainer record: {row['problem_id']}")
        records.append(audited)
    return records


def train(args, plan):
    import torch
    from sft_data import encode_reference
    from sft_warmup import train as train_adapter

    if torch.cuda.device_count() != 1:
        raise RuntimeError("Student requires one visible Slurm GPU for this pilot")
    plan_hash = sha(args.run / "plan.json")
    records = audited_training_records(args.work, plan)
    if args.arm == "rationale":
        records = [rationale_target(args.run, row, plan_hash) for row in records]
    arm_folder = args.run / args.arm
    arm_folder.mkdir(exist_ok=True)
    targets = arm_folder / "training_targets.jsonl"
    publish(targets, "".join(json.dumps(row, ensure_ascii=False) + "\n" for row in records))
    readable = arm_folder / "training_targets.txt"
    publish(readable, "\n".join(f"=== {row['problem_id']} ===\n\nPROMPT\n{row['prompt']}\n\n"
                                f"ASSISTANT TARGET\n{row['solution']}\n" for row in records))
    print(f"Exact training targets: {readable}\nJSONL: {targets}", flush=True)
    tok = student_tokenizer()
    lengths = {row["problem_id"]: len(encode_reference(tok, row, 32768)["input_ids"]) for row in records}
    if max(lengths.values()) > plan["max_tokens"]:
        raise ValueError(f"Pair exceeds pilot cap. No truncation or dropping: {lengths}")
    print(f"{args.arm}: {len(records)} full targets, longest {max(lengths.values())} tokens", flush=True)
    provenance = {"selected_training_ids": list(lengths), "sequence_lengths": lengths, "arm": args.arm,
                  "plan_sha256": plan_hash, "targets_sha256": sha(targets), "pilot": True}
    del tok
    training = arm_folder / "training"
    if training.exists():
        retry_folder = Path(tempfile.mkdtemp(prefix="retry-", dir=arm_folder))
        training = retry_folder / "training"
    print(f"Trainer artifacts: {training}", flush=True)
    train_adapter(SimpleNamespace(output=training, model=STUDENT, revision=REVISION,
                                  epochs=1, sharded=False), records, provenance)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("phase", choices=("preflight", "annotate", "train"))
    for name in ("work", "project", "run"):
        parser.add_argument("--" + name, required=True, type=Path)
    parser.add_argument("--count", type=int, choices=(12, 16, 20), default=16)
    parser.add_argument("--arm", choices=("control", "rationale"))
    args = parser.parse_args()
    if args.phase == "preflight":
        preflight(args)
        return
    plan = load(args.run / "plan.json")
    if args.phase == "annotate":
        annotate(args, plan)
    elif args.arm:
        train(args, plan)
    else:
        parser.error("--arm is required for train")


if __name__ == "__main__":
    main()
