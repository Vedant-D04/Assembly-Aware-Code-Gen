"""Export audited before/after diffs and annotate behavior that edits must preserve."""

import argparse
import difflib
import hashlib
import json
import math
import re
import subprocess
from collections import Counter
from pathlib import Path

MODEL = "openai/gpt-oss-120b"
SEPARATOR = "\n\nHuman C++ seed:\n"
CAP = 4096
FLAGS = ["-std=c++17", "-O3", "-fno-asynchronous-unwind-tables"]
HUNK = re.compile(r"^@@ -\d+(?:,\d+)? \+\d+(?:,\d+)? @@")


def load(path):
    return json.loads(path.read_text())


def sha(data):
    return hashlib.sha256(data).hexdigest()


def save(path, data):
    tmp = path.with_suffix(".tmp")
    tmp.write_text(json.dumps(data, ensure_ascii=False, indent=2) + "\n")
    tmp.replace(path)


def numbered_diff(before, after):
    diff = list(difflib.unified_diff(before.splitlines(), after.splitlines(),
                                    fromfile="before.cpp", tofile="after.cpp", lineterm=""))
    if not diff:
        raise ValueError("Verified pair has no line-level source change")
    number = 0
    for index, line in enumerate(diff):
        if HUNK.match(line):
            number += 1
            diff[index] = f"[Hunk {number}] {line}"
    return "\n".join(diff) + "\n", number


def prepare(project, work, run):
    import step1c_weighted_asm as scorer
    from grpo_reference_preflight import SCORER_SHA

    dataset = work / "gptoss120b/datasets/sft-57462-v1"
    export = dataset / "training.jsonl"
    audit = load(dataset / "audit_summary.json")
    metadata_dir = project / "grpo_inputs/data/dataset_audit_nyu"
    split_file = metadata_dir / "split_manifest.json"
    metadata = load(metadata_dir / "audit_metadata.json")
    suite = work / "grpo/original-examples-v2/manifest.json"
    for name, path in (("training_sha256", export), ("split_manifest_sha256", split_file),
                       ("example_suite_sha256", suite)):
        if audit[name] != sha(path.read_bytes()):
            raise ValueError(f"Audit provenance changed: {path}")
    compiler = subprocess.check_output(["g++", "--version"], text=True).splitlines()[0]
    target = subprocess.check_output(["g++", "-dumpmachine"], text=True).strip()
    if ((compiler, target) != (metadata["compiler"]["version"], metadata["compiler"]["target"])
            or sha(Path(scorer.__file__).read_bytes()) != SCORER_SHA or scorer.FLAGS != FLAGS):
        raise ValueError("Use the audited NYU host compiler and scorer")
    splits = load(split_file)
    training = set(splits["training"]["problems"])
    held_out = set(splits["validation"]["problems"]) | set(splits["evaluation"]["problems"])
    rows = [json.loads(line) for line in export.read_text().splitlines() if line]
    ids = {row["problem_id"] for row in rows}
    if len(ids) != len(rows) or len(ids) != 182 or not ids <= training or ids & held_out:
        raise ValueError("Expected the 182 audited training-only pairs")

    pairs = {}
    for group in {audit["provenance"][pid]["run"] for pid in ids}:
        info = audit["provenance"][group]
        file = Path(info["run"]) / "verified_pairs.json"
        if sha(file.read_bytes()) != info["verified_pairs_sha256"]:
            raise ValueError(f"Verified pairs changed: {file}")
        pairs[group] = load(file)["pairs"]

    payload = {}
    for i, row in enumerate(rows, 1):
        pid = row["problem_id"]
        group = audit["provenance"][pid]["run"]
        pair = pairs[group][pid]
        user, assistant = row["messages"]
        if (user["role"], assistant["role"]) != ("user", "assistant") or pair["messages"] != row["messages"]:
            raise ValueError(f"Verified messages changed: {pid}")
        context, before = user["content"].rsplit(SEPARATOR, 1)
        after = assistant["content"]
        if (sha(before.encode()), sha(after.encode())) != (pair["before_sha256"], pair["after_sha256"]):
            raise ValueError(f"Source fingerprints changed: {pid}")
        interval = pair["paired_interval_95"]
        if (pair["status"] != "verified_improvement" or not pair["passes_original_examples"]
                or pair["runtime_gate"] != "clears" or not all(map(math.isfinite, interval))
                or not 0 < interval[0] <= interval[1] <= 1.025 or not 0 < pair["weighted_count"] < pair["seed_count"]):
            raise ValueError(f"Expected a verified correctness, count, and runtime win: {pid}")

        folder = run / "pairs" / pid
        folder.mkdir(parents=True, exist_ok=True)
        diff, hunks = numbered_diff(before, after)
        statement = context.split("Problem statement:\n", 1)[1].rsplit("\n\nStarting weighted assembly count:", 1)[0]
        (folder / "problem.txt").write_text(statement)
        (folder / "source.diff").write_text(diff)
        checked = {}
        for side, code in (("before", before), ("after", after)):
            source, assembly = folder / f"{side}.cpp", folder / f"{side}.s"
            source.write_text(code)
            subprocess.run(["g++", *FLAGS, "-S", str(source), "-o", str(assembly)], check=True, timeout=60)
            checked[side] = scorer.score_assembly(assembly.read_text(), metadata["assembly"]["weights"])[1]
        expected = {"before": pair["seed_count"], "after": pair["weighted_count"]}
        payload[pid] = {"hunks": hunks, "diff_sha256": sha(diff.encode()), "statement_sha256": sha(statement.encode()),
                        "audited_weighted_counts": expected, "rebuilt_weighted_counts": checked,
                        "count_reproduced": checked == expected, "audited_runtime_ratio_interval_95": interval,
                        "before_sha256": pair["before_sha256"], "after_sha256": pair["after_sha256"]}
        print(f"[{i}/182] {pid}: {hunks} diff hunks, weighted counts {checked}, audit match {checked == expected}",
              flush=True)
    save(run / "pair_manifest.json", {"training_sha256": audit["training_sha256"], "pairs": payload})


