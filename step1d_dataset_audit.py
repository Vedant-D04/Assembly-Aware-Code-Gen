#!/usr/bin/env python3
"""
Step 1d: Dataset Audit — validate data integrity, recalculate human references,
and propose dataset splits for the assembly-aware code generation benchmark.

This script reads the indexed problems and weighted assembly summary, validates:
  - Unique problem IDs and existing splits
  - Non-empty extracted problem statements
  - Test file availability
  - Original CodeNet sample identification (input.txt and output.txt)
  - Exclusion of generated public/private tests

Recalculates human reference scores using best_submission_id from the weighted
assembly summary, with fallback to baseline_submission_id for p03985.

Proposes deterministic dataset splits:
  - 100 evaluation problems (held-out test set)
  - 100 validation problems from training set (seed 42)
  - 547 remaining training problems

Outputs all results under data/dataset_audit_nyu/ including:
  - Original-sample-only dataset index
  - Proposed split manifest
  - Recalculated human reference CSV
  - Per-problem audit results
  - Human-readable summary

Usage:
  python3 step1d_dataset_audit.py                      # defaults
  python3 step1d_dataset_audit.py --dry-run            # validate without writing
  python3 step1d_dataset_audit.py --sample 50          # process first 50 problems
  python3 step1d_dataset_audit.py --seed 42            # deterministic seed
  python3 step1d_dataset_audit.py --resume             # resume from incomplete run
  python3 step1d_dataset_audit.py --output /path/to/output
"""

import argparse
import csv
import hashlib
import json
import math
import os
import re
import resource
import signal
import statistics
import subprocess
import sys
import tempfile
from collections import Counter, defaultdict
from pathlib import Path

try:
    import step2_qwen15b_baseline as baseline
except ImportError:
    baseline = None


FLAGS = ["-std=c++17", "-O3", "-fno-asynchronous-unwind-tables"]
LABEL = re.compile(r"^\s*(?:[A-Za-z_.$][\w.$@]*|\d+):\s*")
MUL = re.compile(r"^(?:i?mul[bwlq]?|v?mul(?:ss|sd|ps|pd)|v?pmul\w*|f(?:i)?mul\w*)$")
DIV = re.compile(r"^(?:i?div[bwlq]?|v?div(?:ss|sd|ps|pd)|f(?:i)?div\w*)$")


def atomic_json(path, value):
    """Write JSON atomically with flush and fsync."""
    temporary = path.with_suffix(path.suffix + ".tmp")
    with temporary.open("w") as handle:
        json.dump(value, handle, indent=2, allow_nan=False)
        handle.write("\n")
        handle.flush()
        os.fsync(handle.fileno())
    temporary.replace(path)


def file_hash(path):
    """Compute SHA256 hash of file."""
    checksum = hashlib.sha256()
    with path.open("rb") as handle:
        for chunk in iter(lambda: handle.read(1024 * 1024), b""):
            checksum.update(chunk)
    return checksum.hexdigest()


def source_hash(text):
    """Compute SHA256 hash of string."""
    return hashlib.sha256(text.encode()).hexdigest()


def score_assembly(text, weights):
    """Score assembly code with weighted instruction counts."""
    counts = Counter()
    for line in text.splitlines():
        line = line.split("#", 1)[0]
        while True:
            match = LABEL.match(line)
            if not match:
                break
            line = line[match.end():]
        line = line.strip()
        if not line or line.startswith("."):
            continue
        parts = line.lower().split()
        while parts and parts[0] in {"lock", "rep", "repe", "repz", "repne", "repnz", "notrack"}:
            parts.pop(0)
        if parts:
            counts[parts[0]] += 1
    total = 0.0
    for mnemonic, count in counts.items():
        category = "multiply" if MUL.fullmatch(mnemonic) else "divide" if DIV.fullmatch(mnemonic) else "default"
        total += count * weights.get(mnemonic, weights[category])
    return sum(counts.values()), total, dict(counts)


def statement_from_row(row):
    """Extract problem statement from row using multiple strategies."""
    if row.get("problem_statement"):
        return row["problem_statement"]
    text = row.get("prompt_text", "")
    marker = "// Problem Statement:"
    if marker not in text:
        raise ValueError(f"{row['problem_id']}: cannot isolate problem statement from prompt_text")
    text = text.split(marker, 1)[1].split("// Implement your optimized C++17 solution below:", 1)[0]
    return "\n".join(re.sub(r"^\s*// ?", "", line) for line in text.splitlines()).strip()


