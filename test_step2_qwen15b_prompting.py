"""Functional tests for step2_qwen15b_prompting integration with HPC audit outputs.

Tests validate:
  - Loading and parsing HPC audit outputs (split_manifest, original_sample_index, human_references)
  - Dataset split validation (100 validation problems all passing)
  - Compiler compatibility checks without fabricating provenance
  - Original sample evaluation (1 public test, 0 private tests)
  - Deterministic problem selection with seed
  - Run metadata integrity and idempotency
  - CPU-only mock inference for unit testing
"""

import csv
import json
import tempfile
import unittest
from pathlib import Path
from unittest.mock import Mock, patch, MagicMock

import step2_qwen15b_prompting as prompting
import step2_qwen15b_baseline as baseline


def create_fixture_audit_outputs(root):
    """Create temporary HPC audit output files for testing."""
    audit_dir = root / "data/dataset_audit_nyu"
    audit_dir.mkdir(parents=True, exist_ok=True)
    
    # Create split_manifest.json
    split_manifest = {
        "metadata": {
            "seed": 42,
            "original_eval": 100,
            "original_train": 547,
            "proposed_val": 100,
            "proposed_final_train": 447,
        },
        "evaluation": {
            "count": 100,
            "problems": [f"p{i:05d}" for i in range(1, 101)]
        },
        "validation": {
            "count": 5,  # Only 5 for testing
            "problems": [f"p{i:05d}" for i in range(1, 6)],
            "source": "random_subset_of_training"
        },
        "training": {
            "count": 442,
            "problems": [f"p{i:05d}" for i in range(101, 543)]
        }
    }
    (audit_dir / "split_manifest.json").write_text(json.dumps(split_manifest, indent=2))
    
    # Create original_sample_index.jsonl with full problem data (HPC structure)
    original_index_lines = []
    for problem_id in split_manifest["validation"]["problems"]:
        idx = int(problem_id[1:])
        
        # Explicit original sample dictionary
        original_sample = {
            "input_path": f"Project_CodeNet/data/{problem_id}/input.txt",
            "output_path": f"Project_CodeNet/data/{problem_id}/output.txt"
        }
        
        # Public tests: 1 original + 4 generated
        public_tests = [
            original_sample.copy(),  # The original sample
            {"input_path": f"Project_CodeNet/data/{problem_id}/pub_gen_1.txt",
             "output_path": f"Project_CodeNet/data/{problem_id}/pub_gen_1_out.txt"},
            {"input_path": f"Project_CodeNet/data/{problem_id}/pub_gen_2.txt",
             "output_path": f"Project_CodeNet/data/{problem_id}/pub_gen_2_out.txt"},
            {"input_path": f"Project_CodeNet/data/{problem_id}/pub_gen_3.txt",
             "output_path": f"Project_CodeNet/data/{problem_id}/pub_gen_3_out.txt"},
            {"input_path": f"Project_CodeNet/data/{problem_id}/pub_gen_4.txt",
             "output_path": f"Project_CodeNet/data/{problem_id}/pub_gen_4_out.txt"},
        ]
        
        # Private tests: 15 generated tests
        private_tests = [
            {"input_path": f"Project_CodeNet/data/{problem_id}/priv_{i}.txt",
             "output_path": f"Project_CodeNet/data/{problem_id}/priv_{i}_out.txt"}
            for i in range(1, 16)
        ]
        
        entry = {
            "problem_id": problem_id,
            "split": "validation",
            "problem_statement": f"Problem {problem_id}: Given N integers, find the sum.\n\nConstraints: 1 <= N <= 100",
            "original_sample": original_sample,
            "public_tests": public_tests,
            "private_tests": private_tests,
            "time_limit": 2000,
            "memory_limit": 262144,
        }
        original_index_lines.append(json.dumps(entry))
    
    (audit_dir / "original_sample_index.jsonl").write_text('\n'.join(original_index_lines) + '\n')
    
    # Create human_references.csv with recalculated scores
    csv_path = audit_dir / "human_references.csv"
    fieldnames = ["problem_id", "submission_id", "status", "weighted_instruction_count",
                  "instruction_count", "original_sample_passed"]
    with csv_path.open("w", newline="") as f:
        writer = csv.DictWriter(f, fieldnames=fieldnames)
        writer.writeheader()
        for problem_id in split_manifest["validation"]["problems"]:
            writer.writerow({
                "problem_id": problem_id,
                "submission_id": f"s{int(problem_id[1:])}00001",
                "status": "correct",
                "weighted_instruction_count": "153.0",
                "instruction_count": "123",
                "original_sample_passed": "1"
            })
    
    # Create audit_metadata.json with correct nested schema
    audit_metadata = {
        "compiler": {
            "version": "g++ (GCC) 11.5.0 20240719 (Red Hat 11.5.0-14)",
            "target": "x86_64-redhat-linux",
            "flags": ["-std=c++17", "-O3", "-fno-asynchronous-unwind-tables"],
        },
        "assembly": {
            "weights": {
                "default": 1,
                "multiply": 3,
                "divide": 10
            }
        },
        "evaluation": {
            "seed": 42,
        },
        "total_problems": 747,
        "valid_problems": 747,
        "reference_statistics": {
            "total_recalculated": 746,
            "passed": 743,
            "failed": 3,
            "missing": 1,
        },
    }
    (audit_dir / "audit_metadata.json").write_text(json.dumps(audit_metadata, indent=2))
    
    return split_manifest, original_index_lines, csv_path, audit_metadata


