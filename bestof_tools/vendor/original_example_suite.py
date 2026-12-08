#!/usr/bin/env python3
"""Conservative extraction of dataset-provided examples, never generated cases."""

import hashlib
import json
import re
from pathlib import Path

HEADING = re.compile(
    r"^[ \t]*(?P<label>Sample[ \t]+Input|Sample[ \t]+Output|Output[ \t]+for[ \t]+(?:the[ \t]+)?Sample[ \t]+Input)"
    r"(?:[ \t]*(?P<number>\d+))?[ \t]*[:：]?[ \t]*$", re.I | re.M)


def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def normalise(value):
    return "\n".join(line.rstrip() for line in value.strip().splitlines())


def trim_blank_edges(value):
    lines = value.splitlines()
    while lines and not lines[0].strip():
        lines.pop(0)
    while lines and not lines[-1].strip():
        lines.pop()
    return "\n".join(lines)


def extract_examples(statement):
    """Require paired, numbered headings; flag uncertain text boundaries."""
    text = statement.replace("\r\n", "\n").replace("\r", "\n")
    headings = list(HEADING.finditer(text))
    if not headings or len(headings) % 2:
        raise ValueError("Missing or unmatched sample input/output headings")
    examples = []
    numbers = []
    for i in range(0, len(headings), 2):
        inp, out = headings[i:i + 2]
        if inp["label"].lower() != "sample input" or out["label"].lower() == "sample input":
            raise ValueError("Unexpected sample heading order")
        if inp["number"] != out["number"]:
            raise ValueError("Sample input/output numbers disagree")
        number = int(inp["number"]) if inp["number"] else 1
        if inp["number"] is None and len(headings) != 2:
            raise ValueError("Multiple unnumbered examples require review")
        numbers.append(number)
        input_text = trim_blank_edges(text[inp.end():out.start()])
        end = headings[i + 2].start() if i + 2 < len(headings) else len(text)
        output_region = trim_blank_edges(text[out.end():end])
        # Output explanations conventionally start a new paragraph. The native
        # example and human-reference execution must verify this convention.
        output_text = re.split(r"\n[ \t]*\n", output_region, maxsplit=1)[0]
        if output_text.strip() == "The ouput should be empty.":
            output_text = ""
        if not input_text or (not output_text and output_region.strip() != "The ouput should be empty."):
            raise ValueError("Empty or ambiguous example content requires review")
        examples.append({"number": number, "input": input_text + "\n", "output": output_text + "\n",
                         "origin": "original_problem_statement", "heading_offset": inp.start()})
    if numbers != sorted(set(numbers)):
        raise ValueError("Unordered or duplicate example numbers require review")
    return examples


def under(root, relative):
    if Path(relative).is_absolute() or ".." in Path(relative).parts:
        raise ValueError("Unsafe example path")
    path = (root / relative).resolve()
    path.relative_to(root.resolve())
    return path


def verified_cases(suite_root, entry):
    if entry.get("status") != "ready":
        raise ValueError("Problem has no fully audited original-example suite")
    result = []
    for case in entry["cases"]:
        for field, hash_key in [("input_path", "input_sha256"), ("output_path", "output_sha256")]:
            path = under(suite_root, case[field])
            if digest(path) != case[hash_key]:
                raise ValueError("Original-example file changed after audit")
        result.append(case)
    if not result:
        raise ValueError("Empty original-example suite")
    return result


def load_suite(path, audit):
    manifest = json.loads(path.read_text())
    if manifest.get("protocol") != "all_original_examples_v2" or not manifest.get("human_checks_complete"):
        raise ValueError("A completed host audit of all original examples is required")
    for name, expected in manifest["audit_hashes"].items():
        if digest(audit / name) != expected:
            raise ValueError("Suite belongs to a different dataset audit")
    splits = json.loads((audit / 'split_manifest.json').read_text())
    authoritative = {pid: split for split in ['training', 'validation', 'evaluation'] for pid in splits[split]['problems']}
    if set(manifest['problems']) != set(authoritative) or any(
            row['split'] != authoritative[pid] for pid, row in manifest['problems'].items()):
        raise ValueError('Suite split memberships differ from the authoritative split manifest')
    return manifest


def training_selection(manifest, count, seed):
    import random
    eligible = sorted(pid for pid, row in manifest["problems"].items()
                      if row["status"] == "ready" and row["split"] == "training")
    if count == 0:
        if not eligible:
            raise ValueError('No fully audited training problems')
        return eligible
    if not 1 <= count <= len(eligible):
        raise ValueError(f"Need 1..{len(eligible)} fully audited training problems")
    return sorted(random.Random(seed).sample(eligible, count))
