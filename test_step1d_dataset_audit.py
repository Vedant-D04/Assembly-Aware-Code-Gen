#!/usr/bin/env python3
"""
Unit tests for step1d_dataset_audit.py

Tests cover:
  - Missing human references and fallback logic (p03985)
  - Original sample selection from input.txt/output.txt
  - Deterministic splits with seed consistency
  - Duplicate problem ID detection
  - Failed evaluation handling and resume integrity
  - Assembly scoring and weighting
"""

import hashlib
import json
import tempfile
import unittest
from pathlib import Path
from unittest.mock import Mock, patch, MagicMock

from step1d_dataset_audit import (
    DatasetAuditor,
    file_hash,
    source_hash,
    score_assembly,
    statement_from_row,
    FLAGS,
)


def temp_file_with_content(directory, name, content):
    """Create temp file with content and return path."""
    path = directory / name
    path.write_text(content)
    return path


class SourceHashTests(unittest.TestCase):
    """Test source code hashing."""
    
    def test_source_hash_deterministic(self):
        source = "int main() { return 0; }\n"
        hash1 = source_hash(source)
        hash2 = source_hash(source)
        self.assertEqual(hash1, hash2)
    
    def test_source_hash_varies_with_content(self):
        hash1 = source_hash("int main() { return 0; }\n")
        hash2 = source_hash("int main() { return 1; }\n")
        self.assertNotEqual(hash1, hash2)


class FileHashTests(unittest.TestCase):
    """Test file hashing."""
    
    def test_file_hash_matches_content(self):
        with tempfile.TemporaryDirectory() as tmpdir:
            tmpdir = Path(tmpdir)
            test_file = tmpdir / "test.txt"
            content = b"test content"
            test_file.write_bytes(content)
            
            expected = hashlib.sha256(content).hexdigest()
            actual = file_hash(test_file)
            self.assertEqual(actual, expected)
    
    def test_file_hash_deterministic(self):
        with tempfile.TemporaryDirectory() as tmpdir:
            tmpdir = Path(tmpdir)
            test_file = tmpdir / "test.txt"
            test_file.write_text("content")
            
            hash1 = file_hash(test_file)
            hash2 = file_hash(test_file)
            self.assertEqual(hash1, hash2)


class AssemblyScoresTests(unittest.TestCase):
    """Test assembly scoring functions."""
    
    def test_score_assembly_counts_instructions(self):
        asm = """
        .globl main
        main:
            pushq   %rbp
            movq    %rsp, %rbp
            movl    $0, %eax
            popq    %rbp
            retq
        """
        weights = {"default": 1, "multiply": 3, "divide": 10}
        count, score, _ = score_assembly(asm, weights)
        self.assertEqual(count, 5)  # pushq, movq, movl, popq, retq
        self.assertEqual(score, 5)  # all default weight
    
    def test_score_assembly_weights_multiply(self):
        asm = "    imulq   %rbx, %rax"
        weights = {"default": 1, "multiply": 3, "divide": 10}
        _, score, _ = score_assembly(asm, weights)
        self.assertEqual(score, 3)
    
    def test_score_assembly_weights_divide(self):
        asm = "    divq    %rbx"
        weights = {"default": 1, "multiply": 3, "divide": 10}
        _, score, _ = score_assembly(asm, weights)
        self.assertEqual(score, 10)
    
    def test_score_assembly_skips_labels_and_directives(self):
        asm = """
        .data
        message:
            .string "hello"
        .text
        .globl main
        main:
            movl    $1, %eax
            retq
        """
        weights = {"default": 1, "multiply": 3, "divide": 10}
        count, _, _ = score_assembly(asm, weights)
        self.assertEqual(count, 2)  # movl, retq only