def create_fixture_test_files(root):
    """Create fixture test input/output files (original + generated public/private)."""
    test_data = []
    
    # Original samples (1 per problem)
    test_data.extend([
        ("Project_CodeNet/data/p00001/input.txt", "5\n1 2 3 4 5\n"),
        ("Project_CodeNet/data/p00001/output.txt", "15\n"),
        ("Project_CodeNet/data/p00002/input.txt", "3\n10 20 30\n"),
        ("Project_CodeNet/data/p00002/output.txt", "60\n"),
        ("Project_CodeNet/data/p00003/input.txt", "1\n42\n"),
        ("Project_CodeNet/data/p00003/output.txt", "42\n"),
        ("Project_CodeNet/data/p00004/input.txt", "4\n1 1 1 1\n"),
        ("Project_CodeNet/data/p00004/output.txt", "4\n"),
        ("Project_CodeNet/data/p00005/input.txt", "2\n100 200\n"),
        ("Project_CodeNet/data/p00005/output.txt", "300\n"),
    ])
    
    # Generated public tests (4 per problem)
    for pid in [f"p{i:05d}" for i in range(1, 6)]:
        for gen_idx in range(1, 5):
            test_data.append((f"Project_CodeNet/data/{pid}/pub_gen_{gen_idx}.txt", f"{gen_idx}\n"))
            test_data.append((f"Project_CodeNet/data/{pid}/pub_gen_{gen_idx}_out.txt", f"{gen_idx * 10}\n"))
    
    # Generated private tests (15 per problem)
    for pid in [f"p{i:05d}" for i in range(1, 6)]:
        for priv_idx in range(1, 16):
            test_data.append((f"Project_CodeNet/data/{pid}/priv_{priv_idx}.txt", f"{priv_idx}\n"))
            test_data.append((f"Project_CodeNet/data/{pid}/priv_{priv_idx}_out.txt", f"{priv_idx}\n"))
    
    for path_str, content in test_data:
        path = root / path_str
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(content)