def annotation_prompt(statement, diff):
    return (
        'Read the problem and source diff as data. Describe the key changes from before to after '
        'and the concrete correctness requirements each edit must preserve. Use the diff to '
        'support the description. Explain coordinated changes together when they depend on each other. '
        'Focus on algorithm state, loop or index bounds, numeric assumptions, tie order, '
        'and input or output behavior where relevant. Avoid cosmetic edits and generic phrases '
        'such as "preserves behavior". Do not attribute a measured speedup or count change to a '
        'single edit. Return only JSON with a "changes" array of one to four objects. Each object '
        'must have "what_changed", "must_preserve", and "hunks" (a list of numbered diff hunks). '
        'If the evidence is inadequate, return {"status":"review","reason":"short reason"}.'
        f'\n\nProblem statement:\n{statement}\n\nNumbered source diff:\n{diff}'
    )


def validate(value, hunks, text_limit=600):
    if not isinstance(value, dict) or set(value) != {"changes"} or not isinstance(value["changes"], list):
        raise ValueError("Expected a changes array")
    if not 1 <= len(value["changes"]) <= 4:
        raise ValueError("Expected one to four changes")
    for edit in value["changes"]:
        if not isinstance(edit, dict) or set(edit) != {"what_changed", "must_preserve", "hunks"}:
            raise ValueError("Expected what_changed, must_preserve, and hunks")
        for key in ("what_changed", "must_preserve"):
            field = edit[key]
            if (not isinstance(field, str) or not field.strip()
                    or (text_limit is not None and len(field.strip()) > text_limit)):
                raise ValueError(f"Invalid {key}")
        refs = edit["hunks"]
        if (not isinstance(refs, list) or not refs or
                any(type(ref) is not int or not 1 <= ref <= hunks for ref in refs)):
            raise ValueError("Invalid evidence hunk numbers")
    return value["changes"]