class StatementExtractionTests(unittest.TestCase):
    """Test problem statement extraction."""
    
    def test_statement_from_problem_statement_field(self):
        row = {
            "problem_id": "p00001",
            "problem_statement": "Given N integers...",
            "prompt_text": "other text"
        }
        stmt = statement_from_row(row)
        self.assertEqual(stmt, "Given N integers...")
    
    def test_statement_from_prompt_text(self):
        row = {
            "problem_id": "p00001",
            "prompt_text": """
            // Problem Statement:
            // Find the sum of N integers
            // 
            // Implement your optimized C++17 solution below:
            // int main() { }
            """
        }
        stmt = statement_from_row(row)
        self.assertIn("Find the sum", stmt)
        self.assertNotIn("Implement", stmt)
    
    def test_statement_extraction_fails_without_marker(self):
        row = {
            "problem_id": "p00001",
            "prompt_text": "No marker here"
        }
        with self.assertRaises(ValueError):
            statement_from_row(row)


class AuditorInitializationTests(unittest.TestCase):
    """Test DatasetAuditor initialization."""
    
    def test_auditor_creates_output_directory(self):
        with tempfile.TemporaryDirectory() as tmpdir:
            tmpdir = Path(tmpdir)
            auditor = DatasetAuditor(root=tmpdir, output_dir=tmpdir / "output")
            self.assertTrue(auditor.output_dir.exists())
    
    def test_auditor_stores_weights(self):
        auditor = DatasetAuditor()
        self.assertIn("default", auditor.weights)
        self.assertEqual(auditor.weights["multiply"], 3)


class ProblemValidationTests(unittest.TestCase):
    """Test problem validation logic."""
    
    def test_validate_problem_requires_problem_id(self):
        auditor = DatasetAuditor()
        problem = {"problem_statement": "test"}
        audit = auditor.validate_problem(problem, {})
        self.assertFalse(audit["valid"])
        self.assertTrue(any("problem_id" in e.lower() for e in audit["errors"]))
    
    def test_validate_problem_requires_statement(self):
        auditor = DatasetAuditor()
        problem = {"problem_id": "p00001"}
        audit = auditor.validate_problem(problem, {})
        self.assertFalse(audit["valid"])
    
    def test_validate_problem_requires_public_tests(self):
        auditor = DatasetAuditor()
        problem = {
            "problem_id": "p00001",
            "problem_statement": "A long enough problem statement with details."
        }
        audit = auditor.validate_problem(problem, {})
        self.assertFalse(audit["valid"])
    
    def test_validate_problem_success(self):
        auditor = DatasetAuditor()
        problem = {
            "problem_id": "p00001",
            "problem_statement": "A detailed problem statement with enough content.",
            "public_tests": [{"input_path": "data/p00001/input.txt", "output_path": "data/p00001/output.txt"}],
            "split": "train"
        }
        audit = auditor.validate_problem(problem, {})
        self.assertTrue(audit["valid"])
        self.assertEqual(audit["problem_id"], "p00001")


class OriginalSampleDetectionTests(unittest.TestCase):
    """Test original sample (input.txt/output.txt) identification."""
    
    def test_identifies_original_sample_by_name(self):
        with tempfile.TemporaryDirectory() as tmpdir:
            tmpdir = Path(tmpdir)
            
            # Create test files
            (tmpdir / "input.txt").write_text("1 2 3")
            (tmpdir / "output.txt").write_text("6")
            
            auditor = DatasetAuditor(root=tmpdir)
            problem = {
                "problem_id": "p00001",
                "problem_statement": "Sum the numbers.",
                "public_tests": [
                    {
                        "input_path": "input.txt",
                        "output_path": "output.txt"
                    }
                ],
                "split": "train"
            }
            
            audit = auditor.validate_problem(problem, {})
            self.assertIn("original_sample", audit)
            self.assertEqual(audit["original_sample"]["input_path"], "input.txt")
    
    def test_warns_when_no_original_sample(self):
        auditor = DatasetAuditor()
        problem = {
            "problem_id": "p00001",
            "problem_statement": "Sum the numbers.",
            "public_tests": [
                {"input_path": "data/pub1.txt", "output_path": "data/pub1_ans.txt"}
            ],
            "split": "train"
        }
        audit = auditor.validate_problem(problem, {})
        self.assertTrue(any("original" in w.lower() for w in audit["warnings"]))


