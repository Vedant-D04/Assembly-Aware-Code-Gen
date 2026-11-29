import unittest

from inspect_grpo_validation import analyse


class InspectorTests(unittest.TestCase):
    def test_lost_new_and_mixed_instruction_changes(self):
        def row(method, pid, status, score=10):
            return {"method": method, "problem_id": pid, "status": status,
                    "weighted_instruction_count": score, "generated_tokens": 20}
        results = [row("base", "p1", "sample_pass", 100), row("trained", "p1", "sample_pass", 80),
                   row("base", "p2", "sample_pass"), row("trained", "p2", "sample_fail"),
                   row("base", "p3", "compile_error"), row("trained", "p3", "sample_pass"),
                   row("base", "p4", "sample_pass", 100), row("trained", "p4", "sample_pass", 120)]
        actual = analyse({"results": results, "selected_validation_ids": ["p1", "p2", "p3", "p4"]})
        self.assertEqual(actual["lost"], ["p2"])
        self.assertEqual(actual["gained"], ["p3"])
        self.assertEqual(actual["fewer_instructions"], 1)
        self.assertEqual(actual["more_instructions"], 1)
        self.assertEqual(actual["mean_reduction_percent"], 0)
        self.assertEqual(actual["base_passes"], 3)
        self.assertEqual(actual["trained_passes"], 3)

    def test_incomplete_and_duplicate_records_rejected(self):
        row = {"method": "base", "problem_id": "p1", "status": "sample_fail"}
        with self.assertRaises(ValueError):
            analyse({"results": [row], "selected_validation_ids": ["p1"]})
        with self.assertRaises(ValueError):
            analyse({"results": [row, row], "selected_validation_ids": ["p1"]})


if __name__ == "__main__":
    unittest.main()
