"""Tests for explicit cross-platform benchmark provenance and fresh scoring."""

import copy
import contextlib
import io
import json
import subprocess
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

import benchmark_execution_time as benchmark
from benchmark_execution_time import FLAGS, summarize_measurements, validate_toolchain
from step1c_weighted_asm import score_assembly


class RebenchmarkTests(unittest.TestCase):
    def setUp(self):
        self.meta = {"compiler": "g++ Jackal", "target": "x86_64-linux-gnu", "flags": FLAGS.copy()}

    def test_original_compiler_guard(self):
        validate_toolchain(self.meta, "g++ Jackal", "x86_64-linux-gnu")
        with self.assertRaisesRegex(ValueError, "new-platform"):
            validate_toolchain(self.meta, "g++ NYU", "x86_64-linux-gnu")

    def test_explicit_new_platform(self):
        validate_toolchain(self.meta, "g++ NYU", "x86_64-linux-gnu", True)
        with self.assertRaisesRegex(ValueError, "x86_64"):
            validate_toolchain(self.meta, "g++ NYU", "aarch64-linux-gnu", True)
        changed = copy.deepcopy(self.meta)
        changed["flags"] = ["-O0"]
        with self.assertRaisesRegex(ValueError, "flags"):
            validate_toolchain(changed, "g++ NYU", "x86_64-linux-gnu", True)

    def test_shared_weighted_scoring(self):
        total, weighted, counts = score_assembly("main:\n addl %eax, %eax\n imull %eax, %eax\n idivl %ecx\n", {"default": 1, "multiply": 3, "divide": 10})
        self.assertEqual(total, 3)
        self.assertEqual(weighted, 14)
        self.assertEqual(counts["idivl"], 1)

    def test_fresh_timing_summary(self):
        measurements = [{"test_id": 0, "solution": name, "wall_ms": ms, "child_cpu_ms": ms / 2}
                        for name, ms in [("human", 2), ("human", 4), ("llm", 6), ("llm", 6)]]
        result = summarize_measurements(measurements, 1)
        self.assertEqual(result["llm_over_human_wall_ratio"], 2)
        self.assertEqual(result["human_wall_reduction_vs_llm_percent"], 50)

    def test_new_platform_native_only_workflow(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            baseline = root / "data/qwen14b_baseline"
            result_dir = baseline / "problems/p00001"
            result_dir.mkdir(parents=True)
            human = root / "Project_CodeNet/data/p00001/C++/s1.cpp"
            human.parent.mkdir(parents=True)
            human.write_text("human source")
            (result_dir / "solution.cpp").write_text("model source")
            (root / "native.in").write_text("1\n")
            (root / "native.out").write_text("2\n")
            index = root / "data/data_prep_index.jsonl"
            index.write_text(json.dumps({"problem_id": "p00001", "public_tests": [
                {"input_path": "native.in", "output_path": "native.out"}],
                "private_tests": [{"input_path": "missing_generated.in", "output_path": "missing_generated.out"}]}) + "\n")
            meta = {**self.meta, "index_sha256": benchmark.sha256(index),
                    "weights": {"default": 1, "multiply": 3, "divide": 10},
                    "base": "saved model", "precision": "4bit"}
            (baseline / "run_meta.json").write_text(json.dumps(meta))
            (result_dir / "result.json").write_text(json.dumps({"problem_id": "p00001", "status": "correct",
                "human_best_submission_id": "s1", "human_best_weighted_count": 999,
                "weighted_instruction_count": 888}))

            def compiler(command, **kwargs):
                if "--version" in command:
                    return subprocess.CompletedProcess(command, 0, "g++ NYU\n", "")
                if "-dumpmachine" in command:
                    return subprocess.CompletedProcess(command, 0, "x86_64-linux-gnu\n", "")
                destination = Path(command[command.index("-o") + 1])
                destination.write_text("main:\n addl %eax, %eax\n imull %eax, %eax\n idivl %ecx\n" if "-S" in command else "binary")
                return subprocess.CompletedProcess(command, 0, "", "")

            command = ["benchmark_execution_time.py", "--root", str(root), "--problem", "p00001",
                       "--new-platform", "--repeats", "3", "--warmups", "0", "--output", "data/nyu_test"]
            with patch.object(benchmark.sys, "argv", command), patch.object(benchmark.sys, "platform", "linux"), \
                    patch.object(benchmark.platform, "platform", return_value="Linux NYU test"), \
                    patch.object(benchmark.subprocess, "run", side_effect=compiler), \
                    patch.object(benchmark.os, "sched_getaffinity", return_value={0}, create=True), \
                    patch.object(benchmark.os, "sched_setaffinity", create=True), \
                    patch.object(benchmark, "run_once", return_value={"wall_ms": 2, "child_cpu_ms": 1}), \
                    contextlib.redirect_stdout(io.StringIO()):
                benchmark.main()
            summary = json.loads((root / "data/nyu_test/summary.json").read_text())
            self.assertEqual(summary["measurement_mode"], "new_platform_rerun")
            self.assertEqual(summary["human_weighted_count"], 14)
            self.assertEqual(summary["llm_weighted_count"], 14)
            self.assertEqual(summary["historical_jackal_counts"]["human"], 999)
            self.assertEqual(summary["compiler"], "g++ NYU")
            self.assertEqual(summary["historical_jackal_toolchain"]["compiler"], "g++ Jackal")
            self.assertEqual(summary["test_scope"], "original_native_only")
            self.assertEqual(len(summary["tests"]), 1)


if __name__ == "__main__":
    unittest.main()
