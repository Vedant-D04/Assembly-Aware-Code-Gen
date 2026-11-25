import argparse
import csv
import hashlib
import importlib.util
import json
import os
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

import step5_qwen15b_analysis as analysis


def save(path, value):
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(json.dumps(value))


def prompting_result(pid, status="correct", score=100, generated=20, tests_total=2):
    result = {
        "problem_id": pid, "split": "eval", "status": status, "tests_total": tests_total,
        "tests_passed": tests_total if status == "correct" else 1,
        "human_best_submission_id": "s123", "human_best_weighted_count": 40.0,
        "input_tokens": 10, "generated_tokens": generated,
        "test_results": [{"status": "passed"} if i < tests_total - (0 if status == "correct" else 1)
                         else {"status": "wrong_answer"} for i in range(tests_total)],
    }
    if status == "correct":
        result["weighted_instruction_count"] = score
    return result


def create_audited_dataset(root, split="validation"):
    """Create audited dataset structure under data/dataset_audit_nyu/."""
    audit_dir = root / "data/dataset_audit_nyu"
    audit_dir.mkdir(parents=True, exist_ok=True)

    # Create split manifest with requested split
    split_manifest = {
        split: {"problems": ["p00001", "p00002", "p00003"]}
    }
    save(audit_dir / "split_manifest.json", split_manifest)

    # Create original sample index (JSONL, 1 per line, 1 original sample each)
    index_rows = []
    for pid in ["p00001", "p00002", "p00003"]:
        input_path = f"tests/{pid}/input.txt"
        output_path = f"tests/{pid}/output.txt"
        # Create the actual test files
        (root / input_path).parent.mkdir(parents=True, exist_ok=True)
        (root / input_path).write_text(f"input for {pid}\n")
        (root / output_path).write_text(f"output for {pid}\n")

        index_rows.append({
            "problem_id": pid,
            "split": split,
            "original_sample": {
                "input_path": input_path,
                "output_path": output_path,
            }
        })

    # Write as JSONL
    index_path = audit_dir / "original_sample_index.jsonl"
    index_path.write_text("\n".join(json.dumps(row) for row in index_rows) + "\n")

    # Create human references CSV
    human_csv = audit_dir / "human_references.csv"
    with human_csv.open("w", newline="") as f:
        writer = csv.DictWriter(f, fieldnames=["problem_id", "submission_id", "status",
                                                 "tests_passed", "tests_total",
                                                 "weighted_instruction_count", "source_hash"])
        writer.writeheader()
        for i, pid in enumerate(["p00001", "p00002", "p00003"]):
            # Generate valid SHA-256 hex format source hashes
            source_hash = hashlib.sha256(f"human_source_{pid}".encode()).hexdigest()
            writer.writerow({
                "problem_id": pid,
                "submission_id": "s123",
                "status": "correct",
                "tests_passed": 1,
                "tests_total": 1,
                "weighted_instruction_count": 40.0,
                "source_hash": source_hash,
            })

    # Create audit metadata
    audit_metadata = {
        "compiler": {
            "version": "g++ (GCC) 11.5.0 20240719 (Red Hat 11.5.0-14)",
            "target": "x86_64-redhat-linux",
            "flags": ["-std=c++17", "-O3", "-fno-asynchronous-unwind-tables"],
        },
        "weights": {"default": 1, "multiply": 3, "divide": 10},
    }
    save(audit_dir / "audit_metadata.json", audit_metadata)

    # Compute and return fingerprints
    fingerprints = {
        "split_manifest_sha256": analysis.baseline.digest(audit_dir / "split_manifest.json"),
        "original_index_sha256": analysis.baseline.digest(index_path),
        "human_references_sha256": analysis.baseline.digest(human_csv),
        "audit_metadata_sha256": analysis.baseline.digest(audit_dir / "audit_metadata.json"),
    }

    # Compute tests_sha256 (hash of test file paths and contents)
    test_hasher = hashlib.sha256()
    for row in index_rows:
        original = row.get("original_sample", {})
        for key in ("input_path", "output_path"):
            test_hasher.update(original[key].encode())
            test_hasher.update(analysis.baseline.digest(root / original[key]).encode())
    fingerprints["tests_sha256"] = test_hasher.hexdigest()

    return fingerprints


class AnalysisTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)
        self.standard = self.root / "standard"
        self.assembly = self.root / "assembly"
        self.iterative = self.root / "iterative"
        self.ids = ["p00001", "p00002", "p00003"]
        self.meta = {
            "mode": "standard", "split": "eval", "selected_problem_ids": self.ids, "selected_count": 3,
            "base": analysis.baseline.BASE, "base_sha": "base-sha",
            "precision": "bf16", "max_new_tokens": 4096, "do_sample": False,
            "index_sha256": "index", "tests_sha256": "tests", "human_summary_sha256": "human",
            "human_meta_sha256": "human-meta", "scorer_sha256": "scorer",
            "compiler": "gcc", "target": "target", "flags": ["-O3"],
            "weights": {"default": 1, "multiply": 3, "divide": 10},
        }
        save(self.standard / "run_meta.json", self.meta)
        save(self.assembly / "run_meta.json", dict(self.meta, mode="assembly_aware"))
        for pid in self.ids:
            folder = self.standard / "problems" / pid
            save(folder / "result.json", prompting_result(pid, "incorrect" if pid == "p00002" else "correct"))
            (folder / "solution.cpp").write_text(f"// {pid}\n")
        for pid, score in (("p00001", 80), ("p00002", 90)):
            folder = self.assembly / "problems" / pid
            save(folder / "result.json", prompting_result(pid, score=score))
            (folder / "solution.cpp").write_text(f"// assembly {pid}\n")
        result_hashes = {pid: analysis.baseline.digest(self.standard / "problems" / pid / "result.json") for pid in self.ids}
        source_hashes = {pid: analysis.baseline.digest(self.standard / "problems" / pid / "solution.cpp") for pid in self.ids}
        self.iter_meta = dict(self.meta, iterations=3,
                              baseline_metadata_sha256=analysis.baseline.digest(self.standard / "run_meta.json"),
                              baseline_result_sha256=result_hashes, baseline_source_sha256=source_hashes)
        save(self.iterative / "run_meta.json", self.iter_meta)
        for pid in self.ids:
            self.write_iterations(pid, final_status=("incorrect" if pid == "p00001" else
                                                    None if pid == "p00002" else "correct"))

    def write_iterations(self, pid, final_status, evaluation_scope="public"):
        """Write iteration records with optional evaluation_scope override."""
        original_dir = self.standard / "problems" / pid
        original = analysis.read_json(original_dir / "result.json")
        sources = [original_dir.joinpath("solution.cpp").read_text(), "// one\n", "// one\n", "// three\n"]
        rows = []
        for number in range(4 if final_status else 1):
            folder = self.iterative / "problems" / pid / f"iteration_{number}"
            folder.mkdir(parents=True)
            (folder / "solution.cpp").write_text(sources[number])
            row = {
                "problem_id": pid, "iteration": number, "evaluation_scope": evaluation_scope,
                "status": "correct", "weighted_instruction_count": [100, 80, 80, 60][number],
                "tests_total": 1, "tests_passed": 1,
                "accepted": number in (0, 1, 3), "source_sha256": analysis.baseline.digest(folder / "solution.cpp"),
                "input_tokens": [10, 8, 9, 7][number], "generated_tokens": [20, 10, 5, 3][number],
                "model_call": True, "duplicate_candidate": number == 2,
            }
            save(folder / "result.json", row)
            if number == 0:
                save(folder / "full_result.json", original)
            rows.append(row)
        if final_status is None:
            return
        folder = self.iterative / "problems" / pid / "final"
        folder.mkdir(parents=True)
        (folder / "solution.cpp").write_text(sources[3])
        full = {
            "status": final_status, "evaluation_scope": "full", "tests_total": 2,
            "tests_passed": 2 if final_status == "correct" else 1,
            "test_results": [{"status": "passed"}, {"status": "passed" if final_status == "correct" else "wrong_answer"}],
        }
        if final_status == "correct":
            full["weighted_instruction_count"] = 60
        save(folder / "result.json", full)
        save(folder / "final.json", {
            "problem_id": pid, "split": "eval", "selected_iteration": 3,
            "selected_source_sha256": analysis.baseline.digest(folder / "solution.cpp"),
            "final_full_status": final_status, "final_full_tests_passed": full["tests_passed"],
            "final_full_tests_total": 2, "final_full_result_sha256": analysis.baseline.digest(folder / "result.json"),
            "human_best_weighted_count": "40", "iterations_completed": 3,
            "accepted_improvements": 2, "total_model_calls": 4,
            "cumulative_input_tokens": 34, "cumulative_generated_tokens": 38, "skipped_prompt_tokens": 0,
        })

    def experiments(self):
        standard = analysis.load_prompting("standard", self.standard, self.meta)
        assembly = analysis.load_prompting("assembly_aware", self.assembly, dict(self.meta, mode="assembly_aware"))
        iterative = analysis.load_iterative(self.iterative, self.iter_meta, standard)
        return {"standard": standard, "assembly_aware": assembly, "iterative": iterative}

    def args(self):
        return argparse.Namespace(root=self.root, standard_dir=self.standard, assembly_aware_dir=self.assembly,
                                  iterative_dir=self.iterative, grpo_dir=None, runtime_report=None,
                                  output=self.root / "report", no_plots=True)

    def test_common_correct_cohort_excludes_incorrect_and_incomplete(self):
        experiments = self.experiments()
        common, excluded = analysis.common_cohort(experiments)
        self.assertEqual(common, [])
        self.assertEqual(excluded["p00001"]["iterative"], "incorrect")
        self.assertEqual(excluded["p00002"]["iterative"], "incomplete")
        self.assertEqual(excluded["p00003"]["assembly_aware"], "incomplete")
        all_stats = analysis.assembly_stats(experiments, common)
        self.assertEqual(all_stats["assembly_aware"]["pairwise_vs_standard"]["problem_ids"], ["p00001"])
        self.assertEqual(all_stats["assembly_aware"]["pairwise_vs_standard"]["median_reduction_percent"], 20)
        common, _ = analysis.common_cohort({k: experiments[k] for k in ("standard", "assembly_aware")})
        self.assertEqual(common, ["p00001"])
        stats = analysis.assembly_stats({k: experiments[k] for k in ("standard", "assembly_aware")}, common)
        self.assertEqual(stats["assembly_aware"]["median_paired_reduction_vs_standard_percent"], 20)
        self.assertEqual(stats["assembly_aware"]["improved_percent"], 100)
        self.assertEqual(stats["assembly_aware"]["cohort_size"], 1)
        experiments["assembly_aware"]["records"]["p00001"]["tokens"]["generated_tokens"] = 25
        costs = analysis.token_stats({k: experiments[k] for k in ("standard", "assembly_aware")}, common)
        self.assertEqual(costs["assembly_aware"]["mean_additional_generated_tokens_vs_standard"], 5)
        self.assertEqual(costs["assembly_aware"]["median_reduction_percentage_points_per_extra_generated_token"], 4)

    def test_token_aggregation_counts_rejections_and_skipped_calls(self):
        experiment = self.experiments()["iterative"]
        tokens = experiment["records"]["p00003"]["tokens"]
        self.assertEqual(tokens, {"input_tokens": 34, "generated_tokens": 38,
                                  "model_calls": 4, "skipped_prompt_tokens": 0})
        skipped = analysis.token_usage({"input_tokens": 42, "generated_tokens": 0, "model_call": False}, True)
        self.assertEqual(skipped["skipped_prompt_tokens"], 42)
        self.assertEqual(skipped["model_calls"], 0)
        with self.assertRaises(ValueError):
            analysis.token_usage({"input_tokens": 42, "generated_tokens": 2, "model_call": False}, True)

    def test_ablation_reconstructs_budget_and_public_full_separation(self):
        experiment = self.experiments()["iterative"]
        budgets = experiment["budgets"]["p00001"]
        self.assertEqual([x["public_weighted_instruction_count"] for x in budgets], [100, 80, 80, 60])
        self.assertEqual([x["generated_tokens"] for x in budgets], [20, 30, 35, 38])
        self.assertEqual([x["marginal_instruction_reduction"] for x in budgets], [None, 20, 0, 20])
        self.assertEqual(budgets[2]["duplicate_candidates"], 1)
        self.assertEqual(budgets[3]["accepted_improvements"], 2)
        self.assertTrue(budgets[3]["public_correct"])
        self.assertEqual(experiment["records"]["p00001"]["status"], "incorrect")
        self.assertNotIn("p00002", experiment["records"])
        self.assertEqual(len(experiment["budgets"]["p00002"]), 1)

    def test_correctness_and_cost_coverage(self):
        experiments = self.experiments()
        stats = analysis.correctness_stats(experiments["standard"])
        self.assertEqual((stats["selected"], stats["completed"], stats["correct"]), (3, 3, 2))
        self.assertEqual(stats["incorrect_outputs"], 1)
        stats = analysis.correctness_stats(experiments["assembly_aware"])
        self.assertEqual((stats["selected"], stats["completed"], stats["pending"]), (3, 2, 1))
        tokens = analysis.token_stats(experiments, [])
        self.assertEqual(tokens["iterative"]["total_generated_tokens"], 76)
        self.assertEqual(tokens["iterative"]["observed_including_incomplete"]["total_generated_tokens"], 96)
        self.assertEqual(tokens["iterative"]["observed_including_incomplete"]["problems"], 3)
        self.assertIsNone(tokens["iterative"]["median_additional_generated_tokens_vs_standard"])

    def test_metadata_mismatch_and_grpo_checkpoint_identity(self):
        analysis.validate_metadata("assembly_aware", dict(self.meta, mode="assembly_aware"), self.meta)
        with self.assertRaisesRegex(ValueError, "tests_sha256"):
            analysis.validate_metadata("assembly_aware", dict(self.meta, mode="assembly_aware", tests_sha256="changed"), self.meta)
        with self.assertRaisesRegex(ValueError, "inference metadata mismatch"):
            analysis.validate_metadata("assembly_aware", dict(self.meta, mode="assembly_aware", precision="fp16"), self.meta)
        grpo = dict(self.meta, mode="grpo", base="trained/checkpoint", base_sha="new",
                    parent_base=self.meta["base"], parent_base_sha=self.meta["base_sha"])
        analysis.validate_metadata("grpo", grpo, self.meta)
        grpo["parent_base_sha"] = "wrong"
        with self.assertRaisesRegex(ValueError, "parent model"):
            analysis.validate_metadata("grpo", grpo, self.meta)

    def test_available_dataset_and_test_hashes_are_verified(self):
        data = self.root / "data"
        data.mkdir()
        tests = [{"input_path": "p.in", "output_path": "p.out"}]
        for path, content in (("p.in", "3\n"), ("p.out", "9\n")):
            (self.root / path).write_text(content)
        row = {"problem_id": "p00001", "split": "eval", "public_tests": tests, "private_tests": []}
        index = data / "data_prep_index.jsonl"
        index.write_text(json.dumps(row) + "\n")
        hasher = hashlib.sha256()
        for key in ("input_path", "output_path"):
            hasher.update(tests[0][key].encode())
            hasher.update(analysis.baseline.digest(self.root / tests[0][key]).encode())
        meta = dict(self.meta, index_sha256=analysis.baseline.digest(index), tests_sha256=hasher.hexdigest())
        self.assertEqual(analysis.verify_dataset(self.root, meta)["tests_sha256"], "verified")
        (self.root / "p.in").write_text("4\n")
        with self.assertRaisesRegex(ValueError, "test contents hash mismatch"):
            analysis.verify_dataset(self.root, meta)

    def test_missing_optional_runtime_and_grpo_and_report_files(self):
        args = self.args()
        analysis.run(args)
        report = analysis.read_json(args.output / "analysis.json")
        self.assertFalse(report["runtime"]["available"])
        self.assertNotIn("grpo", report["correctness"])
        self.assertEqual(report["dataset_verification"]["tests_sha256"], "not available; metadata only")
        self.assertTrue((args.output / "per_problem.csv").exists())
        self.assertTrue((args.output / "iteration_budgets.csv").exists())
        self.assertIn("public tests only", (args.output / "SUMMARY.md").read_text())

    def test_absent_experiments_and_incomplete_final_are_reported(self):
        args = self.args()
        args.assembly_aware_dir = self.root / "absent"
        incomplete = self.iterative / "problems" / "p00002" / "final" / "result.json"
        save(incomplete, {"status": "correct"})
        analysis.run(args)
        report = analysis.read_json(args.output / "analysis.json")
        self.assertIn("assembly_aware", report["unavailable"])
        self.assertEqual(report["correctness"]["iterative"]["pending"], 1)

    def test_corrupted_final_and_invalid_acceptance_fail(self):
        path = self.iterative / "problems" / "p00001" / "final" / "solution.cpp"
        path.write_text("changed")
        with self.assertRaisesRegex(ValueError, "corrupted"):
            self.experiments()

    def test_inconsistent_iteration_acceptance_is_rejected(self):
        path = self.iterative / "problems" / "p00003" / "iteration_2" / "result.json"
        result = analysis.read_json(path)
        result["accepted"] = True
        save(path, result)
        with self.assertRaisesRegex(ValueError, "inconsistent acceptance"):
            self.experiments()

    def test_grpo_saved_format_is_loaded_without_model_inference(self):
        directory = self.root / "grpo"
        meta = dict(self.meta, mode="grpo", base="trained/checkpoint", base_sha="new",
                    parent_base=self.meta["base"], parent_base_sha=self.meta["base_sha"])
        save(directory / "run_meta.json", meta)
        folder = directory / "problems" / "p00001"
        save(folder / "result.json", dict(prompting_result("p00001", score=75), model_call=True))
        (folder / "solution.cpp").write_text("// trained\n")
        args = self.args()
        args.grpo_dir = directory
        analysis.run(args)
        report = analysis.read_json(args.output / "analysis.json")
        self.assertEqual(report["correctness"]["grpo"]["correct"], 1)
        self.assertEqual(report["correctness"]["grpo"]["pending"], 2)

    def test_runtime_report_provenance_and_unpaired_association(self):
        experiments = self.experiments()
        meta = {key: self.meta[key] for key in analysis.runtime.METADATA_KEYS}
        native = {"input_sha256": "input", "output_sha256": "output", "human_source_sha256": "human"}
        config = {"metadata": meta, "selected_problem_ids": ["p00001"],
                  "methods": ["standard", "assembly_aware"], "cpu": 2, "warmups": 3,
                  "repeats": 25, "seed": 42, "native": {"p00001": native}, "excluded": {}}
        rows = []
        for name, wall in (("standard", 10), ("assembly_aware", 8)):
            record = experiments[name]["records"]["p00001"]
            rows.append({
                "problem_id": "p00001", "method": name, "status": "success",
                "source_sha256": record["source_sha256"], "weighted_instruction_count": record["result"]["weighted_instruction_count"],
                "human_best_submission_id": "s123", "human_weighted_count": 40,
                "test_scope": "original_native_only", "cpu": 2, "warmups": 3, "repeats": 25, "seed": 42,
                **native, "compiler": "gcc", "target": "target", "flags": ["-O3"],
                "median_wall_ms": wall, "median_cpu_ms": wall / 2,
                "llm_over_human_wall_ratio": 1.0, "llm_over_human_cpu_ratio": 1.0,
                "benchmark_dir": str(self.root / "unavailable_raw" / name),
                "summary_sha256": "summary", "measurements_sha256": "measurements",
            })
        path = self.root / "runtime.json"
        save(path, {"configuration": config, "results": rows})
        measured = analysis.analyze_runtime(path, experiments, self.meta)
        self.assertEqual(measured["common_successful_count"], 0)
        association = measured["associations"]["assembly_aware"]
        self.assertEqual(association["count"], 1)
        self.assertEqual(association["points"][0]["static_reduction_percent"], 20)
        self.assertEqual(association["points"][0]["wall_time_reduction_percent"], 20)
        self.assertIsNone(association["pearson_r"])
        self.assertEqual(measured["raw_artifact_verification"]["not_fully_available"], 2)
        self.assertIn("not directly paired", measured["note"])
        rows[1]["input_sha256"] = "wrong"
        save(path, {"configuration": config, "results": rows})
        with self.assertRaisesRegex(ValueError, "provenance mismatch"):
            analysis.analyze_runtime(path, experiments, self.meta)

    @unittest.skipUnless(importlib.util.find_spec("matplotlib"), "matplotlib is not installed")
    def test_all_seven_plots_are_generated_when_data_is_available(self):
        data = {
            "correctness": {"standard": {"correctness_percent_of_completed": 50, "correctness_scope": "full_suite"}},
            "assembly": {"standard": {"median_paired_reduction_vs_standard_percent": 0}},
            "tokens": {"standard": {"median_generated_tokens": 10}},
            "runtime": {
                "per_method": {"standard": {"common_cohort_median_wall_ms": 3}},
                "associations": {"assembly_aware": {"points": [
                    {"static_reduction_percent": 20, "wall_time_reduction_percent": 10}]}},
            },
            "ablation": {"common_median_public_scores": [100, 90, 80, 70],
                         "common_median_generated_tokens": [10, 20, 30, 40]},
        }
        with patch.dict(os.environ, {"MPLCONFIGDIR": str(self.root / "mpl")}):
            plots, skipped = analysis.create_plots(self.root, data)
        self.assertEqual(len(plots), 7)
        self.assertFalse(skipped)
        self.assertTrue(all((self.root / name).is_file() for name in plots))

    def test_audited_metadata_validation_accepts_strict_fingerprints(self):
        """Audited experiments require all 5 fingerprint keys; rejects missing or invalid."""
        fingerprints = create_audited_dataset(self.root, split="eval")

        # Valid audited metadata - replace old legacy keys with audited keys
        # Keep scorer_sha256 as it's required for audited experiments
        audited_meta = {k: v for k, v in self.meta.items()
                       if k not in ("index_sha256", "human_summary_sha256", "human_meta_sha256")}
        audited_meta["mode"] = "standard"
        audited_meta.update(fingerprints)

        # This should validate without error
        analysis.validate_metadata("audited_standard", audited_meta)

        # Missing fingerprint should fail
        bad = dict(audited_meta)
        bad.pop("split_manifest_sha256")
        with self.assertRaisesRegex(ValueError, "missing metadata"):
            analysis.validate_metadata("bad", bad)

        # Mismatched fingerprint should fail
        bad = dict(audited_meta)
        bad["original_index_sha256"] = "0" * 64
        with self.assertRaisesRegex(ValueError, "mismatch"):
            analysis.validate_metadata("bad", bad, audited_meta)

        # Invalid format should fail
        bad = dict(audited_meta)
        bad["audit_metadata_sha256"] = "not_hex"
        with self.assertRaisesRegex(ValueError, "invalid fingerprint format"):
            analysis.validate_metadata("bad", bad)

        # Missing scorer_sha256 should fail (required for audited)
        bad = dict(audited_meta)
        bad.pop("scorer_sha256")
        with self.assertRaisesRegex(ValueError, "missing metadata"):
            analysis.validate_metadata("bad", bad)

    def test_audited_dataset_loading_validates_fingerprints(self):
        """load_audited_dataset validates all fingerprints match expected files."""
        fingerprints = create_audited_dataset(self.root, split="eval")
        audited_meta = dict(self.meta, mode="standard", **fingerprints)
        # Remove only the old historical keys, NOT the audited keys
        for key in ("index_sha256", "human_summary_sha256", "human_meta_sha256"):
            audited_meta.pop(key, None)

        # Valid load should work (but skip compiler validation which calls subprocess)
        # Mock validate_dataset to return the correct tests_sha256
        with patch("step2_qwen15b_prompting.validate_dataset", return_value=fingerprints["tests_sha256"]):
            problems, humans, eligible, audit_meta = analysis.load_audited_dataset(self.root, audited_meta)
        self.assertEqual(set(eligible), {"p00001", "p00002", "p00003"})
        self.assertEqual(len(problems), 3)
        self.assertEqual(len(humans), 3)

        # Mismatched fingerprint should fail
        bad_meta = dict(audited_meta)
        bad_meta["split_manifest_sha256"] = "0" * 64
        with self.assertRaisesRegex(ValueError, "mismatch"):
            with patch("step2_qwen15b_prompting.validate_dataset", return_value=fingerprints["tests_sha256"]):
                analysis.load_audited_dataset(self.root, bad_meta)

    def test_audited_experiments_validate_original_sample_only(self):
        """Audited validation enforces exactly 1 test per problem."""
        fingerprints = create_audited_dataset(self.root, split="eval")
        # Create audited meta by merging fingerprints with base meta,
        # but remove old historical keys that are incompatible with audited protocol
        audited_meta = {k: v for k, v in self.meta.items()
                       if k not in ("index_sha256", "tests_sha256", "human_summary_sha256", "human_meta_sha256")}
        audited_meta.update(fingerprints)

        # Create standard experiment with original samples (1 test each)
        standard_dir = self.root / "audited_standard"
        save(standard_dir / "run_meta.json", audited_meta)
        for pid in self.meta["selected_problem_ids"]:
            folder = standard_dir / "problems" / pid
            save(folder / "result.json", prompting_result(pid, tests_total=1))
            (folder / "solution.cpp").write_text(f"// {pid}\n")

        # Create args and run with mocked dataset validation
        args = argparse.Namespace(
            root=self.root, standard_dir=standard_dir, assembly_aware_dir=self.root / "absent",
            iterative_dir=self.root / "absent", grpo_dir=None, runtime_report=None,
            output=self.root / "report", no_plots=True
        )

        # This should work - audited dataset validates successfully (skip compiler check)
        with patch("step2_qwen15b_prompting.validate_dataset", return_value=fingerprints["tests_sha256"]):
            analysis.run(args)
        report = analysis.read_json(args.output / "analysis.json")
        self.assertEqual(report["evaluation_protocol"], "audited")
        self.assertEqual(report["correctness"]["standard"]["correctness_scope"], "original_sample")

    def test_audited_human_references_match_csv_format(self):
        """Audited validation uses submission_id and weighted_instruction_count from CSV."""
        fingerprints = create_audited_dataset(self.root, split="eval")
        audited_meta = {k: v for k, v in self.meta.items()
                       if k not in ("index_sha256", "tests_sha256", "human_summary_sha256", "human_meta_sha256")}
        audited_meta.update(fingerprints)

        standard_dir = self.root / "audited_std"
        save(standard_dir / "run_meta.json", audited_meta)
        for pid in self.meta["selected_problem_ids"]:
            folder = standard_dir / "problems" / pid
            save(folder / "result.json", prompting_result(pid, tests_total=1))
            (folder / "solution.cpp").write_text(f"// {pid}\n")

        with patch("step2_qwen15b_prompting.validate_dataset", return_value=fingerprints["tests_sha256"]):
            problems, humans, eligible, audit_meta = analysis.load_audited_dataset(self.root, audited_meta)

        # Validate human references
        args = argparse.Namespace(
            root=self.root, standard_dir=standard_dir, assembly_aware_dir=self.root / "absent",
            iterative_dir=self.root / "absent", grpo_dir=None, runtime_report=None,
            output=self.root / "report", no_plots=True
        )
        with patch("step2_qwen15b_prompting.validate_dataset", return_value=fingerprints["tests_sha256"]):
            analysis.run(args)
        report = analysis.read_json(args.output / "analysis.json")
        # Human references should be loaded from audited CSV
        self.assertIn("p00001", report["human_references"])
        self.assertEqual(report["human_references"]["p00001"]["submission_id"], "s123")
        self.assertEqual(report["human_references"]["p00001"]["weighted_count"], 40.0)

    def test_audited_mixed_protocols_rejected(self):
        """Cannot mix audited and historical metadata keys in same run."""
        fingerprints = create_audited_dataset(self.root, split="eval")

        # Create metadata with both audited and historical keys (invalid)
        mixed_meta = dict(self.meta, mode="standard", **fingerprints,
                         index_sha256="should_not_be_here")

        with self.assertRaisesRegex(ValueError, "mixed audited and historical"):
            analysis.validate_metadata("mixed", mixed_meta, self.meta)

    def test_audited_iterative_supports_new_final_field_names(self):
        """Audited iterative records support final_full_evaluation_* field names."""
        fingerprints = create_audited_dataset(self.root, split="eval")
        audited_meta = {k: v for k, v in self.meta.items()
                       if k not in ("index_sha256", "tests_sha256", "human_summary_sha256", "human_meta_sha256")}
        audited_meta.update(fingerprints)

        standard_dir = self.root / "std_audit"
        save(standard_dir / "run_meta.json", audited_meta)
        for pid in self.meta["selected_problem_ids"]:
            folder = standard_dir / "problems" / pid
            save(folder / "result.json", prompting_result(pid, tests_total=1))
            (folder / "solution.cpp").write_text(f"// {pid}\n")

        # Create iterative experiment with NO iterations (only final)
        iter_dir = self.root / "iter_audit"
        result_hashes = {pid: analysis.baseline.digest(standard_dir / "problems" / pid / "result.json")
                        for pid in self.meta["selected_problem_ids"]}
        source_hashes = {pid: analysis.baseline.digest(standard_dir / "problems" / pid / "solution.cpp")
                        for pid in self.meta["selected_problem_ids"]}
        iter_meta = dict(audited_meta, iterations=0,
                        baseline_metadata_sha256=analysis.baseline.digest(standard_dir / "run_meta.json"),
                        baseline_result_sha256=result_hashes, baseline_source_sha256=source_hashes)
        save(iter_dir / "run_meta.json", iter_meta)

        # Write iteration 0 for one problem - must have same source as standard
        pid = "p00001"

        folder = iter_dir / "problems" / pid / "iteration_0"
        folder.mkdir(parents=True, exist_ok=True)
        # Iteration 0 must have same source as standard
        (folder / "solution.cpp").write_text(f"// {pid}\n")

        row = {
            "problem_id": pid, "iteration": 0, "evaluation_scope": "original_sample",
            "status": "correct", "weighted_instruction_count": 100,
            "tests_total": 1, "tests_passed": 1,
            "accepted": True, "source_sha256": source_hashes[pid],
            "input_tokens": 10, "generated_tokens": 0,
            "model_call": False, "duplicate_candidate": False,
        }
        save(folder / "result.json", row)
        save(folder / "full_result.json", prompting_result(pid, tests_total=1))

        # Create final with audited field names
        final_folder = iter_dir / "problems" / pid / "final"
        final_folder.mkdir(parents=True, exist_ok=True)
        (final_folder / "solution.cpp").write_text(f"// {pid}\n")
        final_result = prompting_result(pid, tests_total=1)
        final_result["evaluation_scope"] = "full"  # Required for validation
        save(final_folder / "result.json", final_result)
        final_metrics = {
            "problem_id": pid,
            "split": "eval",
            "selected_iteration": 0,
            "selected_source_sha256": source_hashes[pid],
            "final_full_evaluation_status": "correct",  # Audited names
            "final_full_evaluation_tests_passed": 1,
            "final_full_evaluation_tests_total": 1,
            "final_full_evaluation_result_sha256": analysis.baseline.digest(final_folder / "result.json"),
            "human_reference_weighted_instruction_count": 40,  # Audited name
            "iterations_completed": 0,
            "accepted_improvements": 0,
            "cumulative_model_calls": 0,  # Audited name
            "cumulative_input_tokens": 0,  # No actual model calls
            "cumulative_generated_tokens": 0,  # No actual model calls
            "skipped_prompt_tokens": 10,  # Tokens from model_call=False
        }
        save(final_folder / "final.json", final_metrics)

        # Load standard and iterative
        standard = analysis.load_prompting("standard", standard_dir, audited_meta)
        iterative = analysis.load_iterative(iter_dir, iter_meta, standard)

        # Should parse successfully with audited field names
        self.assertEqual(iterative["records"][pid]["status"], "correct")

    def test_negative_incorrect_audited_iteration_scope(self):
        """Negative test: iteration records must use correct evaluation_scope."""
        root = Path(tempfile.mkdtemp())
        self.addCleanup(lambda: __import__('shutil').rmtree(root, ignore_errors=True))

        # Create audited dataset with fingerprints
        fingerprints = create_audited_dataset(root)

        # Create standard baseline
        standard_dir = root / "standard"
        standard_meta = {
            "mode": "standard", "split": "validation", "selected_problem_ids": ["p00001"],
            "selected_count": 1, "base": analysis.baseline.BASE, "base_sha": "base-sha",
            "precision": "bf16", "max_new_tokens": 4096, "do_sample": False,
            **fingerprints, "compiler": "gcc", "target": "target", "flags": ["-O3"],
            "weights": {"default": 1, "multiply": 3, "divide": 10}, "scorer_sha256": "scorer",
        }
        result = {"problem_id": "p00001", "split": "validation", "status": "correct",
                  "tests_total": 1, "tests_passed": 1,
                  "human_best_submission_id": "s123", "human_best_weighted_count": 40.0,
                  "input_tokens": 10, "generated_tokens": 20,
                  "weighted_instruction_count": 100}
        save(standard_dir / "run_meta.json", standard_meta)
        save(standard_dir / "problems/p00001/result.json", result)
        (standard_dir / "problems/p00001/solution.cpp").write_text("// p00001\n")

        # Create iterative with WRONG evaluation_scope (public instead of original_sample)
        iter_dir = root / "iterative"
        result_hash = analysis.baseline.digest(standard_dir / "problems/p00001/result.json")
        source_hash = analysis.baseline.digest(standard_dir / "problems/p00001/solution.cpp")
        iter_meta = {
            "mode": "standard", "split": "validation", "selected_problem_ids": ["p00001"],
            "selected_count": 1, "base": analysis.baseline.BASE, "base_sha": "base-sha",
            "precision": "bf16", "max_new_tokens": 4096, "do_sample": False,
            **fingerprints, "compiler": "gcc", "target": "target", "flags": ["-O3"],
            "weights": {"default": 1, "multiply": 3, "divide": 10}, "scorer_sha256": "scorer",
            "iterations": 0,
            "baseline_metadata_sha256": analysis.baseline.digest(standard_dir / "run_meta.json"),
            "baseline_result_sha256": {"p00001": result_hash},
            "baseline_source_sha256": {"p00001": source_hash},
        }
        save(iter_dir / "run_meta.json", iter_meta)

        # Write iteration 0 with WRONG scope
        iter_folder = iter_dir / "problems/p00001/iteration_0"
        iter_folder.mkdir(parents=True)
        (iter_folder / "solution.cpp").write_text("// p00001\n")
        iter_result = {"problem_id": "p00001", "iteration": 0, "evaluation_scope": "public",  # WRONG
                       "status": "correct", "tests_total": 1, "tests_passed": 1,
                       "source_sha256": analysis.baseline.digest(iter_folder / "solution.cpp"),
                       "input_tokens": 10, "generated_tokens": 20, "accepted": True, "model_call": True}
        save(iter_folder / "result.json", iter_result)
        save(iter_folder / "full_result.json", result)

        standard = analysis.load_prompting("standard", standard_dir, standard_meta)
        with self.assertRaisesRegex(ValueError, "evaluation_scope"):
            analysis.load_iterative(iter_dir, iter_meta, standard)

    def test_negative_missing_audited_scorer_fingerprint(self):
        """Negative test: audited experiments must have scorer_sha256."""
        meta_no_scorer = {
            "split": "validation", "selected_problem_ids": ["p00001"], "selected_count": 1,
            "split_manifest_sha256": "a" * 64, "original_index_sha256": "b" * 64,
            "human_references_sha256": "c" * 64, "audit_metadata_sha256": "d" * 64,
            "tests_sha256": "e" * 64, "compiler": "gcc", "target": "target",
            "flags": ["-O3"], "weights": {"default": 1}
        }
        with self.assertRaisesRegex(ValueError, "scorer_sha256"):
            analysis.validate_metadata("standard", meta_no_scorer)

    def test_negative_fingerprint_mismatch_raises_error(self):
        """Negative test: fingerprint mismatch must raise error, not downgrade."""
        root = Path(tempfile.mkdtemp())
        self.addCleanup(lambda: __import__('shutil').rmtree(root, ignore_errors=True))

        fingerprints = create_audited_dataset(root)
        # Corrupt the fingerprint
        fingerprints["split_manifest_sha256"] = "0" * 64

        standard_meta = {
            "mode": "standard", "split": "validation", "selected_problem_ids": ["p00001"],
            "selected_count": 1, "base": analysis.baseline.BASE, "base_sha": "base-sha",
            "precision": "bf16", "max_new_tokens": 4096, "do_sample": False,
            **fingerprints, "compiler": "gcc", "target": "target", "flags": ["-O3"],
            "weights": {"default": 1, "multiply": 3, "divide": 10}, "scorer_sha256": "scorer",
        }
        with patch("step2_qwen15b_prompting.validate_dataset", return_value=fingerprints["tests_sha256"]):
            with self.assertRaisesRegex(ValueError, "mismatch"):
                analysis.verify_dataset(root, standard_meta)

    def test_negative_missing_human_reference_field(self):
        """Negative test: missing human reference field must raise error."""
        root = Path(tempfile.mkdtemp())
        self.addCleanup(lambda: __import__('shutil').rmtree(root, ignore_errors=True))

        fingerprints = create_audited_dataset(root)
        standard_dir = root / "standard"
        standard_meta = {
            "mode": "standard", "split": "validation", "selected_problem_ids": ["p00001"],
            "selected_count": 1, "base": analysis.baseline.BASE, "base_sha": "base-sha",
            "precision": "bf16", "max_new_tokens": 4096, "do_sample": False,
            **fingerprints, "compiler": "gcc", "target": "target", "flags": ["-O3"],
            "weights": {"default": 1, "multiply": 3, "divide": 10}, "scorer_sha256": "scorer",
        }
        result = {"problem_id": "p00001", "split": "validation", "status": "correct",
                  "tests_total": 1, "tests_passed": 1,
                  "human_best_submission_id": "s123", "human_best_weighted_count": 40.0,
                  "input_tokens": 10, "generated_tokens": 20,
                  "weighted_instruction_count": 100}
        save(standard_dir / "run_meta.json", standard_meta)
        save(standard_dir / "problems/p00001/result.json", result)
        (standard_dir / "problems/p00001/solution.cpp").write_text("// p00001\n")

        # Create iterative with missing human reference field
        iter_dir = root / "iterative"
        result_hash = analysis.baseline.digest(standard_dir / "problems/p00001/result.json")
        source_hash = analysis.baseline.digest(standard_dir / "problems/p00001/solution.cpp")
        iter_meta = {
            "mode": "standard", "split": "validation", "selected_problem_ids": ["p00001"],
            "selected_count": 1, "base": analysis.baseline.BASE, "base_sha": "base-sha",
            "precision": "bf16", "max_new_tokens": 4096, "do_sample": False,
            **fingerprints, "compiler": "gcc", "target": "target", "flags": ["-O3"],
            "weights": {"default": 1, "multiply": 3, "divide": 10}, "scorer_sha256": "scorer",
            "iterations": 0,
            "baseline_metadata_sha256": analysis.baseline.digest(standard_dir / "run_meta.json"),
            "baseline_result_sha256": {"p00001": result_hash},
            "baseline_source_sha256": {"p00001": source_hash},
        }
        save(iter_dir / "run_meta.json", iter_meta)

        iter_folder = iter_dir / "problems/p00001/iteration_0"
        iter_folder.mkdir(parents=True)
        (iter_folder / "solution.cpp").write_text("// p00001\n")
        iter_result = {"problem_id": "p00001", "iteration": 0, "evaluation_scope": "original_sample",
                       "status": "correct", "tests_total": 1, "tests_passed": 1,
                       "weighted_instruction_count": 100,
                       "source_sha256": analysis.baseline.digest(iter_folder / "solution.cpp"),
                       "input_tokens": 10, "generated_tokens": 20, "accepted": True, "model_call": True}
        save(iter_folder / "result.json", iter_result)
        save(iter_folder / "full_result.json", result)

        # Create final with missing human reference
        final_folder = iter_dir / "problems/p00001/final"
        final_folder.mkdir(parents=True)
        (final_folder / "solution.cpp").write_text("// p00001\n")
        final_result = {"problem_id": "p00001", "split": "validation", "status": "correct",
                        "evaluation_scope": "full", "tests_total": 1,
                        "tests_passed": 1, "weighted_instruction_count": 100}
        save(final_folder / "result.json", final_result)
        final_metrics = {
            "problem_id": "p00001", "split": "validation", "selected_iteration": 0,
            "selected_source_sha256": analysis.baseline.digest(final_folder / "solution.cpp"),
            "final_full_evaluation_status": "correct",
            "final_full_evaluation_tests_passed": 1,
            "final_full_evaluation_tests_total": 1,
            "final_full_evaluation_result_sha256": analysis.baseline.digest(final_folder / "result.json"),
            # MISSING: human_reference_weighted_instruction_count
            "iterations_completed": 0, "accepted_improvements": 0,
            "cumulative_model_calls": 1, "cumulative_input_tokens": 10,
            "cumulative_generated_tokens": 20, "skipped_prompt_tokens": 0,
        }
        save(final_folder / "final.json", final_metrics)

        standard = analysis.load_prompting("standard", standard_dir, standard_meta)
        with self.assertRaisesRegex(ValueError, "missing human_reference"):
            analysis.load_iterative(iter_dir, iter_meta, standard)


if __name__ == "__main__":
    unittest.main()
