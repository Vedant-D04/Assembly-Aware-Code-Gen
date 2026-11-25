import argparse
import contextlib
import csv
import hashlib
import json
import tempfile
import unittest
from pathlib import Path
from types import SimpleNamespace
from unittest.mock import patch

import step4_qwen15b_runtime as runtime


def write_json(path, value):
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(json.dumps(value))


def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def result(pid, status="correct"):
    return {
        "problem_id": pid, "status": status, "tests_passed": 1 if status == "correct" else 0,
        "tests_total": 1, "human_best_submission_id": "s123",
        "human_best_weighted_count": 40.0, "weighted_instruction_count": 50.0,
    }


class RuntimeIntegrationTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)
        self.standard_dir = self.root / "standard"
        self.iterative_dir = self.root / "iterative"
        self.ids = ["p00001", "p00002", "p00003"]
        audit = self.root / "data/dataset_audit_nyu"
        write_json(audit / "split_manifest.json", {"validation": {"problems": self.ids}})
        audit_metadata = {"compiler": {"version": "gcc version", "target": "target",
                                      "flags": runtime.benchmark.FLAGS},
                          "assembly": {"weights": {"default": 1, "multiply": 3, "divide": 10}}}
        write_json(audit / "audit_metadata.json", audit_metadata)
        tests_hash = hashlib.sha256()
        index_rows, human_rows = [], []
        for pid in self.ids:
            sample = {"input_path": f"{pid}.in", "output_path": f"{pid}.out"}
            for path in sample.values():
                (self.root / path).write_text("1\n")
                tests_hash.update(path.encode())
                tests_hash.update(digest(self.root / path).encode())
            human = self.root / "Project_CodeNet/data" / pid / "C++/s123.cpp"
            human.parent.mkdir(parents=True)
            human.write_text("int main() {}\n")
            index_rows.append({"problem_id": pid, "split": "train", "problem_statement": "Example",
                               "original_sample": sample,
                               "public_tests": [{"input_path": "generated", "output_path": "generated"}],
                               "private_tests": [{"input_path": "private", "output_path": "private"}]})
            human_rows.append({"problem_id": pid, "submission_id": "s123", "status": "correct",
                               "tests_passed": "1", "tests_total": "1", "weighted_instruction_count": "40",
                               "source_hash": digest(human)})
        (audit / "original_sample_index.jsonl").write_text("".join(json.dumps(row) + "\n" for row in index_rows))
        with (audit / "human_references.csv").open("w", newline="") as handle:
            writer = csv.DictWriter(handle, fieldnames=list(human_rows[0]))
            writer.writeheader()
            writer.writerows(human_rows)
        _, _, _, _, self.problems, self.humans, self.eligible = runtime.prompting.load_audit_outputs(
            self.root, "validation"
        )
        self.meta = {
            "mode": "standard", "split": "validation", "selected_problem_ids": self.ids,
            "selected_count": len(self.ids), "split_manifest_sha256": digest(audit / "split_manifest.json"),
            "original_index_sha256": digest(audit / "original_sample_index.jsonl"),
            "human_references_sha256": digest(audit / "human_references.csv"),
            "audit_metadata_sha256": digest(audit / "audit_metadata.json"), "tests_sha256": tests_hash.hexdigest(),
            "compiler": "gcc version", "target": "target", "flags": runtime.benchmark.FLAGS,
            "weights": {"default": 1, "multiply": 3, "divide": 10},
        }
        write_json(self.standard_dir / "run_meta.json", self.meta)
        result_hashes, source_hashes = {}, {}
        for pid in self.ids:
            folder = self.standard_dir / "problems" / pid
            write_json(folder / "result.json", result(pid))
            (folder / "solution.cpp").write_text(f"// {pid}\nint main() {{}}\n")
            result_hashes[pid] = digest(folder / "result.json")
            source_hashes[pid] = digest(folder / "solution.cpp")
        self.iter_meta = dict(self.meta, baseline_metadata_sha256=digest(self.standard_dir / "run_meta.json"),
                              baseline_result_sha256=result_hashes, baseline_source_sha256=source_hashes)
        write_json(self.iterative_dir / "run_meta.json", self.iter_meta)
        for pid in self.ids:
            folder = self.iterative_dir / "problems" / pid / "final"
            folder.mkdir(parents=True)
            (folder / "solution.cpp").write_text(f"// final {pid}\nint main() {{}}\n")
            full = dict(result(pid), evaluation_scope="full")
            for key in ("problem_id", "human_best_submission_id", "human_best_weighted_count"):
                full.pop(key)
            write_json(folder / "result.json", full)
            write_json(folder / "final.json", {
                "problem_id": pid, "split": "validation", "selected_iteration": 1,
                "selected_source_path": f"problems/{pid}/final/solution.cpp",
                "selected_source_sha256": digest(folder / "solution.cpp"),
                "initial_original_sample_status": "correct", "best_original_sample_status": "correct",
                "initial_original_sample_weighted_instruction_count": 50,
                "best_original_sample_weighted_instruction_count": 50,
                "original_sample_instruction_reduction_percent": 0,
                "final_full_evaluation_status": "correct", "final_full_evaluation_tests_passed": 1,
                "final_full_evaluation_tests_total": 1, "final_full_evaluation_result_sha256": digest(folder / "result.json"),
                "human_reference_weighted_instruction_count": 40,
            })

    def load_standard(self):
        return runtime.load_saved_experiment(self.standard_dir, self.problems, self.humans, self.root, self.eligible)

    def load_iterative(self):
        return runtime.load_iterative_experiment(self.iterative_dir, self.load_standard(), self.problems, self.humans, self.root)

    @staticmethod
    def fake_compiler(command, **kwargs):
        if command[:2] == ["g++", "--version"]:
            return SimpleNamespace(stdout="gcc version\n", returncode=0)
        if command[:2] == ["g++", "-dumpmachine"]:
            return SimpleNamespace(stdout="target\n", returncode=0)
        return SimpleNamespace(stdout="", stderr="", returncode=0)

    def test_audited_loading_and_required_fingerprints(self):
        with patch.object(runtime.benchmark.subprocess, "run", side_effect=self.fake_compiler):
            problems, _, eligible, actual = runtime.benchmark.load_audited_dataset(self.root, self.meta)
            self.assertEqual(eligible, self.ids)
            self.assertEqual(problems[self.ids[0]]["public_tests"], [problems[self.ids[0]]["original_sample"]])
            self.assertEqual(problems[self.ids[0]]["private_tests"], [])
            self.assertEqual(actual["tests_sha256"], self.meta["tests_sha256"])
            for key in runtime.benchmark.AUDIT_FINGERPRINTS:
                for bad_value in (None, "0" * 64):
                    with self.subTest(key=key, bad_value=bad_value):
                        bad = dict(self.meta)
                        if bad_value is None:
                            del bad[key]
                        else:
                            bad[key] = bad_value
                        with self.assertRaisesRegex(ValueError, key):
                            runtime.benchmark.load_audited_dataset(self.root, bad)

    def test_nested_compiler_and_weights_are_required(self):
        with patch.object(runtime.benchmark.subprocess, "run", side_effect=self.fake_compiler):
            for key, value in (("compiler", "wrong"), ("target", "wrong"),
                               ("flags", []), ("weights", {"default": 1})):
                with self.subTest(key=key):
                    with self.assertRaises(ValueError):
                        runtime.benchmark.load_audited_dataset(self.root, dict(self.meta, **{key: value}))

    def test_human_reference_integrity(self):
        pid = self.ids[0]
        for field, value in (("submission_id", "s999"), ("weighted_instruction_count", "nan"),
                             ("weighted_instruction_count", "41"), ("tests_passed", "0"),
                             ("source_hash", "0" * 64)):
            with self.subTest(field=field):
                human = dict(self.humans[pid], **{field: value})
                with self.assertRaises(ValueError):
                    runtime.validate_reference(self.root, result(pid), human, pid)
        human_path = self.root / "Project_CodeNet/data" / pid / "C++/s123.cpp"
        human_path.write_text("changed")
        with self.assertRaisesRegex(ValueError, "source hash mismatch"):
            self.load_standard()

    def test_iterative_final_inconsistency_and_incomplete_artifacts(self):
        folder = self.iterative_dir / "problems" / self.ids[0] / "final"
        path = folder / "final.json"
        original = runtime.read_json(path)
        for field, value in (("best_original_sample_weighted_instruction_count", 49),
                             ("final_full_evaluation_tests_total", 2),
                             ("selected_source_path", "other.cpp"),
                             ("human_reference_weighted_instruction_count", float("nan"))):
            with self.subTest(field=field):
                write_json(path, dict(original, **{field: value}))
                with self.assertRaises(ValueError):
                    self.load_iterative()
        missing = dict(original)
        del missing["final_full_evaluation_status"]
        write_json(path, missing)
        with self.assertRaisesRegex(ValueError, "inconsistent"):
            self.load_iterative()
        path.unlink()
        with self.assertRaisesRegex(ValueError, "incomplete"):
            self.load_iterative()

    def test_iterative_baseline_and_adapter_tampering(self):
        experiment = self.load_iterative()
        adapter = self.root / "adapter"
        runtime.write_adapter(adapter, experiment)
        (adapter / "problems" / self.ids[0] / "solution.cpp").write_text("changed")
        with self.assertRaisesRegex(ValueError, "adapted artifacts changed"):
            runtime.verify_adapter(adapter, experiment)
        (self.standard_dir / "problems" / self.ids[0] / "solution.cpp").write_text("changed")
        with self.assertRaisesRegex(ValueError, "baseline source hash mismatch"):
            self.load_iterative()

    def test_iterative_selected_subset_and_baseline_result_hash(self):
        subset_meta = dict(self.iter_meta, selected_problem_ids=self.ids[:2], selected_count=2)
        write_json(self.iterative_dir / "run_meta.json", subset_meta)
        iterative = self.load_iterative()
        common, _, excluded = runtime.select_cohort(
            {"standard": self.load_standard(), "iterative": iterative}, None, 42
        )
        self.assertEqual(common, self.ids[:2])
        self.assertIn(self.ids[2], excluded)
        path = self.standard_dir / "problems" / self.ids[0] / "result.json"
        changed = runtime.read_json(path)
        changed["weighted_instruction_count"] = 51
        write_json(path, changed)
        with self.assertRaisesRegex(ValueError, "baseline result hash mismatch"):
            self.load_iterative()

    def benchmark_main(self, args):
        benchmark = runtime.benchmark
        with contextlib.ExitStack() as stack:
            stack.enter_context(patch.object(benchmark.sys, "argv", ["benchmark_execution_time.py", *args]))
            stack.enter_context(patch.object(benchmark.sys, "platform", "linux"))
            stack.enter_context(patch.object(benchmark.os, "sched_getaffinity", return_value={4}, create=True))
            stack.enter_context(patch.object(benchmark.os, "sched_setaffinity", create=True))
            stack.enter_context(patch.object(benchmark.platform, "platform", return_value="test"))
            stack.enter_context(patch.object(benchmark.subprocess, "run", side_effect=self.fake_compiler))
            stack.enter_context(patch.object(benchmark, "run_once", return_value={"wall_ms": 2.0, "child_cpu_ms": 1.0}))
            benchmark.main()

    def test_audited_benchmark_original_sample_and_rejected_options(self):
        output = self.root / "bench"
        args = ["--root", str(self.root), "--baseline", str(self.standard_dir),
                "--problem", self.ids[0], "--cpu", "4", "--repeats", "3", "--output", str(output)]
        self.benchmark_main(args)
        summary = runtime.read_json(output / "summary.json")
        self.assertEqual(len(summary["tests"]), 1)
        self.assertEqual(summary["tests"][0]["input_sha256"], digest(self.root / f"{self.ids[0]}.in"))
        self.assertEqual(summary["tests"][0]["output_sha256"], digest(self.root / f"{self.ids[0]}.out"))
        self.assertEqual(summary["human_source_sha256"], self.humans[self.ids[0]]["source_hash"])
        self.assertEqual(summary["llm_source_sha256"], digest(self.standard_dir / "problems" / self.ids[0] / "solution.cpp"))
        for option in ("--all-tests", "--generated-valid"):
            with self.subTest(option=option), self.assertRaises(SystemExit):
                self.benchmark_main(args + [option])
        with self.assertRaisesRegex(ValueError, "not selected"):
            self.benchmark_main(["--root", str(self.root), "--baseline", str(self.standard_dir),
                                 "--problem", "p99999"])

    def test_historical_benchmark_preserves_index_and_all_tests(self):
        pid = self.ids[0]
        index = self.root / "data/data_prep_index.jsonl"
        extra_input, extra_output = self.root / "extra.in", self.root / "extra.out"
        extra_input.write_text("2\n")
        extra_output.write_text("2\n")
        row = dict(self.problems[pid], private_tests=[{"input_path": "extra.in", "output_path": "extra.out"}])
        index.write_text(json.dumps(row) + "\n")
        historical = self.root / "historical"
        write_json(historical / "run_meta.json", {"index_sha256": digest(index),
                   "compiler": "gcc version", "target": "target", "flags": runtime.benchmark.FLAGS})
        folder = historical / "problems" / pid
        write_json(folder / "result.json", result(pid))
        (folder / "solution.cpp").write_text("int main() {}\n")
        output = self.root / "historical-out"
        args = ["--root", str(self.root), "--baseline", str(historical), "--problem", pid,
                "--cpu", "4", "--repeats", "3", "--output", str(output), "--all-tests"]
        self.benchmark_main(args)
        summary = runtime.read_json(output / "summary.json")
        self.assertEqual(summary["test_scope"], "all_available")
        self.assertEqual(len(summary["tests"]), 2)
        index.write_text(index.read_text() + "\n")
        with self.assertRaises(SystemExit):
            self.benchmark_main(args)

    def test_historical_generated_valid_mode(self):
        import valid_benchmark_inputs

        pid = "p02089"
        index = self.root / "data/data_prep_index.jsonl"
        row = dict(self.problems[self.ids[0]], problem_id=pid)
        index.write_text(json.dumps(row) + "\n")
        historical = self.root / "historical"
        write_json(historical / "run_meta.json", {"index_sha256": digest(index),
                   "compiler": "gcc version", "target": "target", "flags": runtime.benchmark.FLAGS})
        folder = historical / "problems" / pid
        write_json(folder / "result.json", result(pid))
        (folder / "solution.cpp").write_text("int main() {}\n")
        human = self.root / "Project_CodeNet/data" / pid / "C++/s123.cpp"
        human.parent.mkdir(parents=True)
        human.write_text("int main() {}\n")
        output = self.root / "generated-out"
        generated = [{"input_path": f"{self.ids[1]}.in", "output_path": f"{self.ids[1]}.out"}]
        with patch.object(valid_benchmark_inputs, "generate_cases", return_value=generated) as generate:
            self.benchmark_main(["--root", str(self.root), "--baseline", str(historical),
                                 "--problem", pid, "--cpu", "4", "--repeats", "3",
                                 "--output", str(output), "--generated-valid"])
        generate.assert_called_once()
        summary = runtime.read_json(output / "summary.json")
        self.assertEqual(summary["test_scope"], "native_plus_valid_generated")
        self.assertEqual(len(summary["tests"]), 2)

    def test_iterative_adapter_preserves_provenance_and_reference(self):
        experiment = self.load_iterative()
        adapter = self.root / "adapter"
        runtime.write_adapter(adapter, experiment)
        runtime.verify_adapter(adapter, experiment)
        folder = adapter / "problems" / self.ids[0]
        adapted = runtime.read_json(folder / "result.json")
        provenance = runtime.read_json(folder / "provenance.json")
        self.assertEqual(adapted["human_best_submission_id"], "s123")
        self.assertEqual(adapted["weighted_instruction_count"], 50)
        self.assertEqual(provenance["final_source_sha256"], digest(folder / "solution.cpp"))
        self.assertEqual(runtime.read_json(adapter / "run_meta.json"), self.iter_meta)

    def test_incorrect_final_excluded_even_if_public_selection_was_accepted(self):
        folder = self.iterative_dir / "problems" / self.ids[1] / "final"
        full = runtime.read_json(folder / "result.json")
        full.update(status="incorrect", tests_passed=0)
        write_json(folder / "result.json", full)
        metrics = runtime.read_json(folder / "final.json")
        metrics.update(final_full_evaluation_status="incorrect", final_full_evaluation_tests_passed=0,
                       final_full_evaluation_result_sha256=digest(folder / "result.json"))
        write_json(folder / "final.json", metrics)
        experiment = self.load_iterative()
        self.assertFalse(experiment["entries"][self.ids[1]]["eligible"])
        adapter = self.root / "adapter"
        runtime.write_adapter(adapter, experiment)
        self.assertFalse((adapter / "problems" / self.ids[1]).exists())

    def test_corrupted_final_source_and_result_are_rejected(self):
        folder = self.iterative_dir / "problems" / self.ids[0] / "final"
        source = folder / "solution.cpp"
        original = source.read_text()
        source.write_text("changed")
        with self.assertRaisesRegex(ValueError, "corrupted"):
            self.load_iterative()
        source.write_text(original)
        (folder / "result.json").write_text("{}")
        with self.assertRaisesRegex(ValueError, "hash mismatch"):
            self.load_iterative()

    def test_common_selection_and_deterministic_sampling(self):
        standard = self.load_standard()
        second = self.load_iterative()
        second["entries"][self.ids[0]] = {"eligible": False, "reason": "incorrect"}
        experiments = {"standard": standard, "iterative": second}
        common, selected, excluded = runtime.select_cohort(experiments, 1, 7)
        self.assertEqual(common, self.ids[1:])
        self.assertEqual(excluded[self.ids[0]], {"iterative": "incorrect"})
        self.assertEqual(selected, runtime.select_cohort(experiments, 1, 7)[1])
        with self.assertRaisesRegex(ValueError, "Sample size"):
            runtime.select_cohort(experiments, 3, 7)

    def test_benchmark_command_is_explicit_and_native_only(self):
        command = runtime.benchmark_command(self.root, self.standard_dir, "p00001",
                                            self.root / "out", 3, 4, 9, 17)
        self.assertEqual(command[command.index("--problem") + 1], "p00001")
        self.assertEqual(command[command.index("--cpu") + 1], "3")
        self.assertEqual(command[command.index("--warmups") + 1], "4")
        self.assertEqual(command[command.index("--repeats") + 1], "9")
        self.assertEqual(command[command.index("--seed") + 1], "17")
        self.assertNotIn("--all-tests", command)
        self.assertNotIn("--generated-valid", command)

    @patch("step4_qwen15b_runtime.subprocess.run")
    def test_failed_benchmark_is_logged_and_reported(self, run):
        run.return_value = SimpleNamespace(returncode=1, stdout="partial", stderr="compile failed")
        destination = self.root / "attempt_0001"
        measured = runtime.run_benchmark(["fake"], destination, {})
        self.assertEqual(measured["status"], "failed")
        self.assertIn("compile failed", measured["failure_reason"])
        self.assertIn("partial", (self.root / "attempt_0001.log").read_text())
        config = {"selected_problem_ids": ["p00001"], "methods": ["standard"]}
        row = dict(measured, problem_id="p00001", method="standard")
        runtime.save_reports(self.root, config, [row])
        report = runtime.read_json(self.root / "report.json")
        self.assertEqual(report["common_successful_count"], 0)
        with (self.root / "report.csv").open(newline="") as handle:
            csv_row = next(csv.DictReader(handle))
        self.assertEqual(csv_row["status"], "failed")
        self.assertIn("compile failed", csv_row["failure_reason"])

    def test_resume_rejects_changed_configuration(self):
        output = self.root / "output"
        output.mkdir()
        write_json(output / "config.json", {"seed": 42, "input_hash": "abc"})
        runtime.check_resume(output, {"seed": 42, "input_hash": "abc"}, True)
        with self.assertRaisesRegex(ValueError, "fingerprints changed"):
            runtime.check_resume(output, {"seed": 43, "input_hash": "abc"}, True)
        with self.assertRaisesRegex(ValueError, "already exists"):
            runtime.check_resume(output, {"seed": 42, "input_hash": "abc"}, False)

    def test_aggregate_uses_only_common_successful_problems(self):
        config = {"selected_problem_ids": ["p00001", "p00002"], "methods": ["standard", "iterative"]}
        rows = [
            {"problem_id": "p00001", "method": "standard", "status": "success",
             "median_wall_ms": 4, "median_cpu_ms": 2, "llm_over_human_wall_ratio": 2},
            {"problem_id": "p00001", "method": "iterative", "status": "success",
             "median_wall_ms": 3, "median_cpu_ms": 1, "llm_over_human_wall_ratio": 1.5},
            {"problem_id": "p00002", "method": "standard", "status": "success",
             "median_wall_ms": 100, "median_cpu_ms": 80, "llm_over_human_wall_ratio": 10},
            {"problem_id": "p00002", "method": "iterative", "status": "failed",
             "failure_reason": "wrong answer"},
        ]
        runtime.save_reports(self.root, config, rows)
        report = runtime.read_json(self.root / "report.json")
        self.assertEqual(report["common_successful_problem_ids"], ["p00001"])
        self.assertEqual(report["aggregate_on_common_successful"]["standard"]["median_wall_ms"], 4)
        self.assertEqual(report["aggregate_on_common_successful"]["iterative"]["median_wall_ms"], 3)

    def test_successful_summary_and_raw_measurements_are_checked(self):
        destination = self.root / "attempt_0001"
        destination.mkdir()
        expected = {
            "problem_id": "p00001", "cpu": 1, "warmups": 3, "repeats": 3, "seed": 42,
            "human_best_submission_id": "s123", "human_weighted_count": 40,
            "weighted_instruction_count": 50, "human_source_sha256": "human",
            "source_sha256": "source", "compiler": "gcc", "target": "target",
            "flags": runtime.benchmark.FLAGS, "input_sha256": "input", "output_sha256": "output",
        }
        timing = {
            "test_id": 0, "llm_median_wall_ms": 4.0, "llm_median_child_cpu_ms": 2.0,
            "llm_mad_wall_ms": 0.1, "llm_mad_child_cpu_ms": 0.2,
            "human_median_wall_ms": 3.0, "human_median_child_cpu_ms": 1.0,
            "human_mad_wall_ms": 0.1, "human_mad_child_cpu_ms": 0.2,
            "llm_over_human_wall_ratio": 4 / 3, "llm_over_human_child_cpu_ratio": 2.0,
        }
        summary = {
            "problem_id": "p00001", "cpu_affinity": 1, "warmups": 3, "repeats": 3, "seed": 42,
            "human_best_submission_id": "s123", "human_weighted_count": 40, "llm_weighted_count": 50,
            "human_source_sha256": "human", "llm_source_sha256": "source", "compiler": "gcc",
            "target": "target", "flags": runtime.benchmark.FLAGS, "test_scope": "original_native_only",
            "failures": [], "tests": [{"input_sha256": "input", "output_sha256": "output"}],
            "per_test": [timing],
        }
        write_json(destination / "summary.json", summary)
        with (destination / "measurements.csv").open("w", newline="") as handle:
            writer = csv.DictWriter(handle, fieldnames=["test_id", "repeat", "solution"])
            writer.writeheader()
            for repeat in range(1, 4):
                for name in ("human", "llm"):
                    writer.writerow({"test_id": 0, "repeat": repeat, "solution": name})
        with patch("step4_qwen15b_runtime.subprocess.run",
                   return_value=SimpleNamespace(returncode=0, stdout="", stderr="")):
            measured = runtime.run_benchmark(["fake"], destination, expected)
            self.assertEqual(measured["status"], "success")
            self.assertEqual(measured["median_wall_ms"], 4)
            summary["tests"][0]["input_sha256"] = "wrong"
            write_json(destination / "summary.json", summary)
            measured = runtime.run_benchmark(["fake"], destination, expected)
            self.assertEqual(measured["status"], "failed")
            self.assertIn("does not match", measured["failure_reason"])

    def test_batch_runs_sequentially_and_resume_skips_recorded_failures(self):
        assembly = self.root / "assembly"
        write_json(assembly / "run_meta.json", dict(self.meta, mode="assembly_aware"))
        for pid in self.ids:
            folder = assembly / "problems" / pid
            write_json(folder / "result.json", result(pid))
            (folder / "solution.cpp").write_text(f"// assembly {pid}\nint main() {{}}\n")
        (self.root / "benchmark_execution_time.py").write_text("# mocked benchmark\n")
        args = argparse.Namespace(
            root=self.root, standard_dir=self.standard_dir, assembly_aware_dir=assembly,
            iterative_dir=self.iterative_dir, extra_method=[], methods=["standard", "assembly_aware", "iterative"],
            output=self.root / "output", sample=2, seed=7, warmups=3, repeats=3,
            cpu=4, resume=False, dry_run=False,
        )
        commands = []

        def fake_run(command, **kwargs):
            if command[:2] == ["g++", "--version"]:
                return SimpleNamespace(stdout="gcc version\n")
            if command[:2] == ["g++", "-dumpmachine"]:
                return SimpleNamespace(stdout="target\n")
            commands.append(command)
            return SimpleNamespace(returncode=1, stdout="", stderr="mock failure")

        with patch.object(runtime.sys, "platform", "linux"), \
             patch.object(runtime.os, "sched_getaffinity", return_value={4}, create=True), \
             patch.object(runtime.platform, "platform", return_value="test-platform"), \
             patch.object(runtime.platform, "node", return_value="test-host"), \
             patch.object(runtime.subprocess, "run", side_effect=fake_run):
            args.dry_run = True
            assembly_meta = runtime.read_json(assembly / "run_meta.json")
            invalid_meta = dict(assembly_meta)
            del invalid_meta["tests_sha256"]
            write_json(assembly / "run_meta.json", invalid_meta)
            with self.assertRaisesRegex(ValueError, "tests_sha256"):
                runtime.run(args)
            self.assertFalse(args.output.exists())
            write_json(assembly / "run_meta.json", assembly_meta)
            runtime.run(args)
            self.assertFalse(args.output.exists())
            self.assertEqual(commands, [])
            args.dry_run = False
            runtime.run(args)
            report = runtime.read_json(args.output / "report.json")
            self.assertEqual(len(commands), 6)
            self.assertEqual([row["status"] for row in report["results"]], ["failed"] * 6)
            self.assertEqual(report["common_successful_count"], 0)
            self.assertTrue((args.output / "iterative_adapter" / "problems" / self.ids[0] / "provenance.json").exists())
            self.assertEqual(
                [cmd[cmd.index("--problem") + 1] for cmd in commands],
                [pid for pid in report["configuration"]["selected_problem_ids"] for _ in range(3)],
            )
            args.resume = True
            runtime.run(args)
            self.assertEqual(len(commands), 6)
            args.seed = 8
            with self.assertRaisesRegex(ValueError, "fingerprints changed"):
                runtime.run(args)


if __name__ == "__main__":
    unittest.main()
