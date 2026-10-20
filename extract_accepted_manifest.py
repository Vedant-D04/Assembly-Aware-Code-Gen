#!/usr/bin/env python3
"""
Extract Accepted Manifest — ultra-fast scanner.
Scans CodeNet metadata CSVs for the 747 target problems in data/data_prep_index.jsonl,
filters for accepted C++ solutions that exist locally, and outputs a single JSONL manifest:
data/accepted_manifest.jsonl
"""

import csv
import json
import os
from pathlib import Path

def main():
    root = Path(".").resolve()
    index_file = root / "data" / "data_prep_index.jsonl"
    meta_dir_full = root / "Project_CodeNet-full" / "metadata"
    meta_dir_clean = root / "Project_CodeNet" / "metadata"
    output_manifest = root / "data" / "accepted_manifest.jsonl"

    meta_dir = meta_dir_full if meta_dir_full.exists() else meta_dir_clean
    if not meta_dir.exists():
        raise FileNotFoundError(f"Neither {meta_dir_full} nor {meta_dir_clean} found.")

    if not index_file.exists():
        raise FileNotFoundError(f"{index_file} not found.")

    # 1. Load problem IDs from index
    problem_ids = []
    with open(index_file) as f:
        for line in f:
            if line.strip():
                prob = json.loads(line)
                problem_ids.append(prob["problem_id"])

    print(f"Loaded {len(problem_ids)} target problems from {index_file}")

    total_accepted_cpp = 0
    missing_sources = 0

    with open(output_manifest, "w") as out_f:
        for idx, pid in enumerate(problem_ids, 1):
            csv_path = meta_dir / f"{pid}.csv"
            cpp_dir = root / "Project_CodeNet" / "data" / pid / "C++"

            if not csv_path.exists():
                print(f"  Warning: metadata CSV for {pid} not found at {csv_path}")
                continue

            # Pre-scan existing cpp files for O(1) in-memory lookup
            existing_files = set()
            if cpp_dir.exists():
                with os.scandir(cpp_dir) as it:
                    for entry in it:
                        if entry.name.endswith(".cpp") and entry.is_file():
                            existing_files.add(entry.name)

            with open(csv_path, newline="", errors="replace") as f:
                reader = csv.DictReader(f)
                for r in reader:
                    if r.get("status") == "Accepted" and r.get("language") == "C++":
                        sid = r["submission_id"]
                        ext = r.get("filename_ext") or "cpp"
                        filename = f"{sid}.{ext}"
                        rel_src_path = f"Project_CodeNet/data/{pid}/C++/{filename}"

                        if filename not in existing_files:
                            missing_sources += 1
                            continue

                        rec = {
                            "problem_id": pid,
                            "submission_id": sid,
                            "source_path": rel_src_path,
                            "code_size": int(r.get("code_size") or 0),
                            "cpu_time": int(r.get("cpu_time") or 0)
                        }
                        out_f.write(json.dumps(rec) + "\n")
                        total_accepted_cpp += 1

            if idx % 100 == 0 or idx == len(problem_ids):
                print(f"  Scanned {idx}/{len(problem_ids)} problems... ({total_accepted_cpp} accepted C++ entries recorded)")

    print(f"\nDone! Extracted {total_accepted_cpp} accepted C++ submissions across {len(problem_ids)} problems.")
    if missing_sources > 0:
        print(f"Note: {missing_sources} accepted C++ entries in CSV were not present in Project_CodeNet/data/{pid}/C++/")
    print(f"Single manifest created at: {output_manifest}")

if __name__ == "__main__":
    main()