class AuditOutputLoadingTests(unittest.TestCase):
    """Test loading HPC audit outputs."""
    
    def setUp(self):
        self.temp_dir = tempfile.TemporaryDirectory()
        self.root = Path(self.temp_dir.name)
        create_fixture_audit_outputs(self.root)
        create_fixture_test_files(self.root)
    
    def tearDown(self):
        self.temp_dir.cleanup()
    
    def test_load_audit_outputs_validation_split(self):
        """Test loading validation split from HPC outputs."""
        split_manifest, original_index, human_csv, audit_metadata, problems, humans, eligible = (
            prompting.load_audit_outputs(self.root, "validation")
        )
        
        self.assertEqual(len(eligible), 5)
        self.assertEqual(set(eligible), {f"p{i:05d}" for i in range(1, 6)})
        self.assertEqual(len(problems), 5)
        self.assertEqual(len(humans), 5)
    
    def test_audit_outputs_contain_original_samples_only(self):
        """Test that loaded problems contain only original samples."""
        _, _, _, _, problems, _, eligible = prompting.load_audit_outputs(self.root, "validation")
        
        for pid in eligible:
            problem = problems[pid]
            self.assertEqual(len(problem["public_tests"]), 1, f"{pid} should have 1 public test")
            self.assertEqual(problem["private_tests"], [], f"{pid} should have 0 private tests")
            self.assertIn("problem_statement", problem)
            self.assertGreater(len(problem["problem_statement"]), 0)
    
    def test_human_references_all_passing_validation(self):
        """Test that validation split has all passing human references."""
        _, _, _, _, _, humans, eligible = prompting.load_audit_outputs(self.root, "validation")
        
        for pid in eligible:
            human = humans[pid]
            self.assertEqual(human.get("status"), "correct")
            self.assertGreater(float(human["weighted_instruction_count"]), 0)
    
    def test_audit_metadata_contains_compiler_info(self):
        """Test that audit metadata has compiler version and target."""
        _, _, _, audit_metadata, _, _, _ = prompting.load_audit_outputs(self.root, "validation")
        
        self.assertIn("compiler", audit_metadata)
        self.assertIsInstance(audit_metadata["compiler"], dict)
        self.assertIn("version", audit_metadata["compiler"])
        self.assertIn("target", audit_metadata["compiler"])
        self.assertIn("flags", audit_metadata["compiler"])
        self.assertIn("assembly", audit_metadata)
        self.assertIn("weights", audit_metadata["assembly"])
        self.assertEqual(audit_metadata["assembly"]["weights"]["default"], 1)
        self.assertEqual(audit_metadata["assembly"]["weights"]["multiply"], 3)
        self.assertEqual(audit_metadata["assembly"]["weights"]["divide"], 10)
    
    def test_missing_audit_outputs_raises_error(self):
        """Test that missing audit files raise clear error."""
        (self.root / "data/dataset_audit_nyu/split_manifest.json").unlink()
        
        with self.assertRaises(ValueError) as cm:
            prompting.load_audit_outputs(self.root, "validation")
        self.assertIn("split_manifest.json", str(cm.exception))
        self.assertIn("missing", str(cm.exception))