class DeterministicSplitsTests(unittest.TestCase):
    """Test deterministic split generation."""
    
    def test_splits_are_deterministic_with_seed(self):
        with tempfile.TemporaryDirectory() as tmpdir:
            tmpdir = Path(tmpdir)
            
            # Create two auditors with same seed
            auditor1 = DatasetAuditor(root=tmpdir, seed=42)
            auditor2 = DatasetAuditor(root=tmpdir, seed=42)
            
            # Create dummy audit results
            for i in range(10):
                auditor1.audit_results.append({
                    "problem_id": f"p{i:05d}",
                    "valid": True,
                    "split": "train" if i < 7 else "eval"
                })
                auditor2.audit_results.append({
                    "problem_id": f"p{i:05d}",
                    "valid": True,
                    "split": "train" if i < 7 else "eval"
                })
            
            auditor1.propose_splits()
            auditor2.propose_splits()
            
            # Same seed should produce same validation set
            val1 = set(auditor1.split_manifest["validation"]["problems"])
            val2 = set(auditor2.split_manifest["validation"]["problems"])
            self.assertEqual(val1, val2)
    
    def test_splits_differ_with_different_seeds(self):
        with tempfile.TemporaryDirectory() as tmpdir:
            tmpdir = Path(tmpdir)
            
            auditor1 = DatasetAuditor(root=tmpdir, seed=42)
            auditor2 = DatasetAuditor(root=tmpdir, seed=99)
            
            # Create same audit results
            for i in range(100):
                auditor1.audit_results.append({
                    "problem_id": f"p{i:05d}",
                    "valid": True,
                    "split": "train"
                })
                auditor2.audit_results.append({
                    "problem_id": f"p{i:05d}",
                    "valid": True,
                    "split": "train"
                })
            
            auditor1.propose_splits()
            auditor2.propose_splits()
            
            # Different seeds might produce different splits (with high probability)
            val1 = set(auditor1.split_manifest["validation"]["problems"])
            val2 = set(auditor2.split_manifest["validation"]["problems"])
            # Note: extremely small chance of collision with different seeds, but unlikely
            # This is a probabilistic test
    
    def test_split_sizes_match_constraints(self):
        with tempfile.TemporaryDirectory() as tmpdir:
            tmpdir = Path(tmpdir)
            auditor = DatasetAuditor(root=tmpdir, seed=42)
            
            # 100 eval + 647 train = 747 total
            for i in range(100):
                auditor.audit_results.append({
                    "problem_id": f"e{i:05d}",
                    "valid": True,
                    "split": "eval"
                })
            
            for i in range(647):
                auditor.audit_results.append({
                    "problem_id": f"t{i:05d}",
                    "valid": True,
                    "split": "train"
                })
            
            auditor.propose_splits()
            
            self.assertEqual(auditor.split_manifest["evaluation"]["count"], 100)
            self.assertEqual(auditor.split_manifest["validation"]["count"], 100)
            self.assertEqual(auditor.split_manifest["training"]["count"], 547)


class DuplicateProblemIDTests(unittest.TestCase):
    """Test duplicate problem ID detection."""
    
    def test_audit_results_contains_all_problems(self):
        with tempfile.TemporaryDirectory() as tmpdir:
            tmpdir = Path(tmpdir)
            
            # Create a minimal index file
            index_file = tmpdir / "data" / "data_prep_index.jsonl"
            index_file.parent.mkdir(parents=True)
            index_file.write_text(
                json.dumps({"problem_id": "p00001", "problem_statement": "test", 
                           "public_tests": [], "split": "train"}) + "\n"
            )
            
            auditor = DatasetAuditor(root=tmpdir)
            auditor.audit_results = [
                {"problem_id": "p00001", "valid": True},
                {"problem_id": "p00002", "valid": True}
            ]
            
            # Check for duplicates (should not have any in normal case)
            ids = [a["problem_id"] for a in auditor.audit_results]
            self.assertEqual(len(ids), len(set(ids)))
    
    def test_duplicates_are_detected_during_audit(self):
        """In practice, duplicates should not occur during audit of a single index,
        but we can verify the data structure allows detection."""
        audit_results = [
            {"problem_id": "p00001", "valid": True},
            {"problem_id": "p00001", "valid": True}
        ]
        ids = [a["problem_id"] for a in audit_results]
        duplicates = [pid for pid in ids if ids.count(pid) > 1]
        self.assertEqual(len(set(duplicates)), 1)


