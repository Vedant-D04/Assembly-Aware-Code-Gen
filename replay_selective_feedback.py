#!/usr/bin/env python3
"""Measure the result of revising only first attempts that fail the examples."""

import argparse
import json
from pathlib import Path


def replay(first, revision):
    if not first or first.keys() != revision.keys():
        raise ValueError("First-attempt and revision cohorts must match")
    details = {}
    for pid, initial in sorted(first.items()):
        later = revision[pid]
        initial_tokens = initial["generated_tokens"]
        total_tokens = later["total_generated_tokens"]
        if total_tokens != initial_tokens + later["generated_tokens"]:
            raise ValueError(f"Revision token accounting differs on {pid}")
        use_revision = initial["status"] != "sample_pass"
        details[pid] = {
            "first_status": initial["status"], "revision_status": later["status"],
            "used_revision": use_revision, "first_tokens": initial_tokens,
            "always_revise_tokens": total_tokens,
            "selective_tokens": total_tokens if use_revision else initial_tokens,
            "selected_status": later["status"] if use_revision else initial["status"],
        }
    rows = details.values()
    first_tokens = sum(r["first_tokens"] for r in rows)
    always_tokens = sum(r["always_revise_tokens"] for r in rows)
    selective_tokens = sum(r["selective_tokens"] for r in rows)
    first_passes = sum(r["first_status"] == "sample_pass" for r in rows)
    always_passes = sum(r["revision_status"] == "sample_pass" for r in rows)
    rescued = [pid for pid, row in details.items()
               if row["used_revision"] and row["selected_status"] == "sample_pass"]
    preserved = [pid for pid, row in details.items()
                 if not row["used_revision"] and row["revision_status"] != "sample_pass"]
    return {
        "problems": len(details), "first_passes": first_passes, "always_revise_passes": always_passes,
        "selective_passes": first_passes + len(rescued), "revision_calls": len(details) - first_passes,
        "rescue_ids": rescued, "passes_preserved_by_skipping_revision": preserved,
        "first_generated_tokens": first_tokens, "always_revise_generated_tokens": always_tokens,
        "selective_generated_tokens": selective_tokens,
        "tokens_saved_vs_always_revise": always_tokens - selective_tokens,
        "token_savings_percent": 100 * (always_tokens - selective_tokens) / always_tokens if always_tokens else None,
        "per_problem": details,
    }


def by_method(report, method):
    rows = [r for r in report["results"] if r["method"] == method]
    selection = {r["problem_id"]: r for r in rows}
    if len(rows) != 100 or len(selection) != 100:
        raise ValueError(f"Expected 100 distinct validation results for {method}")
    return selection


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--evaluation", required=True, type=Path)
    parser.add_argument("--output", required=True, type=Path)
    args = parser.parse_args()

    def load_pair(pair):
        path = args.evaluation / "comparisons" / pair / "evaluation/comparison_summary.json"
        return json.loads(path.read_text())

    first_comparison = load_pair("first-vs-retry")
    first = by_method(first_comparison, "base")
    summary = {"scope": "saved_validation_original_examples", "source": str(args.evaluation.resolve()),
               "example_suite_sha256": first_comparison["example_suite_sha256"], "conditions": {}}
    for name, pair in (("plain_retry", "first-vs-retry"), ("compiler_feedback", "base-vs-correctness"),
                       ("compiler_feedback_grpo", "base-vs-full-reward")):
        report = load_pair(pair)
        if report["example_suite_sha256"] != summary["example_suite_sha256"]:
            raise ValueError(f"Example suite differs for {name}")
        result = replay(first, by_method(report, "trained"))
        summary["conditions"][name] = result
        print(f"{name}: always revise {result['always_revise_passes']}/100 passes, "
              f"selective {result['selective_passes']}/100 passes "
              f"({len(result['rescue_ids'])} rescues, {result['revision_calls']} revision calls)")
        print(f"  Generated tokens: {result['always_revise_generated_tokens']:,} -> "
              f"{result['selective_generated_tokens']:,}; saved {result['token_savings_percent']:.2f}%")
        print(f"  First passes preserved by skipping revision: {result['passes_preserved_by_skipping_revision']}")
    with args.output.open("x") as output:
        json.dump(summary, output, indent=2)
        output.write("\n")
    print(f"Saved {args.output}")


if __name__ == "__main__":
    main()
