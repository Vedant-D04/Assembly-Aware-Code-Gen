"""Pilot comparison and split checks; no GPU libraries required."""

import unittest
import json
import tempfile
from pathlib import Path
from unittest.mock import patch

from grpo_pilot_validation import summarize
import grpo_pilot_validation as validation


class PilotTests(unittest.TestCase):
    def test_full_validation_count_preserves_pilot_subset(self):
        with tempfile.TemporaryDirectory() as temp:
            audit = Path(temp)
            ids = [f"p{i:05d}" for i in range(100, 200)]
            (audit / "split_manifest.json").write_text(json.dumps({"validation": {"problems": ids}}))
            training = [f"p{i:05d}" for i in range(16)]
            with patch.object(validation, "inputs", return_value=({}, {}, training, {}, audit)):
                small = validation.prepare(audit, 20)[3]
                full = validation.prepare(audit, 100)[3]
                self.assertEqual(full, ids)
                self.assertEqual(len(small), 20)
                self.assertTrue(set(small) <= set(full))
                self.assertFalse(set(training) & set(full))
                with self.assertRaises(ValueError):
                    validation.prepare(audit, 101)

    def test_matched_cohort_and_failure_denominators(self):
        rows = [
            {"method": "base", "problem_id": "p1", "status": "sample_pass", "weighted_instruction_count": 100, "generated_tokens": 20},
            {"method": "trained", "problem_id": "p1", "status": "sample_pass", "weighted_instruction_count": 80, "generated_tokens": 30},
            {"method": "base", "problem_id": "p2", "status": "compile_error", "generated_tokens": 50},
            {"method": "trained", "problem_id": "p2", "status": "sample_pass", "weighted_instruction_count": 1000, "generated_tokens": 100}]
        result = summarize(rows, ["p1", "p2"])
        self.assertEqual(result["per_method"]["base"]["pass_percent_of_selected"], 50)
        self.assertEqual(result["per_method"]["trained"]["pass_percent_of_selected"], 100)
        self.assertEqual(result["common_passing_ids"], ["p1"])
        self.assertEqual(result["mean_paired_instruction_reduction_percent"], 20)
        self.assertEqual(result["per_method"]["base"]["generated_tokens"], 70)

    def test_empty_common_cohort_not_zero_improvement(self):
        rows = [{"method": "base", "problem_id": "p1", "status": "compile_error", "generated_tokens": 10},
                {"method": "trained", "problem_id": "p1", "status": "sample_pass", "weighted_instruction_count": 10, "generated_tokens": 20}]
        result = summarize(rows, ["p1"])
        self.assertEqual(result["common_passing_count"], 0)
        self.assertIsNone(result["mean_paired_instruction_reduction_percent"])
        self.assertIsNone(result["median_paired_instruction_reduction_percent"])


if __name__ == "__main__":
    unittest.main()
