"""Checks for the diagnostic protocol, without downloading a GPU model."""

import argparse
import contextlib
import io
import json
import subprocess
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

import grpo_diagnostic as diagnostic


class DiagnosticTests(unittest.TestCase):
    def test_paired_intervals_and_direction(self):
        pairs = [{"human": {"wall_ms": 4}, "candidate": {"wall_ms": 3}} for _ in range(25)]
        result = diagnostic.paired_stats(pairs, 42)
        self.assertEqual(result["candidate_over_human_time_ratio"], 0.75)
        self.assertEqual(result["paired_bootstrap_95_interval_ms"], [1, 1])
        for pair in pairs:
            pair["candidate"]["wall_ms"] = 5
        self.assertEqual(diagnostic.paired_stats(pairs, 42)["paired_bootstrap_95_interval_ms"], [-1, -1])

    def test_summary_distinguishes_failures_and_unscored_infrastructure(self):
        rows = [
            {"problem_id": "p1", "status": "sample_fail", "instruction_only_diagnostic_score": -1},
            {"problem_id": "p1", "status": "generation_oom"},
            {"problem_id": "p2", "status": "sample_pass", "instruction_only_diagnostic_score": 1.1,
             "timing": {"candidate_over_human_time_ratio": 1.02}}]
        result = diagnostic.eval_summary(rows, ["p1", "p2"], 8)
        self.assertEqual(result["remaining"], 5)
        self.assertEqual(result["sample_passing_candidates"], 1)
        self.assertEqual(result["problems_with_sample_pass"], 1)
        self.assertEqual(result["groups"][0]["distinct_instruction_only_scores"], 1)

    def test_resume_counts_all_outcomes(self):
        with tempfile.TemporaryDirectory() as temp:
            output = Path(temp)
            folder = diagnostic.candidate_dir(output, "p1", 0)
            folder.mkdir(parents=True)
            (folder / "generation.json").write_text(json.dumps({"status": "invalid_output", "generated_tokens": 17}))
            result = diagnostic.generation_summary(output, ["p1"], 4)
            self.assertEqual(result["remaining"], 3)
            self.assertEqual(result["generated_tokens"], 17)
            self.assertEqual(result["statuses"], {"invalid_output": 1})

    def test_compiler_errors_and_timeout_retained(self):
        with tempfile.TemporaryDirectory() as temp:
            work = Path(temp)
            with patch.object(diagnostic.subprocess, "run", return_value=subprocess.CompletedProcess([], 1, "", "bad C++")):
                binary, result = diagnostic.compile_source(work / "x.cpp", work, "candidate", {"default": 1})
            self.assertIsNone(binary)
            self.assertEqual(result["status"], "compile_error")
            self.assertEqual(result["compiler_error"], "bad C++")
            with patch.object(diagnostic.subprocess, "run", side_effect=subprocess.TimeoutExpired([], 60)):
                self.assertEqual(diagnostic.compile_source(work / "x.cpp", work, "candidate", {})[1]["status"], "compile_timeout")

    def test_configuration_records_fixed_revision_and_unresolved_reward(self):
        with tempfile.TemporaryDirectory() as temp:
            audit = Path(temp)
            for name in ["split_manifest.json", "human_references.csv", "original_sample_index.jsonl", "audit_metadata.json"]:
                (audit / name).write_text("fixture")
            args = argparse.Namespace(seed=42, candidates=4, max_new_tokens=4096)
            config = diagnostic.config_for(args, ["p1"], audit)
            self.assertEqual(config["revision"], diagnostic.REVISION)
            self.assertTrue(config["do_sample"])
            self.assertFalse(config["weights_updated"])
            self.assertIsNone(config["runtime_allowance"])
            self.assertIsNone(config["kl_beta"])

    def test_evaluator_roundtrip_and_resume_without_gpu(self):
        with tempfile.TemporaryDirectory() as temp:
            root = Path(temp).resolve()
            output = root / "out"
            output.mkdir()
            human = root / "Project_CodeNet/data/p1/C++/s1.cpp"
            human.parent.mkdir(parents=True)
            human.write_text("int main(){}")
            folder = diagnostic.candidate_dir(output, "p1", 0)
            folder.mkdir(parents=True)
            source = folder / "solution.cpp"
            source.write_text("int main(){return 0;}")
            diagnostic.save(folder / "generation.json", {"status": "generated", "generated_tokens": 10,
                            "input_tokens": 20, "seed": 42, "source_sha256": diagnostic.sha(source)})
            args = argparse.Namespace(candidates=1, warmups=1, repeats=3)
            meta = {"compiler": {"version": "g++ test", "target": "x86_64-test"},
                    "assembly": {"weights": {"default": 1, "multiply": 3, "divide": 10}}}
            index = {"p1": {"original_sample": {}}}
            humans = {"p1": {"submission_id": "s1", "weighted_instruction_count": "20"}}
            def compiler(command, **kwargs):
                return subprocess.CompletedProcess(command, 0, "g++ test\n" if command[-1] == "--version" else "x86_64-test\n", "")
            def compile_source(source, work, name, weights):
                return work / name, {"status": "compiled", "instruction_count": 20 if name == "human" else 10,
                                     "weighted_instruction_count": 20 if name == "human" else 10}
            def run(binary, *args):
                return {"status": "sample_pass", "wall_ms": 4 if binary.name == "human" else 3, "child_cpu_ms": 1}
            with patch.object(diagnostic.sys, "platform", "linux"), \
                 patch.object(diagnostic.os, "sched_getaffinity", return_value={0}, create=True), \
                 patch.object(diagnostic.os, "sched_setaffinity", create=True), \
                 patch.object(diagnostic.subprocess, "run", side_effect=compiler), \
                 patch.object(diagnostic, "compile_source", side_effect=compile_source), \
                 patch.object(diagnostic, "run_once", side_effect=run), contextlib.redirect_stdout(io.StringIO()):
                diagnostic.evaluate(args, root, output, index, humans, ["p1"], meta)
                before = (folder / "evaluation.json").read_bytes()
                diagnostic.evaluate(args, root, output, index, humans, ["p1"], meta)
                self.assertEqual((folder / "evaluation.json").read_bytes(), before)
            result = diagnostic.load(output / "evaluation_summary.json")
            self.assertEqual(result["sample_passing_candidates"], 1)
            self.assertEqual(result["remaining"], 0)
            self.assertEqual(len(diagnostic.load(folder / "measurements.json")), 3)
            self.assertGreater(result["results"][0]["instruction_only_diagnostic_score"], 1)


if __name__ == "__main__":
    unittest.main()