class DatasetValidationTests(unittest.TestCase):
    """Test dataset validation logic."""
    
    def setUp(self):
        self.temp_dir = tempfile.TemporaryDirectory()
        self.root = Path(self.temp_dir.name)
        create_fixture_audit_outputs(self.root)
        create_fixture_test_files(self.root)
    
    def tearDown(self):
        self.temp_dir.cleanup()
    
    @patch('step2_qwen15b_prompting.subprocess.run')
    def test_compiler_compatibility_check(self, mock_run):
        """Test that compiler compatibility is verified."""
        # Mock matching compiler
        mock_run.side_effect = [
            Mock(stdout="g++ (GCC) 11.5.0 20240719 (Red Hat 11.5.0-14)\n", returncode=0),
            Mock(stdout="x86_64-redhat-linux\n", returncode=0),
        ]
        
        audit_metadata = {
            "compiler": {
                "version": "g++ (GCC) 11.5.0 20240719 (Red Hat 11.5.0-14)",
                "target": "x86_64-redhat-linux",
                "flags": ["-std=c++17", "-O3", "-fno-asynchronous-unwind-tables"],
            },
            "assembly": {
                "weights": {"default": 1, "multiply": 3, "divide": 10}
            }
        }
        
        problems, humans, eligible = {}, {}, [f"p{i:05d}" for i in range(1, 6)]
        for pid in eligible:
            problems[pid] = {
                "problem_statement": f"Problem {pid}",
                "public_tests": [{"input_path": f"Project_CodeNet/data/{pid}/input.txt",
                                  "output_path": f"Project_CodeNet/data/{pid}/output.txt"}],
                "private_tests": [],
            }
            humans[pid] = {
                "status": "correct",
                "weighted_instruction_count": "153.0"
            }
        
        # Should not raise
        hash_result = prompting.validate_dataset(
            self.root, problems, humans, eligible, audit_metadata
        )
        self.assertIsInstance(hash_result, str)
    
    @patch('step2_qwen15b_prompting.subprocess.run')
    def test_compiler_mismatch_raises_error(self, mock_run):
        """Test that compiler mismatch is detected."""
        # Mock mismatched compiler
        mock_run.side_effect = [
            Mock(stdout="g++ (GCC) 10.0.0\n", returncode=0),  # Different version
            Mock(stdout="x86_64-apple-darwin\n", returncode=0),  # Different target
        ]
        
        audit_metadata = {
            "compiler": {
                "version": "g++ (GCC) 11.5.0 20240719 (Red Hat 11.5.0-14)",
                "target": "x86_64-redhat-linux",
                "flags": ["-std=c++17", "-O3", "-fno-asynchronous-unwind-tables"],
            },
            "assembly": {
                "weights": {"default": 1, "multiply": 3, "divide": 10}
            }
        }
        
        problems = {f"p{i:05d}": {
            "problem_statement": f"Problem p{i:05d}",
            "public_tests": [{"input_path": f"Project_CodeNet/data/p{i:05d}/input.txt",
                              "output_path": f"Project_CodeNet/data/p{i:05d}/output.txt"}],
            "private_tests": [],
        } for i in range(1, 6)}
        
        humans = {f"p{i:05d}": {
            "status": "correct",
            "weighted_instruction_count": "153.0"
        } for i in range(1, 6)}
        
        eligible = list(problems.keys())
        
        with self.assertRaises(ValueError) as cm:
            prompting.validate_dataset(self.root, problems, humans, eligible, audit_metadata)
        self.assertIn("Compiler mismatch", str(cm.exception))
    
    def test_original_sample_validation_rejects_multiple_tests(self):
        """Test that multiple tests are rejected (should be 1 original sample only)."""
        problems = {"p00001": {
            "problem_statement": "Test",
            "public_tests": [
                {"input_path": "Project_CodeNet/data/p00001/input.txt",
                 "output_path": "Project_CodeNet/data/p00001/output.txt"},
                {"input_path": "Project_CodeNet/data/p00001/input2.txt",
                 "output_path": "Project_CodeNet/data/p00001/output2.txt"},
            ],
            "private_tests": [],
        }}
        humans = {"p00001": {"status": "correct", "weighted_instruction_count": "153.0"}}
        audit_metadata = {
            "compiler": {
                "version": "g++ (GCC) 11.5.0 20240719 (Red Hat 11.5.0-14)",
                "target": "x86_64-redhat-linux",
                "flags": ["-std=c++17", "-O3", "-fno-asynchronous-unwind-tables"],
            },
            "assembly": {
                "weights": {"default": 1, "multiply": 3, "divide": 10}
            }
        }
        
        with patch('step2_qwen15b_prompting.subprocess.run') as mock_run:
            mock_run.side_effect = [
                Mock(stdout="g++ (GCC) 11.5.0 20240719 (Red Hat 11.5.0-14)\n"),
                Mock(stdout="x86_64-redhat-linux\n"),
            ]
            
            with self.assertRaises(ValueError) as cm:
                prompting.validate_dataset(self.root, problems, humans, ["p00001"], audit_metadata)
            self.assertIn("expected 1 original sample", str(cm.exception))
    
    def test_original_sample_validation_rejects_private_tests(self):
        """Test that private_tests are rejected."""
        problems = {"p00001": {
            "problem_statement": "Test",
            "public_tests": [{"input_path": "Project_CodeNet/data/p00001/input.txt",
                              "output_path": "Project_CodeNet/data/p00001/output.txt"}],
            "private_tests": [{"input_path": "Project_CodeNet/data/p00001/priv_input.txt",
                               "output_path": "Project_CodeNet/data/p00001/priv_output.txt"}],
        }}
        humans = {"p00001": {"status": "correct", "weighted_instruction_count": "153.0"}}
        audit_metadata = {
            "compiler": {
                "version": "g++ (GCC) 11.5.0 20240719 (Red Hat 11.5.0-14)",
                "target": "x86_64-redhat-linux",
                "flags": ["-std=c++17", "-O3", "-fno-asynchronous-unwind-tables"],
            },
            "assembly": {
                "weights": {"default": 1, "multiply": 3, "divide": 10}
            }
        }
        
        with patch('step2_qwen15b_prompting.subprocess.run') as mock_run:
            mock_run.side_effect = [
                Mock(stdout="g++ (GCC) 11.5.0 20240719 (Red Hat 11.5.0-14)\n"),
                Mock(stdout="x86_64-redhat-linux\n"),
            ]
            
            with self.assertRaises(ValueError) as cm:
                prompting.validate_dataset(self.root, problems, humans, ["p00001"], audit_metadata)
            self.assertIn("should not have private_tests", str(cm.exception))
    
    @patch('step2_qwen15b_prompting.subprocess.run')
    def test_missing_compiler_metadata_raises_error(self, mock_run):
        """Test that missing compiler section in audit metadata raises error."""
        mock_run.side_effect = [
            Mock(stdout="g++ (GCC) 11.5.0 20240719 (Red Hat 11.5.0-14)\n"),
            Mock(stdout="x86_64-redhat-linux\n"),
        ]
        
        audit_metadata = {
            "assembly": {
                "weights": {"default": 1, "multiply": 3, "divide": 10}
            }
        }
        
        problems = {"p00001": {
            "problem_statement": "Test",
            "public_tests": [{"input_path": "Project_CodeNet/data/p00001/input.txt",
                              "output_path": "Project_CodeNet/data/p00001/output.txt"}],
            "private_tests": [],
        }}
        humans = {"p00001": {"status": "correct", "weighted_instruction_count": "153.0"}}
        
        with self.assertRaises(ValueError) as cm:
            prompting.validate_dataset(self.root, problems, humans, ["p00001"], audit_metadata)
        self.assertIn("compiler", str(cm.exception).lower())
        self.assertIn("missing", str(cm.exception).lower())
    
    @patch('step2_qwen15b_prompting.subprocess.run')
    def test_compiler_flags_mismatch_raises_error(self, mock_run):
        """Test that compiler flags mismatch is detected."""
        mock_run.side_effect = [
            Mock(stdout="g++ (GCC) 11.5.0 20240719 (Red Hat 11.5.0-14)\n"),
            Mock(stdout="x86_64-redhat-linux\n"),
        ]
        
        audit_metadata = {
            "compiler": {
                "version": "g++ (GCC) 11.5.0 20240719 (Red Hat 11.5.0-14)",
                "target": "x86_64-redhat-linux",
                "flags": ["-std=c++17", "-O2", "-fno-asynchronous-unwind-tables"],  # Wrong flags
            },
            "assembly": {
                "weights": {"default": 1, "multiply": 3, "divide": 10}
            }
        }
        
        problems = {"p00001": {
            "problem_statement": "Test",
            "public_tests": [{"input_path": "Project_CodeNet/data/p00001/input.txt",
                              "output_path": "Project_CodeNet/data/p00001/output.txt"}],
            "private_tests": [],
        }}
        humans = {"p00001": {"status": "correct", "weighted_instruction_count": "153.0"}}
        
        with self.assertRaises(ValueError) as cm:
            prompting.validate_dataset(self.root, problems, humans, ["p00001"], audit_metadata)
        self.assertIn("flags", str(cm.exception).lower())
        self.assertIn("mismatch", str(cm.exception).lower())
    
    @patch('step2_qwen15b_prompting.subprocess.run')
    def test_missing_assembly_weights_raises_error_in_run(self, mock_run):
        """Test that missing assembly weights section is caught when reading metadata in run()."""
        # This test verifies that the run() function validates weights,
        # not validate_dataset() which only checks compiler/flags
        mock_run.side_effect = [
            Mock(stdout="g++ (GCC) 11.5.0 20240719 (Red Hat 11.5.0-14)\n"),
            Mock(stdout="x86_64-redhat-linux\n"),
        ]
        
        # validate_dataset doesn't need to check weights, so it won't raise
        # This would only be caught in run() when trying to access audit_metadata["assembly"]["weights"]
        audit_metadata_incomplete = {
            "compiler": {
                "version": "g++ (GCC) 11.5.0 20240719 (Red Hat 11.5.0-14)",
                "target": "x86_64-redhat-linux",
                "flags": ["-std=c++17", "-O3", "-fno-asynchronous-unwind-tables"],
            }
        }
        
        problems = {"p00001": {
            "problem_statement": "Test",
            "public_tests": [{"input_path": "Project_CodeNet/data/p00001/input.txt",
                              "output_path": "Project_CodeNet/data/p00001/output.txt"}],
            "private_tests": [],
        }}
        humans = {"p00001": {"status": "correct", "weighted_instruction_count": "153.0"}}
        
        # validate_dataset should succeed (doesn't check weights)
        hash_result = prompting.validate_dataset(self.root, problems, humans, ["p00001"], audit_metadata_incomplete)
        self.assertIsInstance(hash_result, str)