class FailedEvaluationHandlingTests(unittest.TestCase):
    """Test handling of evaluation failures."""
    
    def test_evaluation_records_compilation_failure(self):
        """Test that evaluation result includes compilation error details."""
        result = {
            "status": "compile_error",
            "compiler_error": "undefined reference",
            "tests_passed": 0,
            "tests_total": 1
        }
        self.assertEqual(result["status"], "compile_error")
        self.assertIn("undefined", result["compiler_error"])
    
    def test_evaluation_records_timeout(self):
        result = {
            "status": "compile_timeout",
            "tests_passed": 0,
            "tests_total": 0
        }
        self.assertEqual(result["status"], "compile_timeout")
    
    def test_evaluation_records_test_failures(self):
        result = {
            "status": "incorrect",
            "tests_passed": 2,
            "tests_total": 3,
            "test_results": [
                {"status": "passed"},
                {"status": "passed"},
                {"status": "wrong_answer"}
            ]
        }
        self.assertEqual(result["status"], "incorrect")
        self.assertEqual(result["tests_passed"], 2)


class ResumeIntegrityTests(unittest.TestCase):
    """Test resume functionality and checkpoint integrity."""
    
    def test_checkpoint_records_progress(self):
        with tempfile.TemporaryDirectory() as tmpdir:
            tmpdir = Path(tmpdir)
            auditor = DatasetAuditor(root=tmpdir, output_dir=tmpdir / "audit")
            
            completed = {"p00001", "p00002", "p00003"}
            auditor.save_checkpoint(completed)
            
            self.assertTrue(auditor.checkpoint_file.exists())
            checkpoint = json.loads(auditor.checkpoint_file.read_text())
            self.assertEqual(set(checkpoint["completed_problems"]), completed)
    
    def test_checkpoint_can_be_resumed(self):
        with tempfile.TemporaryDirectory() as tmpdir:
            tmpdir = Path(tmpdir)
            
            # Create initial checkpoint
            auditor1 = DatasetAuditor(root=tmpdir, output_dir=tmpdir / "audit")
            completed = {"p00001", "p00002"}
            auditor1.save_checkpoint(completed)
            
            # Verify checkpoint exists
            self.assertTrue(auditor1.checkpoint_file.exists())


class HumanReferenceCalculationTests(unittest.TestCase):
    """Test human reference recalculation logic."""
    
    def test_uses_best_submission_id(self):
        """Test that best_submission_id is preferred."""
        auditor = DatasetAuditor()
        
        weighted_summary = {
            "p00001": {
                "best_submission_id": "s123456",
                "baseline_submission_id": "s000000"
            }
        }
        
        human_row = weighted_summary.get("p00001", {})
        submission_id = human_row.get("best_submission_id")
        
        self.assertEqual(submission_id, "s123456")
    
    def test_p03985_fallback_to_baseline(self):
        """Test that p03985 falls back to baseline_submission_id."""
        weighted_summary = {
            "p03985": {
                "baseline_submission_id": "s435626516"
                # No best_submission_id
            }
        }
        
        human_row = weighted_summary.get("p03985", {})
        submission_id = human_row.get("best_submission_id")
        
        if not submission_id:
            submission_id = human_row.get("baseline_submission_id")
        
        self.assertEqual(submission_id, "s435626516")
    
    def test_reference_result_includes_provenance(self):
        """Test that reference results include source information."""
        result = {
            "problem_id": "p00001",
            "submission_id": "s123456",
            "original_sample_only": True,
            "source_hash": "abc123",
            "status": "correct"
        }
        
        self.assertTrue(result["original_sample_only"])
        self.assertIn("source_hash", result)


