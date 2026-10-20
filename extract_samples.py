#!/usr/bin/env python3

from pathlib import Path
import csv
import html
import os
import re
import shutil
import random

ROOT = Path("Project_CodeNet")
OUT_DIR = Path("codenet_samples")
OUT_CSV = Path("codenet_samples.csv")

# Pick:
# - one simple problem
# - one more complicated problem
PROBLEMS = ["p00001", "p00002"]

# Number of accepted C++ submissions to copy per problem
N_SUBMISSIONS = 6

OUT_DIR.mkdir(parents=True, exist_ok=True)

def copy_file(src, dst):
    if not src.exists():
        print("SKIPPED (not found):", src)
        return

    dst.parent.mkdir(parents=True, exist_ok=True)

    if dst.exists():
        try:
            os.chmod(dst, dst.stat().st_mode | 0o600)
        except OSError:
            pass

    shutil.copy2(src, dst)

    try:
        os.chmod(dst, dst.stat().st_mode | 0o600)
    except OSError:
        pass

    print("COPIED:", src, "->", dst)

def html_to_text(html_str):
    if not html_str:
        return ""
    text = re.sub(r'<(p|h\d|div|pre|br)[^>]*>', '\n', html_str, flags=re.IGNORECASE)
    text = re.sub(r'</(p|h\d|div|pre)>', '\n', text, flags=re.IGNORECASE)
    text = re.sub(r'<[^>]+>', '', text)
    text = html.unescape(text)
    text = re.sub(r'\n{3,}', '\n\n', text).strip()
    return text

def load_problem_list():
    meta_path = ROOT / "metadata" / "problem_list.csv"
    problems = {}
    if not meta_path.exists():
        return problems
    with meta_path.open("r", encoding="utf-8", errors="ignore") as f:
        reader = csv.DictReader(f)
        for row in reader:
            problems[row["id"]] = row
    return problems

def load_submission_metadata(pid):
    meta = ROOT / "metadata" / f"{pid}.csv"
    if not meta.exists():
        return {}
    sub_map = {}
    with meta.open("r", encoding="utf-8", errors="ignore") as f:
        reader = csv.DictReader(f)
        for row in reader:
            sub_map[row["submission_id"]] = row
    return sub_map

def get_accepted_submissions(pid):
    meta = ROOT / "metadata" / f"{pid}.csv"
    cpp_dir = ROOT / "data" / pid / "C++"

    if not meta.exists() or not cpp_dir.exists():
        return []

    accepted = []

    with meta.open("r", encoding="utf-8", errors="ignore") as f:
        reader = csv.reader(f)

        for row in reader:
            if len(row) < 8:
                continue

            submission_id = row[0]
            language = row[4]
            status = row[7]

            if language != "C++":
                continue

            if status != "Accepted":
                continue

            cpp = cpp_dir / f"{submission_id}.cpp"

            if cpp.exists():
                accepted.append(cpp)

    return accepted


# 1. Global problem metadata (copy once)
copy_file(
    ROOT / "metadata" / "problem_list.csv",
    OUT_DIR / "metadata" / "problem_list.csv"
)

problem_list_info = load_problem_list()
csv_rows = []

for pid in PROBLEMS:
    print("\n==========", pid, "==========")

    # Problem metadata
    copy_file(
        ROOT / "metadata" / f"{pid}.csv",
        OUT_DIR / "metadata" / f"{pid}.csv"
    )

    # Problem statement
    desc_file = ROOT / "problem_descriptions" / f"{pid}.html"
    copy_file(
        desc_file,
        OUT_DIR / "problem_descriptions" / f"{pid}.html"
    )
    desc_html = ""
    if desc_file.exists():
        desc_html = desc_file.read_text(encoding="utf-8", errors="ignore")
    desc_text = html_to_text(desc_html)

    # Public sample input/output
    derived = ROOT / "derived" / "input_output" / "data" / pid
    if not derived.exists():
        derived = ROOT / "derived" / "data" / pid

    input_file = derived / "input.txt"
    output_file = derived / "output.txt"

    copy_file(
        input_file,
        OUT_DIR / "derived" / "data" / pid / "input.txt"
    )

    copy_file(
        output_file,
        OUT_DIR / "derived" / "data" / pid / "output.txt"
    )

    sample_input = input_file.read_text(encoding="utf-8", errors="ignore") if input_file.exists() else ""
    sample_output = output_file.read_text(encoding="utf-8", errors="ignore") if output_file.exists() else ""

    # Accepted C++ submissions
    submissions = get_accepted_submissions(pid)
    print("Accepted C++ submissions found:", len(submissions))

    # Randomize so we don't accidentally only get the first few
    random.Random(42).shuffle(submissions)
    selected = submissions[:N_SUBMISSIONS]

    prob_info = problem_list_info.get(pid, {})
    sub_meta_map = load_submission_metadata(pid)

    for cpp in selected:
        copy_file(
            cpp,
            OUT_DIR / "data" / pid / "C++" / cpp.name
        )

        sub_id = cpp.stem
        sub_info = sub_meta_map.get(sub_id, {})
        code_content = cpp.read_text(encoding="utf-8", errors="ignore")

        csv_rows.append({
            "problem_id": pid,
            "problem_name": prob_info.get("name", ""),
            "dataset": prob_info.get("dataset", ""),
            "time_limit": prob_info.get("time_limit", ""),
            "memory_limit": prob_info.get("memory_limit", ""),
            "problem_description": desc_text,
            "sample_input": sample_input,
            "sample_output": sample_output,
            "submission_id": sub_id,
            "language": sub_info.get("language", "C++"),
            "status": sub_info.get("status", "Accepted"),
            "cpu_time": sub_info.get("cpu_time", ""),
            "memory": sub_info.get("memory", ""),
            "code_size": sub_info.get("code_size", ""),
            "accuracy": sub_info.get("accuracy", ""),
            "source_code": code_content,
        })

    print("Selected:", len(selected))


# Write consolidated CSV
if OUT_CSV.exists():
    try:
        os.chmod(OUT_CSV, OUT_CSV.stat().st_mode | 0o600)
    except OSError:
        pass

csv_fieldnames = [
    "problem_id",
    "problem_name",
    "dataset",
    "time_limit",
    "memory_limit",
    "problem_description",
    "sample_input",
    "sample_output",
    "submission_id",
    "language",
    "status",
    "cpu_time",
    "memory",
    "code_size",
    "accuracy",
    "source_code",
]

with OUT_CSV.open("w", newline="", encoding="utf-8") as f:
    writer = csv.DictWriter(f, fieldnames=csv_fieldnames)
    writer.writeheader()
    writer.writerows(csv_rows)

print("\n===================================")
print("Done.")
print("Output directory:", OUT_DIR.resolve())
print("Output single CSV file:", OUT_CSV.resolve())
print(f"Total rows written to CSV: {len(csv_rows)}")
print("===================================")
