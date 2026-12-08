"""Tests for the GPU-free original-sample reproduction runner."""

import contextlib
import io
import json
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

import reproduce_nyu_sample as runner


def report(human=2, qwen=3, human_count=10, qwen_count=20):
    return {"test_scope": "original_native_only", "tests": [{}], "failures": [], "per_test": [{}],
            "human_weighted_count": human_count, "llm_weighted_count": qwen_count,
            "human_sum_of_test_median_wall_ms": human, "llm_sum_of_test_median_wall_ms": qwen,
            "llm_over_human_wall_ratio": qwen / human,
            "human_wall_reduction_vs_llm_percent": 100 * (qwen - human) / qwen}


class SampleTests(unittest.TestCase):
    def fixture(self, root):
        baseline = root / "data/qwen14b_baseline"
        rows = []
        for pid in ("p00001", "p00002"):
            folder = baseline / "problems" / pid
            folder.mkdir(parents=True)
            (folder / "result.json").write_text(json.dumps({"problem_id": pid, "status": "correct", "human_best_submission_id": "s1"}))
            (folder / "solution.cpp").write_text("int main(){}")
            human = root / "Project_CodeNet/data" / pid / "C++/s1.cpp"
            human.parent.mkdir(parents=True)
            human.write_text("int main(){}")
            (root / (pid + ".in")).write_text("1\n")
            (root / (pid + ".out")).write_text("2\n")
            rows.append({"problem_id": pid, "public_tests": [{"input_path": pid + ".in", "output_path": pid + ".out"}],
                         "private_tests": [{"input_path": "missing_generated.in", "output_path": "missing_generated.out"}]})
        (root / "data/data_prep_index.jsonl").write_text("".join(json.dumps(r) + "\n" for r in rows))
        (baseline / "run_meta.json").write_text("{}")
        return baseline

    def test_original_only_inputs_and_missing_detection(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            baseline = self.fixture(root)
            self.assertEqual(len(runner.eligible_pairs(root, baseline)), 2)
            (root / "p00001.out").unlink()
            with self.assertRaisesRegex(ValueError, "missing"):
                runner.eligible_pairs(root, baseline)

    def test_comparison_and_summary(self):
        row = runner.comparison("p00001", report(), Path("log"))
        self.assertEqual(row["instruction_reduction_vs_qwen_percent"], 50)
        second = runner.comparison("p00002", report(human=4, qwen=3, human_count=30), Path("log"))
        summary = runner.summarize([row, second, {"status": "benchmark_error"}], 4)
        self.assertEqual(summary["remaining"], 1)
        self.assertEqual(summary["both_passed_original_sample"], 2)
        self.assertEqual(summary["human_measured_better_both"], 1)
        self.assertEqual(summary["statuses"]["benchmark_error"], 1)

    def test_fastest_reference_selection_and_scope(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            baseline = self.fixture(root)
            human = root / "Project_CodeNet/data/p00001/C++/s2.cpp"
            human.write_text("int main(){return 0;}")
            pairs = runner.eligible_pairs(root, baseline, {"p00001": {"submission_id": "s2"}})
            self.assertEqual(len(pairs), 1)
            self.assertEqual(pairs[0]["human_submission_id"], "s2")
            self.assertEqual(pairs[0]["paths"]["human_source"], str(human.resolve()))
            summary = runner.summarize([], 1, "jackal_reference")
            self.assertEqual(summary["reference_scope"], "jackal_reference")
            human.unlink()
            with self.assertRaisesRegex(ValueError, "missing"):
                runner.eligible_pairs(root, baseline, {"p00001": {"submission_id": "s2"}})

    def test_failures_not_scored_as_passes(self):
        bad = report()
        bad["failures"] = [{"status": "wrong_answer"}]
        row = runner.comparison("p00001", bad, Path("log"))
        self.assertEqual(row["status"], "sample_validation_failed")
        self.assertNotIn("qwen_over_human_time_ratio", row)
        bad["test_scope"] = "all_available"
        with self.assertRaisesRegex(ValueError, "non-native"):
            runner.comparison("p00001", bad, Path("log"))

    def test_batch_dispatch_and_logs(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            self.fixture(root)
            calls = []

            def fake_run(command, **kwargs):
                if command == ["g++", "--version"]:
                    return subprocess.CompletedProcess(command, 0, "GCC test\n", "")
                calls.append(command)
                self.assertIn("--new-platform", command)
                self.assertNotIn("--all-tests", command)
                self.assertNotIn("--generated-valid", command)
                output = Path(command[command.index("--output") + 1])
                output.mkdir()
                (output / "summary.json").write_text(json.dumps(report()))
                return subprocess.CompletedProcess(command, 0)

            args = ["reproduce_nyu_sample.py", "--root", str(root), "--count", "2", "--output", "results"]
            with patch.object(sys, "argv", args), patch.object(sys, "platform", "linux"), \
                    patch.object(runner.platform, "platform", return_value="Linux test"), \
                    patch.object(runner.os, "sched_getaffinity", return_value={0}, create=True), \
                    patch.object(runner.subprocess, "run", side_effect=fake_run), \
                    contextlib.redirect_stdout(io.StringIO()):
                runner.main()
            self.assertEqual(len(calls), 2)
            summary = json.loads((root / "results/summary.json").read_text())
            self.assertEqual(summary["both_passed_original_sample"], 2)
            self.assertEqual(summary["remaining"], 0)
            self.assertEqual(len(list((root / "results/logs").glob("*.log"))), 2)
            self.assertTrue((root / "results/run_meta.json").is_file())


if __name__ == "__main__":
    unittest.main()
