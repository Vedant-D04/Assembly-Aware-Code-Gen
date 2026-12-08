"""Recover saved annotations rejected for lists or text length."""

import argparse
import json
from collections import Counter
from pathlib import Path

from review import load, save, sha, validate


def recover(record, hunk_count, keep_long_text=False):
    for attempt in record.get("attempts", []):
        if attempt.get("reason") not in {"Invalid must_preserve", "Invalid what_changed"}:
            continue
        try:
            raw = attempt["response"].strip()
            fence = "```"
            if raw.startswith(fence + "json\n") and raw.endswith("\n" + fence):
                raw = raw[len(fence + "json\n"):-len("\n" + fence)]
            value = json.loads(raw)
            changes = value.get("changes") if isinstance(value, dict) else None
            if not isinstance(changes, list) or not all(isinstance(edit, dict) for edit in changes):
                continue
            converted = 0
            for edit in changes:
                for key in ("what_changed", "must_preserve"):
                    value_at_key = edit.get(key)
                    if (isinstance(value_at_key, list) and value_at_key
                            and all(isinstance(item, str) and item.strip() for item in value_at_key)):
                        edit[key] = "\n".join(item.strip() for item in value_at_key)
                        converted += 1
            long_fields = sum(
                isinstance(edit.get(key), str) and len(edit[key].strip()) > 600
                for edit in changes for key in ("what_changed", "must_preserve")
            )
            if converted or (keep_long_text and long_fields):
                return {"changes": validate(value, hunk_count, text_limit=None if keep_long_text else 600),
                        "source_attempt_seed": attempt["seed"], "normalized_fields": converted,
                        "long_fields": long_fields, "semantic_review": "pending"}
        except ValueError:
            continue
    return None


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("run", type=Path)
    parser.add_argument("--keep-long-text", action="store_true",
                        help="Preserve text over the annotation cap in a separate review report")
    args = parser.parse_args()
    path = args.run / "pair_manifest.json"
    manifest = load(path)["pairs"]
    fingerprint = sha(path.read_bytes())
    counts = Counter()
    recovered, unresolved = {}, {}
    pending = []
    for pid, pair in sorted(manifest.items()):
        path = args.run / "annotations" / f"{pid}.json"
        if not path.is_file():
            pending.append(pid)
            continue
        record = load(path)
        if record["manifest_sha256"] != fingerprint:
            raise ValueError(f"Annotation belongs to another manifest: {pid}")
        counts[record["status"]] += 1
        if record["status"] != "needs_review":
            continue
        diff = args.run / "pairs" / pid / "source.diff"
        if sha(diff.read_bytes()) != pair["diff_sha256"]:
            raise ValueError(f"Source diff changed: {pid}")
        result = recover(record, pair["hunks"], args.keep_long_text)
        if result:
            recovered[pid] = result
        else:
            unresolved[pid] = [item["reason"] for item in record.get("attempts", [])] or [
                record.get("reason", "no saved attempts")]
    result = {"pair_count": len(manifest), "saved_status_counts": dict(counts),
              "recovered_format_only": len(recovered), "unresolved": unresolved, "pending": pending}
    output = args.run / ("annotation_format_recovery_extended.json" if args.keep_long_text
                         else "annotation_format_recovery.json")
    save(output, {**result, "manifest_sha256": fingerprint, "recovered": recovered})
    print(json.dumps(result, indent=2, ensure_ascii=False))
    print(f"Saved {output}")


if __name__ == "__main__":
    main()