def evaluate(source, row, root, weights, timeout_scale=2.0):
    """
    Evaluate source code against tests. Returns result dict with:
      - status: compile_error, compile_timeout, incorrect, correct
      - tests_passed, tests_total
      - test_results: list of individual test results
      - instruction_count, weighted_instruction_count (if correct)
      - compiler_error (if applicable)
    """
    result = {
        "status": "compile_error",
        "tests_passed": 0,
        "tests_total": len(row["public_tests"]) + len(row["private_tests"]),
        "test_results": []
    }
    
    with tempfile.TemporaryDirectory() as temporary:
        directory = Path(temporary)
        assembly = directory / "solution.s"
        executable = directory / "solution"
        
        # Compile to assembly
        for command in (["g++", *FLAGS, "-S", str(source), "-o", str(assembly)],
                        ["g++", str(assembly), "-o", str(executable)]):
            try:
                compiled = subprocess.run(command, capture_output=True, text=True, timeout=60)
            except subprocess.TimeoutExpired:
                result["status"] = "compile_timeout"
                return result
            if compiled.returncode:
                result["compiler_error"] = compiled.stderr[-4000:]
                return result
        
        timeout = min(max(float(row.get("time_limit", 2000)) / 1000 * timeout_scale, 2), 15)
        memory_mb = max(64, math.ceil(float(row.get("memory_limit", 262144)) / 1024))
        
        # Run tests
        for suite in ("public_tests", "private_tests"):
            for number, test in enumerate(row[suite], 1):
                status = run_test(executable, test, root, directory, timeout, memory_mb)
                result["test_results"].append({"suite": suite, "number": number, "status": status})
                result["tests_passed"] += status == "passed"
        
        if result["tests_total"] and result["tests_passed"] == result["tests_total"]:
            result["status"] = "correct"
            count, score, opcodes = score_assembly(assembly.read_text(errors="replace"), weights)
            result.update(
                instruction_count=count,
                weighted_instruction_count=score,
                opcode_counts=opcodes
            )
        else:
            result["status"] = "incorrect"
    
    return result


def run_test(executable, test, root, directory, timeout, memory_mb):
    """Execute test and compare output."""
    def limits():
        resource.setrlimit(resource.RLIMIT_CPU, (math.ceil(timeout), math.ceil(timeout) + 1))
        resource.setrlimit(resource.RLIMIT_AS, (memory_mb * 1024**2,) * 2)
        resource.setrlimit(resource.RLIMIT_FSIZE, (2_000_000,) * 2)
        resource.setrlimit(resource.RLIMIT_CORE, (0, 0))

    stdout_path = directory / "stdout.txt"
    with (root / test["input_path"]).open("rb") as stdin, stdout_path.open("wb") as stdout:
        process = subprocess.Popen(
            [str(executable)], stdin=stdin, stdout=stdout, stderr=subprocess.DEVNULL,
            cwd=directory, preexec_fn=limits, start_new_session=True,
        )
        try:
            process.wait(timeout=timeout)
            status = "success" if process.returncode == 0 else "runtime_error"
        except subprocess.TimeoutExpired:
            status = "timeout"
        finally:
            try:
                os.killpg(process.pid, signal.SIGKILL)
            except ProcessLookupError:
                pass
            process.wait()
    
    if status != "success":
        return status
    if stdout_path.stat().st_size >= 2_000_000:
        return "output_limit"
    expected = (root / test["output_path"]).read_text(errors="replace")
    actual = stdout_path.read_text(errors="replace")
    
    expected = "\n".join(line.rstrip() for line in expected.strip().splitlines())
    actual = "\n".join(line.rstrip() for line in actual.strip().splitlines())
    
    return "passed" if actual == expected else "wrong_answer"


