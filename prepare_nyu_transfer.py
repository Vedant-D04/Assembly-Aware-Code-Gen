#!/usr/bin/env python3
"""Package the prepared problem cohort and selected references, not all CodeNet."""

import argparse
import csv
import hashlib
import io
import json
import re
import tarfile
from collections import Counter
from pathlib import Path, PurePosixPath


MANIFEST = "transfer_manifest.json"
PROBLEM = re.compile(r"p\d{5}\Z")
SUBMISSION = re.compile(r"s\d+\Z")


def digest(path):
    hasher = hashlib.sha256()
    with path.open("rb") as handle:
        for block in iter(lambda: handle.read(1024 * 1024), b""):
            hasher.update(block)
    return hasher.hexdigest()


def safe_name(name):
    path = PurePosixPath(name)
    if not name or path.is_absolute() or ".." in path.parts or "\\" in name:
        raise ValueError(f"Unsafe archive path: {name}")
    return str(path)


def collect(root):
    root = root.resolve()
    files = {}
    categories = Counter()

    def add(name, category):
        path = Path(name)
        source = path if path.is_absolute() else root / path
        source = source.absolute()
        try:
            relative = source.relative_to(root).as_posix()
            source.resolve().relative_to(root)
        except ValueError:
            raise ValueError(f"Input path is outside project root: {source}")
        safe_name(relative)
        if not source.is_file():
            raise FileNotFoundError(f"Required file missing: {source}")
        if relative not in files:
            files[relative] = {"bytes": source.stat().st_size,
                               "sha256": digest(source), "category": category}
            categories[category] += 1

    def human(pid, sid):
        if not PROBLEM.fullmatch(pid) or not SUBMISSION.fullmatch(sid):
            raise ValueError(f"Unexpected problem/submission identity: {pid}/{sid}")
        add(f"Project_CodeNet/data/{pid}/C++/{sid}.cpp", "human_source")

    required = ["data/data_prep_index.jsonl", "data/data_prep_meta.json",
                "data/weighted_asm_audit.meta.json", "data/weighted_asm_summary.csv"]
    for name in required:
        add(name, "metadata")
    problems = set()
    test_pairs = 0
    with (root / required[0]).open() as handle:
        for line in handle:
            if not line.strip():
                continue
            row = json.loads(line)
            pid = row["problem_id"]
            if not PROBLEM.fullmatch(pid) or pid in problems:
                raise ValueError(f"Invalid or duplicate problem ID: {pid}")
            problems.add(pid)
            if not row.get("prompt_text"):
                raise ValueError(f"Problem statement/prompt missing: {pid}")
            tests = row.get("public_tests", []) + row.get("private_tests", [])
            if not tests:
                raise ValueError(f"No tests for {pid}")
            for test in tests:
                add(test["input_path"], "test_input")
                add(test["output_path"], "test_output")
                test_pairs += 1
            if row.get("baseline_submission_id"):
                human(pid, row["baseline_submission_id"])

    weighted_problems = set()
    with (root / "data/weighted_asm_summary.csv").open(newline="") as handle:
        for row in csv.DictReader(handle):
            pid = row["problem_id"]
            if pid not in problems:
                continue
            if pid in weighted_problems:
                raise ValueError(f"Duplicate weighted summary problem: {pid}")
            weighted_problems.add(pid)
            human(pid, row["best_submission_id"])
    if not weighted_problems:
        raise ValueError("No weighted human references match the problem index")

    runtime_paths = ["data/native_tradeoff_all/summary.json",
                     "data/native_tradeoff_all_summary.json"]
    runtime_source = next((p for p in runtime_paths if (root / p).is_file()), None)
    runtime_count = 0
    if runtime_source:
        add(runtime_source, "runtime_summary")
        snapshot = json.loads((root / runtime_source).read_text())
        for row in snapshot["problems"]:
            pid = row["problem_id"]
            if pid not in problems:
                raise ValueError(f"Runtime problem is absent from index: {pid}")
            options = [row.get("fastest_human"), row.get("closest_lower_count_alternative")]
            options += row.get("progressively_lower_count_options", [])
            for option in options:
                if option:
                    human(pid, option["submission_id"])
            runtime_count += 1

    # Preserve full saved Qwen outputs for inspection, without duplicating prompts.
    baseline = root / "data/qwen14b_baseline"
    if baseline.is_dir():
        for name in ("run_meta.json", "summary.json", "comparison.csv"):
            if (baseline / name).is_file():
                add(baseline / name, "qwen_results")
        for result in sorted((baseline / "problems").glob("*/result.json")):
            if result.parent.name not in problems:
                continue
            add(result, "qwen_results")
            for name in ("solution.cpp", "raw_response.txt"):
                if (result.parent / name).is_file():
                    add(result.parent / name, "qwen_results")

    return {"format_version": 1, "source_project": str(root),
            "indexed_problems": len(problems), "test_pairs": test_pairs,
            "weighted_reference_problems": len(weighted_problems),
            "runtime_summary_source": runtime_source,
            "runtime_problems": runtime_count, "categories": dict(categories),
            "uncompressed_bytes": sum(f["bytes"] for f in files.values()),
            "limitations": [
                "Historical tests are copied as-is, not validated or repaired.",
                "Old timing/count baselines must be remeasured with the NYU toolchain.",
                "Only selected humans are included; full human searches require more data.",
                "No model weights, installed environments or million-row audits are included.",
                "No complete per-candidate runtime archive is included.",
                "Statements and human sources retain upstream terms; keep this package private."],
            "files": dict(sorted(files.items()))}


