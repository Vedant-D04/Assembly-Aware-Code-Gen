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
    decide_acceptance,
    evaluate_public,
    final_metrics,
    load_completed_final,
    source_hash,
    validate_saved_source,
)


def row():
    return {
        "problem_id": "p00001",
        "public_tests": [{"input_path": "public.in", "output_path": "public.out"}],
        "private_tests": [{"input_path": "private.in", "output_path": "private.out"}],
    }


class IterativeMethodologyTests(unittest.TestCase):
    def test_public_evaluation_does_not_modify_original_row(self):
        original = row()
        observed = {}

        def fake_evaluator(source, evaluated_row, root, weights):
            observed["private_tests"] = evaluated_row["private_tests"]
            return {"status": "correct", "tests_passed": 1, "tests_total": 1}

        evaluate_public(Path("solution.cpp"), original, Path("."), {}, fake_evaluator)
        self.assertEqual(len(observed["private_tests"]), 0)
        self.assertEqual(len(original["private_tests"]), 1)

    def test_private_results_do_not_affect_acceptance(self):
        self.assertEqual(
            decide_acceptance("correct", 100, "correct", 90),
            (True, "strictly_lower_public_correct_assembly_score"),
        )
        self.assertEqual(
            decide_acceptance("correct", 100, "incorrect", None),
            (False, "candidate_not_public_correct_preserve_best"),
        )

    def test_rejected_latest_candidate_changes_followup_prompt(self):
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
        candidate = "int main() { return 0; }\n"
        cached = {"iteration": 1, "source_sha256": source_hash(candidate),
                  "evaluation_scope": "public", "status": "correct"}
        self.assertIs(cached_public_evaluation([cached], source_hash(candidate)), cached)

    def test_missing_or_corrupted_accepted_source_is_rejected(self):
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "solution.cpp"
            with self.assertRaises(ValueError):
                validate_saved_source(path, {"source_sha256": "missing"})
            path.write_text("int main() { return 0; }\n")
            with self.assertRaises(ValueError):
                validate_saved_source(path, {"source_sha256": "corrupted"})

    def test_tokens_count_only_actual_model_calls(self):
        total = cumulative_tokens(
            {"input_tokens": 10, "generated_tokens": 99, "model_call": False},
            [
                {"input_tokens": 20, "generated_tokens": 30, "model_call": True},
                {"input_tokens": 40, "generated_tokens": 50, "model_call": True},
                {"input_tokens": 60, "generated_tokens": 70, "model_call": False},
            ],
        )
        self.assertEqual(total, {
            "input_tokens": 60, "generated_tokens": 80,
            "skipped_prompt_tokens": 70, "model_calls": 2,
        })

    def test_public_correct_candidate_can_fail_final_private_evaluation(self):
        with tempfile.TemporaryDirectory() as directory:
            output = Path(directory)
            problem_dir = output / "problems" / "p00001" / "iteration_0"
            problem_dir.mkdir(parents=True)
            initial = {
                "problem_id": "p00001", "status": "correct",
                "weighted_instruction_count": 100,
            }
            (problem_dir / "result.json").write_text(
                '{"problem_id":"p00001","status":"correct","weighted_instruction_count":100}\n'
            )
            metrics = final_metrics(
                {"humans": {"p00001": {"best_weighted_count": "80"}}},
                "p00001",
                initial,
                None,
                [],
                {"status": "incorrect", "tests_passed": 1, "tests_total": 2},
                output,
            )
            self.assertEqual(metrics["final_full_status"], "incorrect")
            self.assertEqual(metrics["iterations_completed"], 0)

    def test_completed_final_requires_result_hash_and_source_hash(self):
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
                "final_full_result_sha256": hashlib.sha256(
                    result.read_bytes()
                ).hexdigest(),
            }
            (final_dir / "final.json").write_text(json.dumps(metrics))
            self.assertEqual(load_completed_final(final_dir), metrics)
            result.write_text('{"status":"changed"}\n')
            with self.assertRaises(ValueError):
                load_completed_final(final_dir)


if __name__ == "__main__":
    unittest.main()