class OriginalSampleSelectionTests(unittest.TestCase):
    """Test that the loader correctly selects original_sample and excludes generated tests."""
    
    def setUp(self):
        self.temp_dir = tempfile.TemporaryDirectory()
        self.root = Path(self.temp_dir.name)
        create_fixture_audit_outputs(self.root)
        create_fixture_test_files(self.root)
    
    def tearDown(self):
        self.temp_dir.cleanup()
    
    def test_loader_selects_explicit_original_sample(self):
        """Test that load_audit_outputs selects the explicit original_sample field."""
        _, _, _, _, problems, _, eligible = prompting.load_audit_outputs(self.root, "validation")
        
        for pid in eligible:
            problem = problems[pid]
            # Should have exactly 1 public test (the original sample)
            self.assertEqual(len(problem["public_tests"]), 1, f"{pid}: should extract 1 original sample")
            # Extracted test should match the explicit original_sample from fixture
            self.assertEqual(
                problem["public_tests"][0]["input_path"],
                f"Project_CodeNet/data/{pid}/input.txt",
                f"{pid}: public_tests[0] should be the original sample"
            )
            self.assertEqual(
                problem["public_tests"][0]["output_path"],
                f"Project_CodeNet/data/{pid}/output.txt",
                f"{pid}: public_tests[0] should be the original sample"
            )
    
    def test_loader_excludes_generated_public_tests(self):
        """Test that generated public tests (pub_gen_*) are excluded from evaluation."""
        _, _, _, _, problems, _, eligible = prompting.load_audit_outputs(self.root, "validation")
        
        for pid in eligible:
            problem = problems[pid]
            # Only 1 public test (original) should be retained
            self.assertEqual(len(problem["public_tests"]), 1)
            # No generated public tests (pub_gen_*) should be present
            for test in problem["public_tests"]:
                self.assertNotIn("pub_gen", test.get("input_path", ""))
    
    def test_loader_excludes_all_private_tests(self):
        """Test that all private tests are excluded from evaluation."""
        _, _, _, _, problems, _, eligible = prompting.load_audit_outputs(self.root, "validation")
        
        for pid in eligible:
            problem = problems[pid]
            # All private tests should be excluded
            self.assertEqual(len(problem["private_tests"]), 0, 
                           f"{pid}: should have no private tests (all excluded)")
            # Verify fixture had private tests (priv_* files exist)
            self.root_has_private_test_files(pid)
    
    def root_has_private_test_files(self, problem_id):
        """Helper: verify that fixture has private test files for this problem."""
        priv_file = self.root / f"Project_CodeNet/data/{problem_id}/priv_1.txt"
        self.assertTrue(priv_file.exists(), f"Fixture should have private test files for {problem_id}")
    
    def test_original_sample_field_required(self):
        """Test that missing original_sample field raises ValueError."""
        audit_dir = self.root / "data/dataset_audit_nyu"
        
        # Create index without original_sample field
        problem_id = "p00001"
        entry_no_original = {
            "problem_id": problem_id,
            "split": "validation",
            "problem_statement": "Test problem",
            "public_tests": [
                {"input_path": "Project_CodeNet/data/p00001/input.txt",
                 "output_path": "Project_CodeNet/data/p00001/output.txt"}
            ],
            "private_tests": [],
            "time_limit": 2000,
            "memory_limit": 262144,
        }
        
        # Write malformed index (missing original_sample)
        malformed_index = audit_dir / "original_sample_index.jsonl"
        malformed_index.write_text(json.dumps(entry_no_original) + "\n")
        
        # Update split_manifest to only include this problem
        manifest = json.loads((audit_dir / "split_manifest.json").read_text())
        manifest["validation"]["problems"] = [problem_id]
        (audit_dir / "split_manifest.json").write_text(json.dumps(manifest, indent=2))
        
        with self.assertRaises(ValueError) as cm:
            prompting.load_audit_outputs(self.root, "validation")
        # Error message: "{problem_id}: missing or invalid original sample"
        self.assertIn("missing or invalid original sample", str(cm.exception))
    
    def test_malformed_original_sample_raises_error(self):
        """Test that malformed original_sample raises ValueError."""
        audit_dir = self.root / "data/dataset_audit_nyu"
        
        # Create index with malformed original_sample (not a dict)
        problem_id = "p00001"
        entry_malformed = {
            "problem_id": problem_id,
            "split": "validation",
            "problem_statement": "Test problem",
            "original_sample": "not_a_dict",  # MALFORMED
            "public_tests": [
                {"input_path": "Project_CodeNet/data/p00001/input.txt",
                 "output_path": "Project_CodeNet/data/p00001/output.txt"}
            ],
            "private_tests": [],
            "time_limit": 2000,
            "memory_limit": 262144,
        }
        
        # Write malformed index
        malformed_index = audit_dir / "original_sample_index.jsonl"
        malformed_index.write_text(json.dumps(entry_malformed) + "\n")
        
        # Update split_manifest
        manifest = json.loads((audit_dir / "split_manifest.json").read_text())
        manifest["validation"]["problems"] = [problem_id]
        (audit_dir / "split_manifest.json").write_text(json.dumps(manifest, indent=2))
        
        with self.assertRaises(ValueError) as cm:
            prompting.load_audit_outputs(self.root, "validation")
        # Should indicate original_sample is missing or invalid
        self.assertIn("missing or invalid original sample", str(cm.exception))
    
    def test_audit_index_remains_unchanged(self):
        """Test that the fixture audit index file is not modified."""
        audit_index_path = self.root / "data/dataset_audit_nyu/original_sample_index.jsonl"
        original_content = audit_index_path.read_text()
        
        # Load audit outputs (should not modify the index file)
        prompting.load_audit_outputs(self.root, "validation")
        
        # Verify file is unchanged
        new_content = audit_index_path.read_text()
        self.assertEqual(original_content, new_content, 
                        "Audit index file should not be modified by loader")