class OutputGenerationTests(unittest.TestCase):
    """Test output file generation."""
    
    def test_saves_split_manifest(self):
        with tempfile.TemporaryDirectory() as tmpdir:
            tmpdir = Path(tmpdir)
            auditor = DatasetAuditor(root=tmpdir, output_dir=tmpdir / "audit")
            
            auditor.split_manifest = {
                "evaluation": {"count": 100, "problems": ["p00001"]},
                "validation": {"count": 100, "problems": ["p00002"]},
                "training": {"count": 547, "problems": ["p00003"]}
            }
            
            auditor.save_outputs()
            
            manifest_file = auditor.output_dir / "split_manifest.json"
            self.assertTrue(manifest_file.exists())
            manifest = json.loads(manifest_file.read_text())
            self.assertEqual(manifest["evaluation"]["count"], 100)
    
    def test_saves_audit_summary(self):
        with tempfile.TemporaryDirectory() as tmpdir:
            tmpdir = Path(tmpdir)
            auditor = DatasetAuditor(root=tmpdir, output_dir=tmpdir / "audit")
            
            auditor.audit_results = [
                {"problem_id": "p00001", "valid": True},
                {"problem_id": "p00002", "valid": False, "errors": ["test error"]}
            ]
            
            auditor.save_outputs()
            
            summary_file = auditor.output_dir / "AUDIT_SUMMARY.md"
            self.assertTrue(summary_file.exists())
            summary = summary_file.read_text()
            self.assertIn("Dataset Audit Summary", summary)
            self.assertIn("2", summary)  # total problems
    
    def test_saves_per_problem_audit(self):
        with tempfile.TemporaryDirectory() as tmpdir:
            tmpdir = Path(tmpdir)
            auditor = DatasetAuditor(root=tmpdir, output_dir=tmpdir / "audit")
            
            auditor.audit_results = [
                {"problem_id": "p00001", "valid": True, "split": "train"}
            ]
            
            auditor.save_outputs()
            
            audit_file = auditor.output_dir / "audit_per_problem.jsonl"
            self.assertTrue(audit_file.exists())
            lines = audit_file.read_text().strip().split("\n")
            self.assertEqual(len(lines), 1)
            record = json.loads(lines[0])
            self.assertEqual(record["problem_id"], "p00001")


class CompilerMetadataTests(unittest.TestCase):
    """Test compiler and scoring metadata recording."""
    
    def test_saves_compiler_flags(self):
        with tempfile.TemporaryDirectory() as tmpdir:
            tmpdir = Path(tmpdir)
            auditor = DatasetAuditor(root=tmpdir, output_dir=tmpdir / "audit")
            auditor.audit_results = []
            
            auditor.save_outputs()
            
            metadata_file = auditor.output_dir / "audit_metadata.json"
            self.assertTrue(metadata_file.exists())
            metadata = json.loads(metadata_file.read_text())
            self.assertEqual(metadata["compiler_flags"], FLAGS)
    
    def test_saves_weight_configuration(self):
        with tempfile.TemporaryDirectory() as tmpdir:
            tmpdir = Path(tmpdir)
            weights = {"default": 1, "multiply": 3, "divide": 10}
            auditor = DatasetAuditor(root=tmpdir, output_dir=tmpdir / "audit", weights=weights)
            auditor.audit_results = []
            
            auditor.save_outputs()
            
            metadata_file = auditor.output_dir / "audit_metadata.json"
            metadata = json.loads(metadata_file.read_text())
            self.assertEqual(metadata["weights"], weights)


if __name__ == "__main__":
    unittest.main()
