import hashlib
import json
import tempfile
import unittest
from pathlib import Path

from step3_qwen15b_iterative import (
    build_refinement_prompt,
    cached_public_evaluation,
    correctness_feedback,
    cumulative_tokens,
    cumulative_tokens_detailed,
    decide_acceptance,
    evaluate_public,
    final_metrics,
    load_completed_final,
    load_json,
    source_hash,
    validate_saved_source,
    write_summary,
)


def row():
    return {
        "problem_id": "p00001",
        "public_tests": [{"input_path": "public.in", "output_path": "public.out"}],
        "private_tests": [{"input_path": "private.in", "output_path": "private.out"}],
    }


class IterativeMethodologyTests(unittest.TestCase):
    def test_public_evaluation_does_not_modify_original_row(self):
        """Evaluate original sample without mutating the dataset row."""
        original = row()
        observed = {}

        def fake_evaluator(source, evaluated_row, root, weights):
            observed["private_tests"] = evaluated_row["private_tests"]
            return {"status": "correct", "tests_passed": 1, "tests_total": 1}

        evaluate_public(Path("solution.cpp"), original, Path("."), {}, fake_evaluator)
        # Original sample evaluation removes private tests
        self.assertEqual(len(observed["private_tests"]), 0)
        # Original row is unchanged
        self.assertEqual(len(original["private_tests"]), 1)

    def test_original_sample_evaluation_scope_set(self):
        """Verify evaluation_scope is set to 'original_sample' for original sample evaluation."""
        result = {}

        def fake_evaluator(source, evaluated_row, root, weights):
            return {"status": "correct", "tests_passed": 1, "tests_total": 1}

        result = evaluate_public(Path("solution.cpp"), row(), Path("."), {}, fake_evaluator)
        self.assertEqual(result["evaluation_scope"], "original_sample")

    def test_private_results_do_not_affect_acceptance(self):
        """Correctness takes priority over assembly efficiency."""
        self.assertEqual(
            decide_acceptance("correct", 100, "correct", 90),
            (True, "strictly_lower_public_correct_assembly_score"),
        )
        self.assertEqual(
            decide_acceptance("correct", 100, "incorrect", None),
            (False, "candidate_not_public_correct_preserve_best"),
        )

    def test_rejected_latest_candidate_changes_followup_prompt(self):
        """Rejected candidates' reasons are included in refinement prompts."""
        best = {"status": "correct", "tests_passed": 1, "tests_total": 1,
                "test_results": [{"status": "passed"}],
                "weighted_instruction_count": 100}
        first = dict(best, status="incorrect", acceptance_reason="candidate_not_public_correct",
                     tests_passed=0, test_results=[{"status": "wrong_answer"}])
        prompt = build_refinement_prompt("Solve it", best, first, None, 2)
        self.assertIn("Refinement attempt: 2", prompt)
        self.assertIn("candidate_not_public_correct", prompt)
        self.assertIn("Try a", prompt)

    def test_feedback_distinguishes_compile_and_no_tests(self):
        """Compiler errors vs missing test results produce different feedback."""
        self.assertIn("Compilation failed", correctness_feedback({
            "status": "compile_error", "test_results": [], "tests_total": 1,
        }))
        self.assertEqual(
            correctness_feedback({"status": "incorrect", "test_results": [], "tests_total": 1}),
            "No public tests were executed.",
        )
        self.assertIn("1/2", correctness_feedback({
            "status": "incorrect", "tests_passed": 1, "tests_total": 2,
            "test_results": [{"status": "passed"}, {"status": "wrong_answer"}],
        }))

    def test_duplicate_candidate_lookup_uses_cached_public_result(self):
        """Duplicate candidates can reuse cached original-sample evaluation."""
        candidate = "int main() { return 0; }\n"
        cached = {"iteration": 1, "source_sha256": source_hash(candidate),
                  "evaluation_scope": "original_sample", "status": "correct"}
        self.assertIs(cached_public_evaluation([cached], source_hash(candidate)), cached)

    def test_duplicate_candidate_accepts_legacy_evaluation_scope(self):
        """Legacy 'public' evaluation_scope is still recognized for backward compatibility."""
        candidate = "int main() { return 0; }\n"
        # Legacy cached result with old terminology
        cached = {"iteration": 1, "source_sha256": source_hash(candidate),
                  "evaluation_scope": "public", "status": "correct"}
        self.assertIs(cached_public_evaluation([cached], source_hash(candidate)), cached)

    def test_missing_or_corrupted_accepted_source_is_rejected(self):
        """Source file integrity is validated on resume."""
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "solution.cpp"
            with self.assertRaises(ValueError):
                validate_saved_source(path, {"source_sha256": "missing"})
            path.write_text("int main() { return 0; }\n")
            with self.assertRaises(ValueError):
                validate_saved_source(path, {"source_sha256": "corrupted"})

    def test_tokens_count_only_actual_model_calls(self):
        """Token accounting excludes cached and skipped evaluations."""
        total = cumulative_tokens(
            {"input_tokens": 10, "generated_tokens": 99, "model_call": False},
            [
                {"input_tokens": 20, "generated_tokens": 30, "model_call": True},
                {"input_tokens": 40, "generated_tokens": 50, "model_call": True},
                {"input_tokens": 60, "generated_tokens": 70, "model_call": False},
            ],
        )
        self.assertEqual(total, {
            "input_tokens": 60,
            "generated_tokens": 80,
            "model_calls": 2,
            "skipped_prompt_tokens": 70,
        })

    def test_public_correct_candidate_can_fail_final_full_evaluation(self):
        """Final full evaluation may fail even if original sample passed."""
        with tempfile.TemporaryDirectory() as directory:
            output = Path(directory)
            problem_dir = output / "problems" / "p00001" / "iteration_0"
            problem_dir.mkdir(parents=True)
            initial = {
                "problem_id": "p00001", "status": "correct",
                "weighted_instruction_count": 100,
                "input_tokens": 100, "generated_tokens": 50,
                "model_call": True,
            }
            (problem_dir / "result.json").write_text(
                json.dumps(initial) + "\n"
            )
            metrics = final_metrics(
                {"split": "validation", "humans": {"p00001": {"weighted_instruction_count": 80}}},
                "p00001",
                initial,
                None,
                [],
                {"status": "incorrect", "tests_passed": 1, "tests_total": 2},
                output,
            )
            # Final full evaluation can be incorrect even though selection was based on original sample
            self.assertEqual(metrics["final_full_evaluation_status"], "incorrect")
            self.assertEqual(metrics["iterations_completed"], 0)

    def test_completed_final_requires_result_hash_and_source_hash(self):
        """Final results require hash validation for integrity."""
        with tempfile.TemporaryDirectory() as directory:
            final_dir = Path(directory)
            source = final_dir / "solution.cpp"
            result = final_dir / "result.json"
            source.write_text("int main() { return 0; }\n")
            result.write_text('{"status":"correct","evaluation_scope":"full"}\n')
            metrics = {
                "selected_source_sha256": hashlib.sha256(
                    source.read_bytes()
                ).hexdigest(),
                "final_full_evaluation_result_sha256": hashlib.sha256(
                    result.read_bytes()
                ).hexdigest(),
            }
            (final_dir / "final.json").write_text(json.dumps(metrics))
            self.assertEqual(load_completed_final(final_dir), metrics)
            # Modifying result invalidates hash
            result.write_text('{"status":"changed"}\n')
            with self.assertRaises(ValueError):
                load_completed_final(final_dir)

    def test_completed_final_uses_evaluation_result_hash_key(self):
        """Final results use updated hash key name."""
        with tempfile.TemporaryDirectory() as directory:
            final_dir = Path(directory)
            source = final_dir / "solution.cpp"
            result = final_dir / "result.json"
            source.write_text("int main() { return 0; }\n")
            result.write_text('{"status":"correct"}\n')
            metrics = {
                "selected_source_sha256": hashlib.sha256(
                    source.read_bytes()
                ).hexdigest(),
                "final_full_evaluation_result_sha256": hashlib.sha256(
                    result.read_bytes()
                ).hexdigest(),
            }
            (final_dir / "final.json").write_text(json.dumps(metrics))
            # Should succeed with new key
            loaded = load_completed_final(final_dir)
            self.assertEqual(loaded["final_full_evaluation_result_sha256"],
                             hashlib.sha256(result.read_bytes()).hexdigest())