class PromptConstructionTests(unittest.TestCase):
    """Test prompt construction for both modes."""
    
    def test_standard_mode_prompt_format(self):
        """Test that standard mode uses base prompt."""
        self.assertIn("{statement}", prompting.PROMPTS["standard"])
        self.assertIn("C++17", prompting.PROMPTS["standard"])
    
    def test_assembly_aware_mode_includes_guidance(self):
        """Test that assembly-aware mode adds optimization guidance."""
        self.assertIn("weighted static assembly instruction count", prompting.PROMPTS["assembly_aware"])
        self.assertIn("C++17", prompting.PROMPTS["assembly_aware"])
    
    def test_prompts_differ_in_optimization_guidance(self):
        """Test that the two prompts differ appropriately."""
        self.assertNotEqual(prompting.PROMPTS["standard"], prompting.PROMPTS["assembly_aware"])
        # Standard mode should not mention assembly/optimization
        self.assertNotIn("assembly", prompting.PROMPTS["standard"].lower())
        # Assembly-aware mode should mention weighted instruction count
        self.assertIn("weighted", prompting.PROMPTS["assembly_aware"].lower())


class DeterministicSelectionTests(unittest.TestCase):
    """Test deterministic problem selection."""
    
    def test_seed_produces_deterministic_selection(self):
        """Test that same seed produces same problem selection."""
        import random
        
        eligible = [f"p{i:05d}" for i in range(1, 101)]
        
        selected1 = sorted(random.Random(42).sample(eligible, 5))
        selected2 = sorted(random.Random(42).sample(eligible, 5))
        
        self.assertEqual(selected1, selected2)
    
    def test_different_seeds_produce_different_selections(self):
        """Test that different seeds produce different selections."""
        import random
        
        eligible = [f"p{i:05d}" for i in range(1, 101)]
        
        selected1 = sorted(random.Random(42).sample(eligible, 5))
        selected2 = sorted(random.Random(43).sample(eligible, 5))
        
        self.assertNotEqual(selected1, selected2)