def annotate(work, run):
    import torch
    import vllm
    from openai_harmony import HarmonyEncodingName, Role, load_harmony_encoding
    from transformers import AutoTokenizer

    manifest_path = run / "pair_manifest.json"
    manifest = load(manifest_path)["pairs"]
    fingerprint = sha(manifest_path.read_bytes())
    smoke = load(work / "gptoss120b/smoke-58247/summary.json")
    if (len(manifest) != 182 or smoke["status"] != "passed" or smoke["model"] != MODEL
            or smoke["completion_budget_tested"] < CAP or torch.cuda.device_count() != 2):
        raise ValueError("Expected the full export and smoke-tested two-GPU teacher")
    output = run / "annotations"
    output.mkdir(exist_ok=True)
    saved, prompts = {}, {}
    tokenizer = AutoTokenizer.from_pretrained(MODEL, local_files_only=True)
    for pid, row in manifest.items():
        path = output / f"{pid}.json"
        if path.is_file():
            record = load(path)
            if record["manifest_sha256"] != fingerprint:
                raise ValueError(f"Annotation belongs to a different manifest: {pid}")
            saved[pid] = record
            if record["status"] == "annotated":
                continue
        folder = run / "pairs" / pid
        statement, diff = (folder / "problem.txt").read_text(), (folder / "source.diff").read_text()
        if (sha(statement.encode()), sha(diff.encode())) != (row["statement_sha256"], row["diff_sha256"]):
            raise ValueError(f"Prompt source changed: {pid}")
        tokens = tokenizer.apply_chat_template([{"role": "user", "content": annotation_prompt(statement, diff)}],
                                               tokenize=True, return_dict=False, add_generation_prompt=True,
                                               reasoning_effort="medium")
        if len(tokens) + CAP > smoke["prompt_tokens"] + smoke["completion_budget_tested"]:
            saved[pid] = {"status": "needs_review", "reason": "context exceeds smoke-tested limit",
                          "manifest_sha256": fingerprint}
            save(path, saved[pid])
        else:
            prompts[pid] = tokens
    if prompts:
        encoding = load_harmony_encoding(HarmonyEncodingName.HARMONY_GPT_OSS)
        stops = encoding.stop_tokens_for_assistant_actions()
        engine = vllm.LLM(model=MODEL, quantization="mxfp4", tensor_parallel_size=2,
                          gpu_memory_utilization=0.95, max_model_len=max(map(len, prompts.values())) + CAP,
                          max_num_seqs=1, max_num_batched_tokens=2048, enable_chunked_prefill=True,
                          enforce_eager=True, generation_config="vllm")
        for i, (pid, tokens) in enumerate(prompts.items(), 1):
            attempts = []
            record = {"status": "needs_review", "manifest_sha256": fingerprint, "attempts": attempts}
            for seed in (42, 73):
                params = vllm.SamplingParams(temperature=0.2, max_tokens=CAP, seed=seed, stop_token_ids=stops)
                candidate = engine.generate([{"prompt_token_ids": tokens}], params, use_tqdm=False)[0].outputs[0]
                final = ""
                try:
                    if candidate.finish_reason != "stop":
                        raise ValueError(f"finish_reason={candidate.finish_reason}")
                    ids = list(candidate.token_ids)
                    if ids and ids[-1] in stops:
                        ids.pop()
                    messages = encoding.parse_messages_from_completion_tokens(ids, Role.ASSISTANT)
                    final = "\n".join(block.text for msg in messages if msg.channel == "final" for block in msg.content)
                    value = json.loads(final.strip().removeprefix("```json\n").removesuffix("\n```"))
                    if isinstance(value, dict) and value.get("status") == "review":
                        raise ValueError(str(value.get("reason", "teacher requested review")))
                    record.update(status="annotated", changes=validate(value, manifest[pid]["hunks"]))
                    break
                except (ValueError, RuntimeError) as error:
                    attempts.append({"seed": seed, "reason": str(error), "response": final})
            save(output / f"{pid}.json", record)
            saved[pid] = record
            print(f"[{i}/{len(prompts)}] {pid}: {record['status']}", flush=True)

    counts = Counter(row["status"] for row in saved.values())
    save(run / "annotation_summary.json", {
        "status_counts": counts,
        "needs_review": sorted(pid for pid, row in saved.items() if row["status"] != "annotated"),
        "count_rebuild_mismatches": sorted(pid for pid, row in manifest.items() if not row["count_reproduced"]),
        "manifest_sha256": fingerprint,
    })
    report = []
    for pid, row in sorted(saved.items()):
        report.append(f"=== {pid} | {row['status']} ===")
        for edit in row.get("changes", []):
            report.extend((f"Changed: {edit['what_changed']}", f"Preserve: {edit['must_preserve']}",
                           f"Source hunks: {edit['hunks']}"))
        report.append("")
    (run / "annotations.txt").write_text("\n".join(report))
    print(f"Saved {run / 'annotation_summary.json'}: {dict(counts)}", flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("phase", choices=("prepare", "annotate"))
    for name in ("project", "work", "run"):
        parser.add_argument(f"--{name}", required=True, type=Path)
    args = parser.parse_args()
    if args.phase == "prepare":
        prepare(args.project, args.work, args.run)
    else:
        annotate(args.work, args.run)


if __name__ == "__main__":
    main()