def verify(archive):
    with tarfile.open(archive, "r:gz") as handle:
        members = handle.getmembers()
        names = [safe_name(m.name) for m in members]
        if len(names) != len(set(names)):
            raise ValueError("Duplicate archive entries")
        if any(not m.isfile() for m in members):
            raise ValueError("Archive may contain only regular files")
        stream = handle.extractfile(MANIFEST)
        if stream is None:
            raise ValueError("Missing transfer manifest")
        manifest = json.load(stream)
        if set(names) != set(manifest["files"]) | {MANIFEST}:
            raise ValueError("Archive entries differ from manifest")
        for member in members:
            if member.name == MANIFEST:
                continue
            expected = manifest["files"][member.name]
            hasher = hashlib.sha256()
            stream = handle.extractfile(member)
            for block in iter(lambda: stream.read(1024 * 1024), b""):
                hasher.update(block)
            if member.size != expected["bytes"] or hasher.hexdigest() != expected["sha256"]:
                raise ValueError(f"Checksum mismatch: {member.name}")
    return manifest


def extract(archive, destination):
    manifest = verify(archive)
    destination = destination.resolve()
    # Check every target before writing; never replace different existing files.
    with tarfile.open(archive, "r:gz") as handle:
        pending = []
        for member in handle.getmembers():
            if member.name == MANIFEST:
                continue
            target = destination / safe_name(member.name)
            try:
                target.resolve().relative_to(destination)
            except ValueError:
                raise ValueError(f"Extraction path escapes destination: {target}")
            if target.is_symlink():
                raise ValueError(f"Refusing symlink target: {target}")
            if target.exists():
                if not target.is_file() or digest(target) != manifest["files"][member.name]["sha256"]:
                    raise ValueError(f"Existing file differs; use a separate destination: {target}")
            else:
                pending.append((member, target))
        for member, target in pending:
            target.parent.mkdir(parents=True, exist_ok=True)
            with handle.extractfile(member) as source, target.open("xb") as output:
                for block in iter(lambda: source.read(1024 * 1024), b""):
                    output.write(block)
            target.chmod(0o600)
    print(f"Verified extraction: {len(pending):,} new files; identical existing files kept")
    return manifest


def describe(manifest):
    print(f"Indexed problems: {manifest['indexed_problems']:,}")
    print(f"Test pairs: {manifest['test_pairs']:,} (historical; not newly validated)")
    print(f"Weighted-reference problems: {manifest['weighted_reference_problems']:,}")
    print(f"Runtime problems: {manifest['runtime_problems']:,}")
    print(f"Selected files: {len(manifest['files']):,}")
    print(f"Uncompressed size: {manifest['uncompressed_bytes'] / 1024**2:.2f} MiB")
    print(f"File categories: {manifest['categories']}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--root", type=Path, default=Path.cwd())
    parser.add_argument("--output", type=Path, default=Path("transfers/nyu_transfer.tar.gz"))
    parser.add_argument("--dry-run", action="store_true")
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument("--verify", type=Path, metavar="ARCHIVE")
    mode.add_argument("--extract", type=Path, metavar="ARCHIVE")
    parser.add_argument("--destination", type=Path)
    args = parser.parse_args()
    try:
        if args.verify:
            describe(verify(args.verify))
            print("All archive checksums passed")
            return
        if args.extract:
            if not args.destination:
                parser.error("--extract requires --destination")
            describe(extract(args.extract, args.destination))
            return
        if args.destination:
            parser.error("--destination is only used with --extract")
        root = args.root.resolve()
        manifest = collect(root)
        describe(manifest)
        if args.dry_run:
            print("Dry run: no archive written")
            return
        output = args.output if args.output.is_absolute() else root / args.output
        output.parent.mkdir(parents=True, exist_ok=True)
        # Exclusive creation prevents accidental replacement of an earlier package.
        with output.open("xb") as raw:
            output.chmod(0o600)
            with tarfile.open(fileobj=raw, mode="w:gz", dereference=True) as handle:
                payload = (json.dumps(manifest, indent=2) + "\n").encode()
                info = tarfile.TarInfo(MANIFEST)
                info.mode = 0o600
                info.size = len(payload)
                handle.addfile(info, io.BytesIO(payload))
                for name, expected in manifest["files"].items():
                    source = root / name
                    if digest(source) != expected["sha256"]:
                        raise ValueError(f"Source changed during packaging: {name}")
                    handle.add(source, arcname=name, recursive=False)
        verify(output)
        print(f"Archive verified: {output}")
        print(f"Compressed size: {output.stat().st_size / 1024**2:.2f} MiB")
        print(f"SHA256: {digest(output)}")
        print("Original files were not modified. Keep this dataset package out of Git.")
    except (OSError, ValueError, KeyError, tarfile.TarError) as exc:
        parser.exit(1, f"Transfer failed: {exc}\n")


if __name__ == "__main__":
    main()