class TokenAccountingRegressionTests(unittest.TestCase):
    """Numerical regression tests for token accounting with actual smoke-test evidence."""

    def test_five_problem_smoke_test_baseline_tokens(self):
        """Verify five-problem smoke test baseline generation tokens."""
        # Baseline tokens from real smoke test: p00026, p00946, p02457, p03631, p03932
        with tempfile.TemporaryDirectory() as tmpdir:
            output = Path(tmpdir)
            problems_data = {
                "split": "test",
                "selected_ids": ["p00026", "p00946", "p02457", "p03631", "p03932"],
                "humans": {
                    pid: {"weighted_instruction_count": 100}
                    for pid in ["p00026", "p00946", "p02457", "p03631", "p03932"]
                },
            }

            # Create result records for the five-problem smoke test
            test_problems = {
                "p00026": (535, 623, 1, 1469, 664, 1),  # input, baseline_gen, baseline_calls, iter1_input, iter1_gen, iter1_calls
                "p00946": (500, 234, 1, 1000, 223, 1),
                "p02457": (600, 393, 1, 1200, 422, 1),
                "p03631": (400, 188, 1, 800, 181, 1),
                "p03932": (550, 437, 1, 1100, 361, 1),
            }

            completed = {}
            for pid, (baseline_input, baseline_gen, baseline_calls, iter1_input, iter1_gen, iter1_calls) in test_problems.items():
                # Create iteration 0 (baseline)
                iter0_dir = output / "problems" / pid / "iteration_0"
                iter0_dir.mkdir(parents=True)
                iter0_result = {
                    "problem_id": pid,
                    "iteration": 0,
                    "status": "compile_error",
                    "input_tokens": baseline_input,
                    "generated_tokens": baseline_gen,
                    "model_call": True,
                    "source_sha256": source_hash("baseline_code"),
                }
                (iter0_dir / "result.json").write_text(json.dumps(iter0_result) + "\n")
                (iter0_dir / "solution.cpp").write_text("baseline_code")

                # Create iteration 1 (refinement)
                iter1_dir = output / "problems" / pid / "iteration_1"
                iter1_dir.mkdir(parents=True)
                iter1_result = {
                    "problem_id": pid,
                    "iteration": 1,
                    "status": "compile_error",
                    "input_tokens": iter1_input,
                    "generated_tokens": iter1_gen,
                    "model_call": True,
                    "accepted": False,
                    "source_sha256": source_hash("iter1_code"),
                }
                (iter1_dir / "result.json").write_text(json.dumps(iter1_result) + "\n")
                (iter1_dir / "solution.cpp").write_text("iter1_code")

                # Create final directory
                final_dir = output / "problems" / pid / "final"
                final_dir.mkdir(parents=True)
                (final_dir / "solution.cpp").write_text("final_code")

                # Compute metrics
                initial = iter0_result
                tokens = cumulative_tokens_detailed(initial, [iter1_result])

                metrics = {
                    "problem_id": pid,
                    "split": "test",
                    "initial_original_sample_status": "compile_error",
                    "best_original_sample_status": "compile_error",
                    "baseline_generation_tokens": tokens["baseline_generated_tokens"],
                    "iterative_generation_tokens": tokens["iterative_generated_tokens"],
                    "cumulative_generation_tokens": tokens["cumulative_generated_tokens"],
                    "baseline_input_tokens": tokens["baseline_input_tokens"],
                    "iterative_input_tokens": tokens["iterative_input_tokens"],
                    "cumulative_input_tokens": tokens["cumulative_input_tokens"],
                    "baseline_model_calls": tokens["baseline_model_calls"],
                    "iterative_model_calls": tokens["iterative_model_calls"],
                    "cumulative_model_calls": tokens["cumulative_model_calls"],
                    "iterations_completed": 1,
                }
                completed[pid] = metrics

            # Aggregate and verify
            total_baseline_gen = sum(m["baseline_generation_tokens"] for m in completed.values())
            total_iterative_gen = sum(m["iterative_generation_tokens"] for m in completed.values())
            total_cumulative_gen = sum(m["cumulative_generation_tokens"] for m in completed.values())
            total_baseline_calls = sum(m["baseline_model_calls"] for m in completed.values())
            total_iterative_calls = sum(m["iterative_model_calls"] for m in completed.values())
            total_cumulative_calls = sum(m["cumulative_model_calls"] for m in completed.values())

            # Expected from spec
            self.assertEqual(total_baseline_gen, 1875, "Baseline generation tokens mismatch")
            self.assertEqual(total_iterative_gen, 1851, "Iterative generation tokens mismatch")
            self.assertEqual(total_cumulative_gen, 3726, "Cumulative generation tokens mismatch")
            self.assertEqual(total_baseline_calls, 5, "Baseline model calls mismatch")
            self.assertEqual(total_iterative_calls, 5, "Iterative model calls mismatch")
            self.assertEqual(total_cumulative_calls, 10, "Cumulative model calls mismatch")

    def test_p00026_detailed_token_accounting(self):
        """Verify detailed token accounting for p00026."""
        with tempfile.TemporaryDirectory() as tmpdir:
            output = Path(tmpdir)

            # Iteration 0: baseline
            iter0_dir = output / "problems" / "p00026" / "iteration_0"
            iter0_dir.mkdir(parents=True)
            iter0_result = {
                "problem_id": "p00026",
                "iteration": 0,
                "status": "compile_error",
                "input_tokens": 535,
                "generated_tokens": 623,
                "model_call": True,
                "source_sha256": source_hash("baseline"),
            }
            (iter0_dir / "result.json").write_text(json.dumps(iter0_result) + "\n")
            (iter0_dir / "solution.cpp").write_text("baseline")

            # Iteration 1: refinement
            iter1_dir = output / "problems" / "p00026" / "iteration_1"
            iter1_dir.mkdir(parents=True)
            iter1_result = {
                "problem_id": "p00026",
                "iteration": 1,
                "status": "compile_error",
                "input_tokens": 1469,
                "generated_tokens": 664,
                "model_call": True,
                "accepted": False,
                "source_sha256": source_hash("iter1"),
            }
            (iter1_dir / "result.json").write_text(json.dumps(iter1_result) + "\n")
            (iter1_dir / "solution.cpp").write_text("iter1")

            tokens = cumulative_tokens_detailed(iter0_result, [iter1_result])

            # Verify exact expected values from spec
            self.assertEqual(tokens["cumulative_input_tokens"], 2004)
            self.assertEqual(tokens["cumulative_generated_tokens"], 1287)
            self.assertEqual(tokens["baseline_generated_tokens"], 623)
            self.assertEqual(tokens["iterative_generated_tokens"], 664)
            self.assertEqual(tokens["baseline_model_calls"], 1)
            self.assertEqual(tokens["iterative_model_calls"], 1)
            self.assertEqual(tokens["cumulative_model_calls"], 2)

    def test_zero_refinement_iterations(self):
        """Zero refinement iterations (only baseline, no iterations)."""
        baseline = {
            "input_tokens": 100,
            "generated_tokens": 50,
            "model_call": True,
        }
        tokens = cumulative_tokens_detailed(baseline, [])

        self.assertEqual(tokens["baseline_generated_tokens"], 50)
        self.assertEqual(tokens["iterative_generated_tokens"], 0)
        self.assertEqual(tokens["cumulative_generated_tokens"], 50)
        self.assertEqual(tokens["baseline_model_calls"], 1)
        self.assertEqual(tokens["iterative_model_calls"], 0)
        self.assertEqual(tokens["cumulative_model_calls"], 1)

    def test_multiple_refinement_iterations(self):
        """Multiple refinement iterations (iteration 1, 2, 3)."""
        baseline = {
            "input_tokens": 100,
            "generated_tokens": 50,
            "model_call": True,
        }
        iterations = [
            {"input_tokens": 200, "generated_tokens": 60, "model_call": True},
            {"input_tokens": 300, "generated_tokens": 70, "model_call": True},
            {"input_tokens": 400, "generated_tokens": 80, "model_call": True},
        ]
        tokens = cumulative_tokens_detailed(baseline, iterations)

        self.assertEqual(tokens["baseline_generated_tokens"], 50)
        self.assertEqual(tokens["iterative_generated_tokens"], 210)  # 60 + 70 + 80
        self.assertEqual(tokens["cumulative_generated_tokens"], 260)
        self.assertEqual(tokens["baseline_model_calls"], 1)
        self.assertEqual(tokens["iterative_model_calls"], 3)
        self.assertEqual(tokens["cumulative_model_calls"], 4)

    def test_rejected_candidates_counted(self):
        """Rejected candidates' tokens must be counted."""
        baseline = {
            "input_tokens": 100,
            "generated_tokens": 50,
            "model_call": True,
        }
        iterations = [
            {"input_tokens": 200, "generated_tokens": 60, "model_call": True, "accepted": False},
            {"input_tokens": 300, "generated_tokens": 70, "model_call": True, "accepted": True},
        ]
        tokens = cumulative_tokens_detailed(baseline, iterations)

        # Both iterations count even though first was rejected
        self.assertEqual(tokens["iterative_generated_tokens"], 130)  # 60 + 70
        self.assertEqual(tokens["iterative_model_calls"], 2)

    def test_duplicate_candidates_with_cached_evaluations(self):
        """Duplicate candidates with cached evaluations must still be counted if model_call: true."""
        baseline = {
            "input_tokens": 100,
            "generated_tokens": 50,
            "model_call": True,
        }
        iterations = [
            # First candidate generated by model
            {"input_tokens": 200, "generated_tokens": 60, "model_call": True},
            # Same candidate reused with evaluation_scope indicating cached result
            {"input_tokens": 200, "generated_tokens": 60, "model_call": True, "evaluation_scope": "original_sample"},
        ]
        tokens = cumulative_tokens_detailed(baseline, iterations)

        # Both are counted as model calls (not cached generation)
        self.assertEqual(tokens["iterative_generated_tokens"], 120)  # 60 + 60
        self.assertEqual(tokens["iterative_model_calls"], 2)

    def test_skipped_model_generations(self):
        """Skipped model generations must not be counted."""
        baseline = {
            "input_tokens": 100,
            "generated_tokens": 50,
            "model_call": True,
        }
        iterations = [
            # Actually generated
            {"input_tokens": 200, "generated_tokens": 60, "model_call": True},
            # Skipped (e.g., cached evaluation without regeneration)
            {"input_tokens": 300, "generated_tokens": 70, "model_call": False},
            # Actually generated
            {"input_tokens": 400, "generated_tokens": 80, "model_call": True},
        ]
        tokens = cumulative_tokens_detailed(baseline, iterations)

        # Only count model_call: true
        self.assertEqual(tokens["iterative_generated_tokens"], 140)  # 60 + 80
        self.assertEqual(tokens["iterative_model_calls"], 2)
        # Skipped should go to skipped_prompt_tokens
        self.assertEqual(tokens["skipped_prompt_tokens"], 300)

    def test_partial_completion_with_mixed_model_calls(self):
        """Partial completion with mixed skipped and model generations."""
        baseline = {
            "input_tokens": 100,
            "generated_tokens": 50,
            "model_call": True,
        }
        iterations = [
            {"input_tokens": 200, "generated_tokens": 60, "model_call": True},
            {"input_tokens": 300, "generated_tokens": 0, "model_call": False},  # Skipped
            # Problem incomplete beyond this
        ]
        tokens = cumulative_tokens_detailed(baseline, iterations)

        self.assertEqual(tokens["baseline_generated_tokens"], 50)
        self.assertEqual(tokens["iterative_generated_tokens"], 60)
        self.assertEqual(tokens["cumulative_generated_tokens"], 110)
        self.assertEqual(tokens["baseline_model_calls"], 1)
        self.assertEqual(tokens["iterative_model_calls"], 1)
        self.assertEqual(tokens["cumulative_model_calls"], 2)
        self.assertEqual(tokens["skipped_prompt_tokens"], 300)

    def test_missing_input_tokens_raises_error(self):
        """Missing input_tokens field should raise KeyError."""
        baseline = {
            "generated_tokens": 100,
            "model_call": True,
            # Missing input_tokens
        }
        iterations = []
        with self.assertRaises(KeyError) as ctx:
            cumulative_tokens_detailed(baseline, iterations)
        self.assertIn("input_tokens", str(ctx.exception))

    def test_missing_generated_tokens_raises_error(self):
        """Missing generated_tokens field should raise KeyError."""
        baseline = {
            "input_tokens": 100,
            "model_call": True,
            # Missing generated_tokens
        }
        iterations = []
        with self.assertRaises(KeyError) as ctx:
            cumulative_tokens_detailed(baseline, iterations)
        self.assertIn("generated_tokens", str(ctx.exception))

    def test_missing_model_call_raises_error(self):
        """Missing model_call field should raise KeyError."""
        baseline = {
            "input_tokens": 100,
            "generated_tokens": 100,
            # Missing model_call
        }
        iterations = []
        with self.assertRaises(KeyError) as ctx:
            cumulative_tokens_detailed(baseline, iterations)
        self.assertIn("model_call", str(ctx.exception))

    def test_negative_input_tokens_raises_error(self):
        """Negative input_tokens should raise ValueError."""
        baseline = {
            "input_tokens": -100,
            "generated_tokens": 100,
            "model_call": True,
        }
        iterations = []
        with self.assertRaises(ValueError) as ctx:
            cumulative_tokens_detailed(baseline, iterations)
        self.assertIn("nonnegative", str(ctx.exception).lower())

    def test_negative_generated_tokens_raises_error(self):
        """Negative generated_tokens should raise ValueError."""
        baseline = {
            "input_tokens": 100,
            "generated_tokens": -100,
            "model_call": True,
        }
        iterations = []
        with self.assertRaises(ValueError) as ctx:
            cumulative_tokens_detailed(baseline, iterations)
        self.assertIn("nonnegative", str(ctx.exception).lower())

    def test_non_boolean_model_call_raises_error(self):
        """Non-boolean model_call should raise TypeError."""
        baseline = {
            "input_tokens": 100,
            "generated_tokens": 100,
            "model_call": "true",  # String instead of boolean
        }
        iterations = []
        with self.assertRaises(TypeError) as ctx:
            cumulative_tokens_detailed(baseline, iterations)
        self.assertIn("boolean", str(ctx.exception).lower())

    def test_non_integer_input_tokens_raises_error(self):
        """Non-integer input_tokens should raise TypeError."""
        baseline = {
            "input_tokens": 100.5,  # Float instead of integer
            "generated_tokens": 100,
            "model_call": True,
        }
        iterations = []
        with self.assertRaises(TypeError) as ctx:
            cumulative_tokens_detailed(baseline, iterations)
        self.assertIn("int", str(ctx.exception).lower())

    def test_baseline_plus_iterative_equals_cumulative(self):
        """Baseline plus iterative must always equal cumulative."""
        baseline = {"input_tokens": 100, "generated_tokens": 50, "model_call": True}
        iterations = [
            {"input_tokens": 200, "generated_tokens": 60, "model_call": True},
            {"input_tokens": 300, "generated_tokens": 70, "model_call": True},
        ]
        tokens = cumulative_tokens_detailed(baseline, iterations)

        # Verify additive property
        self.assertEqual(
            tokens["baseline_generated_tokens"] + tokens["iterative_generated_tokens"],
            tokens["cumulative_generated_tokens"]
        )
        self.assertEqual(
            tokens["baseline_input_tokens"] + tokens["iterative_input_tokens"],
            tokens["cumulative_input_tokens"]
        )
        self.assertEqual(
            tokens["baseline_model_calls"] + tokens["iterative_model_calls"],
            tokens["cumulative_model_calls"]
        )

    def test_write_summary_validates_per_problem_token_consistency(self):
        """write_summary should validate that baseline + iterative = cumulative per problem."""
        with tempfile.TemporaryDirectory() as tmpdir:
            output = Path(tmpdir)
            data = {
                "split": "test",
                "selected_ids": ["p00001"],
                "humans": {"p00001": {"weighted_instruction_count": 100}},
            }

            # Create a problem with inconsistent tokens
            completed = {
                "p00001": {
                    "problem_id": "p00001",
                    "initial_original_sample_status": "correct",
                    "best_original_sample_status": "correct",
                    "final_full_evaluation_status": "correct",
                    "baseline_generation_tokens": 50,
                    "iterative_generation_tokens": 60,
                    "cumulative_generation_tokens": 111,  # Should be 110!
                    "baseline_model_calls": 1,
                    "iterative_model_calls": 1,
                    "cumulative_model_calls": 2,
                }
            }

            # Should raise ValueError for inconsistent accounting
            with self.assertRaises(ValueError) as context:
                write_summary(output, data, completed)
            self.assertIn("Token accounting mismatch", str(context.exception))

    def test_summary_aggregates_tokens_correctly(self):
        """Summary should correctly aggregate tokens across problems."""
        with tempfile.TemporaryDirectory() as tmpdir:
            output = Path(tmpdir)
            data = {
                "split": "test",
                "selected_ids": ["p00001", "p00002"],
                "humans": {
                    "p00001": {"weighted_instruction_count": 100},
                    "p00002": {"weighted_instruction_count": 200},
                },
            }

            completed = {
                "p00001": {
                    "problem_id": "p00001",
                    "initial_original_sample_status": "correct",
                    "best_original_sample_status": "correct",
                    "final_full_evaluation_status": "correct",
                    "baseline_generation_tokens": 50,
                    "iterative_generation_tokens": 60,
                    "cumulative_generation_tokens": 110,
                    "baseline_model_calls": 1,
                    "iterative_model_calls": 1,
                    "cumulative_model_calls": 2,
                },
                "p00002": {
                    "problem_id": "p00002",
                    "initial_original_sample_status": "incorrect",
                    "best_original_sample_status": "correct",
                    "final_full_evaluation_status": "correct",
                    "baseline_generation_tokens": 100,
                    "iterative_generation_tokens": 150,
                    "cumulative_generation_tokens": 250,
                    "baseline_model_calls": 1,
                    "iterative_model_calls": 2,
                    "cumulative_model_calls": 3,
                },
            }

            write_summary(output, data, completed)
            summary = load_json(output / "summary.json")

            # Verify aggregation
            self.assertEqual(summary["baseline_generation_tokens"], 150)  # 50 + 100
            self.assertEqual(summary["iterative_generation_tokens"], 210)  # 60 + 150
            self.assertEqual(summary["cumulative_generation_tokens"], 360)  # 110 + 250
            self.assertEqual(summary["baseline_model_calls"], 2)  # 1 + 1
            self.assertEqual(summary["iterative_model_calls"], 3)  # 1 + 2
            self.assertEqual(summary["cumulative_model_calls"], 5)  # 2 + 3


if __name__ == "__main__":
    unittest.main()