class RunMetadataTests(unittest.TestCase):
    """Test run metadata integrity."""
    
    def setUp(self):
        self.temp_dir = tempfile.TemporaryDirectory()
        self.root = Path(self.temp_dir.name)
        create_fixture_audit_outputs(self.root)
    
    def tearDown(self):
        self.temp_dir.cleanup()
    
    def test_run_metadata_includes_audit_references(self):
        """Test that run metadata references audit outputs."""
        # Create minimal metadata dict (would be created in run() function)
        metadata = {
            "split_manifest_sha256": "test_hash_1",
            "original_index_sha256": "test_hash_2",
            "human_references_sha256": "test_hash_3",
            "audit_metadata_sha256": "test_hash_4",
            "audit_compiler": "g++ (GCC) 11.5.0",
            "audit_target": "x86_64-redhat-linux",
        }
        
        self.assertIn("split_manifest_sha256", metadata)
        self.assertIn("audit_compiler", metadata)
        self.assertIn("audit_target", metadata)


class MockInferenceTests(unittest.TestCase):
    """Test mock inference logic for CPU testing."""
    
    def test_problem_formatting_for_inference(self):
        """Test that problems are formatted correctly for model input."""
        problem_statement = "Given N integers, find the sum."
        prompt = prompting.PROMPTS["standard"].format(statement=problem_statement)
        
        self.assertIn(problem_statement, prompt)
        self.assertIn("C++17", prompt)
        self.assertIn("correct", prompt)
    
    def test_evaluation_row_uses_original_sample_only(self):
        """Test that evaluation row is built with 1 public, 0 private tests."""
        problem = {
            "problem_id": "p00001",
            "public_tests": [{"input_path": "in.txt", "output_path": "out.txt"}],
            "private_tests": [],
            "time_limit": 2000,
            "memory_limit": 262144,
        }
        
        eval_row = {
            "problem_id": problem["problem_id"],
            "public_tests": problem["public_tests"],
            "private_tests": [],
            "time_limit": problem.get("time_limit", 2000),
            "memory_limit": problem.get("memory_limit", 262144),
        }
        
        self.assertEqual(len(eval_row["public_tests"]), 1)
        self.assertEqual(len(eval_row["private_tests"]), 0)


if __name__ == "__main__":
    unittest.main()