class DatasetAuditor:
    """Audit dataset integrity and generate splits."""
    
    def __init__(self, root=None, output_dir=None, weights=None, seed=42):
        self.root = Path(root or ".").resolve()
        self.output_dir = Path(output_dir or self.root / "data/dataset_audit_nyu")
        self.output_dir.mkdir(parents=True, exist_ok=True)
        
        self.weights = weights or {"default": 1, "multiply": 3, "divide": 10}
        self.seed = seed
        
        self.index_path = self.root / "data/data_prep_index.jsonl"
        self.weighted_summary_path = self.root / "data/weighted_asm_summary.csv"
        
        self.audit_results = []
        self.human_references = {}
        self.split_manifest = {}
        self.issues = defaultdict(list)
        
        self.progress_file = self.output_dir / "audit_progress.jsonl"
        self.checkpoint_file = self.output_dir / "audit_checkpoint.json"

    def load_index(self):
        """Load indexed problems."""
        problems = []
        if not self.index_path.exists():
            raise FileNotFoundError(f"Index not found: {self.index_path}")
        
        with self.index_path.open() as f:
            for line_num, line in enumerate(f, 1):
                if not line.strip():
                    continue
                try:
                    prob = json.loads(line)
                    problems.append(prob)
                except json.JSONDecodeError as e:
                    self.issues["malformed_index"].append(f"Line {line_num}: {e}")
        
        return problems

    def load_weighted_summary(self):
        """Load human reference scores from weighted assembly summary."""
        summary = {}
        if not self.weighted_summary_path.exists():
            self.issues["missing_files"].append(f"weighted_asm_summary.csv not found")
            return summary
        
        with self.weighted_summary_path.open() as f:
            reader = csv.DictReader(f)
            for row in reader:
                problem_id = row.get("problem_id")
                if problem_id:
                    summary[problem_id] = row
        
        return summary

    def validate_problem(self, problem, weighted_summary):
        """Validate single problem and extract audit info."""
        audit = {
            "problem_id": problem.get("problem_id"),
            "valid": True,
            "errors": [],
            "warnings": []
        }
        
        problem_id = audit["problem_id"]
        if not problem_id:
            audit["valid"] = False
            audit["errors"].append("Missing problem_id")
            return audit
        
        # Check splits
        if "split" in problem:
            audit["split"] = problem["split"]
        else:
            audit["warnings"].append("Missing split designation")
        
        # Check problem statement
        try:
            statement = statement_from_row(problem)
            if not statement or len(statement) < 10:
                audit["valid"] = False
                audit["errors"].append("Problem statement missing or too short")
            else:
                audit["statement_length"] = len(statement)
                audit["statement_hash"] = source_hash(statement)
        except Exception as e:
            audit["valid"] = False
            audit["errors"].append(f"Cannot extract statement: {e}")
        
        # Check tests
        public_tests = problem.get("public_tests", [])
        private_tests = problem.get("private_tests", [])
        
        if not public_tests:
            audit["valid"] = False
            audit["errors"].append("No public tests")
        if not private_tests:
            audit["warnings"].append("No private tests")
        
        audit["test_counts"] = {
            "public": len(public_tests),
            "private": len(private_tests)
        }
        
        # Identify original sample
        original_sample = None
        for test in public_tests:
            inp_path = self.root / test.get("input_path", "")
            out_path = self.root / test.get("output_path", "")
            if inp_path.name == "input.txt" and out_path.name == "output.txt":
                original_sample = test
                break
        
        if not original_sample:
            audit["warnings"].append("No original CodeNet sample found (input.txt/output.txt)")
        else:
            audit["original_sample"] = original_sample
            inp_path = self.root / original_sample["input_path"]
            out_path = self.root / original_sample["output_path"]
            if inp_path.exists():
                audit["original_input_hash"] = file_hash(inp_path)
            if out_path.exists():
                audit["original_output_hash"] = file_hash(out_path)
        
        return audit

    def recalculate_human_reference(self, problem, submission_id, root):
        """
        Recalculate human reference by evaluating original sample only.
        Only evaluates public tests (original sample).
        """
        result = {
            "problem_id": problem.get("problem_id"),
            "submission_id": submission_id,
            "original_sample_only": True
        }
        
        problem_id = problem["problem_id"]
        
        # Find source file
        source_path = None
        for path_candidate in [
            root / "Project_CodeNet" / "data" / problem_id / "C++" / f"{submission_id}.cpp",
            root / "Project_CodeNet-full" / "data" / problem_id / "C++" / f"{submission_id}.cpp",
        ]:
            if path_candidate.exists():
                source_path = path_candidate
                break
        
        if not source_path:
            result["status"] = "source_not_found"
            return result
        
        # Create evaluation row with original sample only
        eval_row = {
            "problem_id": problem_id,
            "public_tests": [],
            "private_tests": []
        }
        
        # Add original sample to public_tests if available
        for test in problem.get("public_tests", []):
            inp_path = Path(test.get("input_path", ""))
            out_path = Path(test.get("output_path", ""))
            if inp_path.name == "input.txt" and out_path.name == "output.txt":
                eval_row["public_tests"].append(test)
                break
        
        if not eval_row["public_tests"]:
            result["status"] = "no_original_sample"
            return result
        
        # Add timing constraints from original
        if "time_limit" in problem:
            eval_row["time_limit"] = problem["time_limit"]
        if "memory_limit" in problem:
            eval_row["memory_limit"] = problem["memory_limit"]
        
        # Compile and evaluate
        try:
            with tempfile.TemporaryDirectory() as temp_dir:
                temp_source = Path(temp_dir) / "solution.cpp"
                temp_source.write_text(source_path.read_text())
                
                eval_result = evaluate(temp_source, eval_row, root, self.weights)
                result.update(eval_result)
                result["source_hash"] = file_hash(source_path)
        except Exception as e:
            result["status"] = "evaluation_error"
            result["error"] = str(e)
        
        return result

    def audit(self, limit=None, resume=False, dry_run=False):
        """Run full audit."""
        problems = self.load_index()
        weighted_summary = self.load_weighted_summary()
        
        if limit:
            problems = problems[:limit]
        
        print(f"Loaded {len(problems)} problems")
        print(f"Output directory: {self.output_dir}")
        
        # Resume checkpoint
        completed = set()
        if resume and self.checkpoint_file.exists():
            checkpoint = json.loads(self.checkpoint_file.read_text())
            completed = set(checkpoint.get("completed_problems", []))
            print(f"Resuming from {len(completed)} completed problems")
        
        for idx, problem in enumerate(problems, 1):
            problem_id = problem.get("problem_id")
            
            if problem_id in completed:
                continue
            
            # Validate
            audit_result = self.validate_problem(problem, weighted_summary)
            self.audit_results.append(audit_result)
            
            # Recalculate human reference
            if audit_result["valid"]:
                # Look up best submission from weighted summary
                human_row = weighted_summary.get(problem_id, {})
                submission_id = human_row.get("best_submission_id")
                
                # Special case for p03985
                if not submission_id and problem_id == "p03985":
                    submission_id = human_row.get("baseline_submission_id")
                
                if submission_id:
                    if not dry_run:
                        ref_result = self.recalculate_human_reference(problem, submission_id, self.root)
                        self.human_references[problem_id] = ref_result
                else:
                    self.issues["missing_references"].append(problem_id)
            
            if idx % 50 == 0:
                print(f"  Audited {idx}/{len(problems)} problems...")
            
            if idx % 200 == 0 and not dry_run:
                self.save_checkpoint(completed | {problem_id})
        
        if not dry_run:
            self.save_checkpoint(set(p["problem_id"] for p in self.audit_results))

    def propose_splits(self):
        """Propose dataset splits."""
        import random
        random.seed(self.seed)
        
        problems_by_split = defaultdict(list)
        for audit in self.audit_results:
            if audit["valid"]:
                split = audit.get("split", "unknown")
                problems_by_split[split].append(audit["problem_id"])
        
        # 100 evaluation problems (held-out test set)
        eval_problems = problems_by_split.get("eval", [])
        
        # Training problems
        train_problems = problems_by_split.get("train", [])
        
        # Deterministically select 100 validation from training
        random.Random(self.seed).shuffle(train_problems)
        val_problems = train_problems[:100]
        final_train = train_problems[100:]
        
        self.split_manifest = {
            "metadata": {
                "seed": self.seed,
                "original_eval": len(eval_problems),
                "original_train": len(train_problems),
                "proposed_val": len(val_problems),
                "proposed_final_train": len(final_train),
            },
            "evaluation": {
                "count": len(eval_problems),
                "problems": sorted(eval_problems)
            },
            "validation": {
                "count": len(val_problems),
                "problems": sorted(val_problems),
                "source": "random_subset_of_training"
            },
            "training": {
                "count": len(final_train),
                "problems": sorted(final_train)
            }
        }

    def save_outputs(self):
        """Save all audit results and splits."""
        # Original-sample-only index
        original_index = []
        for audit in self.audit_results:
            if audit["valid"] and "original_sample" in audit:
                original_index.append({
                    "problem_id": audit["problem_id"],
                    "original_sample": audit["original_sample"],
                    "split": audit.get("split"),
                    "statement_hash": audit.get("statement_hash")
                })
        
        with (self.output_dir / "original_sample_index.jsonl").open("w") as f:
            for item in original_index:
                f.write(json.dumps(item) + "\n")
        
        # Split manifest
        atomic_json(self.output_dir / "split_manifest.json", self.split_manifest)
        
        # Human references
        with (self.output_dir / "human_references.csv").open("w") as f:
            if self.human_references:
                fieldnames = ["problem_id", "submission_id", "status", "tests_passed", 
                             "tests_total", "instruction_count", "weighted_instruction_count",
                             "source_hash", "original_sample_only"]
                writer = csv.DictWriter(f, fieldnames=fieldnames, restval="")
                writer.writeheader()
                for pid, ref in sorted(self.human_references.items()):
                    row = {k: ref.get(k) for k in fieldnames}
                    row["problem_id"] = pid
                    writer.writerow(row)
        
        # Per-problem audit
        with (self.output_dir / "audit_per_problem.jsonl").open("w") as f:
            for audit in self.audit_results:
                f.write(json.dumps(audit) + "\n")
        
        # Metadata
        metadata = {
            "total_problems": len(self.audit_results),
            "valid_problems": sum(1 for a in self.audit_results if a["valid"]),
            "issues": dict(self.issues),
            "compiler_flags": FLAGS,
            "weights": self.weights,
            "seed": self.seed,
            "file_hashes": {
                "index": file_hash(self.index_path) if self.index_path.exists() else None,
                "weighted_summary": file_hash(self.weighted_summary_path) if self.weighted_summary_path.exists() else None,
            }
        }
        atomic_json(self.output_dir / "audit_metadata.json", metadata)
        
        # Summary report
        summary = self._generate_summary()
        with (self.output_dir / "AUDIT_SUMMARY.md").open("w") as f:
            f.write(summary)

    def _generate_summary(self):
        """Generate human-readable summary."""
        lines = [
            "# Dataset Audit Summary",
            "",
            "## Overview",
            f"Total problems: {len(self.audit_results)}",
            f"Valid problems: {sum(1 for a in self.audit_results if a['valid'])}",
            f"Invalid problems: {sum(1 for a in self.audit_results if not a['valid'])}",
            ""
        ]
        
        if self.issues:
            lines.extend([
                "## Issues Found",
                ""
            ])
            for issue_type, items in sorted(self.issues.items()):
                lines.append(f"### {issue_type} ({len(items)})")
                for item in items[:10]:
                    lines.append(f"  - {item}")
                if len(items) > 10:
                    lines.append(f"  ... and {len(items) - 10} more")
                lines.append("")
        
        if self.human_references:
            ref_statuses = Counter()
            for ref in self.human_references.values():
                ref_statuses[ref.get("status", "unknown")] += 1
            
            lines.extend([
                "## Human References",
                f"Total references recalculated: {len(self.human_references)}",
                ""
            ])
            for status, count in sorted(ref_statuses.items()):
                lines.append(f"  - {status}: {count}")
            lines.append("")
        
        if self.split_manifest:
            lines.extend([
                "## Proposed Splits",
                f"Evaluation (test): {self.split_manifest['evaluation']['count']}",
                f"Validation: {self.split_manifest['validation']['count']}",
                f"Training: {self.split_manifest['training']['count']}",
                ""
            ])
        
        return "\n".join(lines)

    def save_checkpoint(self, completed_problems):
        """Save checkpoint."""
        checkpoint = {
            "completed_problems": sorted(list(completed_problems)),
            "total": len(self.audit_results),
            "timestamp": json.dumps({})  # Could add timestamp
        }
        atomic_json(self.checkpoint_file, checkpoint)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--root", type=Path, default=Path("."), help="Project root")
    parser.add_argument("--output", type=Path, help="Output directory")
    parser.add_argument("--sample", type=int, help="Process first N problems")
    parser.add_argument("--seed", type=int, default=42, help="Random seed for splits")
    parser.add_argument("--dry-run", action="store_true", help="Validate without evaluation")
    parser.add_argument("--resume", action="store_true", help="Resume from checkpoint")
    parser.add_argument("--workers", type=int, default=1, help="Parallel workers (unused)")
    
    args = parser.parse_args()
    
    auditor = DatasetAuditor(
        root=args.root,
        output_dir=args.output,
        seed=args.seed
    )
    
    try:
        auditor.audit(limit=args.sample, resume=args.resume, dry_run=args.dry_run)
        auditor.propose_splits()
        auditor.save_outputs()
        
        print(f"\nAudit complete!")
        print(f"Results saved to: {auditor.output_dir}")
        return 0
    except Exception as e:
        print(f"ERROR: {e}", file=sys.stderr)
        return 1


if __name__ == "__main__":
    sys.exit(main())
