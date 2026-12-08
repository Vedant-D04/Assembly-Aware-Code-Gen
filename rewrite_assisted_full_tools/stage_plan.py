"""Freeze the full-assembly cohort before any excerpt-based training."""

import argparse
import hashlib
import json
from pathlib import Path


PROVENANCE = (
    "review_manifest_sha256", "example_suite_sha256",
    "annotation_recovery_sha256", "training_export_sha256",
)


def plan(full, audit):
    if any(full[key] != audit[key] for key in PROVENANCE) or full["token_cap"] != audit["token_cap"]:
        raise ValueError("The length reports must use the same verified data and token budget")
    cap = full["token_cap"]
    full_pairs, audit_pairs = full["pairs"], audit["pairs"]
    if set(full_pairs) != set(audit_pairs) or len(full_pairs) != 182:
        raise ValueError("Expected reports for the same 182 pairs")
    for pid, row in full_pairs.items():
        if row["training_tokens_with_full_assembly"] != audit_pairs[pid]["training_tokens_with_full_assembly"]:
            raise ValueError(f"Full assembly token length changed between reports: {pid}")
    first = {pid for pid, row in full_pairs.items() if row["training_tokens_with_full_assembly"] <= cap}
    second = {pid for pid, row in audit_pairs.items() if (row["excerpt_audit"] or {}).get("status") == "fits"}
    blocked = set(full_pairs) - first - second
    if (len(first) != 59 or len(second) != 108 or len(blocked) != 15 or first & second
            or first != set(full["selected_training_ids"])
            or first | second != set(audit["selected_training_ids"])
            or blocked != set(audit["over_budget"])):
        raise ValueError("Expected the confirmed 59 full, 108 excerpt, and 15 over-budget pairs")
    return {
        **{key: full[key] for key in PROVENANCE},
        "token_cap": cap,
        "stage1_full_assembly_ids": sorted(first),
        "stage2_excerpt_ids": sorted(second),
        "blocked_ids": sorted(blocked),
    }


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("full_report", type=Path)
    parser.add_argument("excerpt_report", type=Path)
    parser.add_argument("output", type=Path)
    args = parser.parse_args()
    full, excerpt = args.full_report.read_bytes(), args.excerpt_report.read_bytes()
    excerpt_data = json.loads(excerpt)
    result = plan(json.loads(full), excerpt_data)
    result["full_report_sha256"] = hashlib.sha256(full).hexdigest()
    result["excerpt_report_sha256"] = hashlib.sha256(excerpt).hexdigest()
    result["excerpt_map_sha256"] = excerpt_data["excerpt_map_sha256"]
    with args.output.open("x") as stream:
        json.dump(result, stream, indent=2)
        stream.write("\n")
    print(f"Frozen 59 full-assembly pairs first, 108 excerpt pairs second, and 15 blocked pairs: {args.output}")


if __name__ == "__main__":
    main()
