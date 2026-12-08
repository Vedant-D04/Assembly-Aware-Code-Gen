"""GPU-free tests of the original-only cohort and baseline reporting."""

import contextlib
import copy
import io
import json
import subprocess
import sys
import tempfile
import types
import unittest
from pathlib import Path
from unittest.mock import patch

import step2_qwen15b_baseline as baseline


class BaselineTests(unittest.TestCase):
    def fixture(self, root):
        rows = []
        (root / "data").mkdir()
        for pid, split, sid in [("p00001", "train", "s1"), ("p00002", "eval", "s2")]:
            tests = root / "tests" / pid
            tests.mkdir(parents=True)
            (tests / "input.txt").write_text("1\n")
            (tests / "output.txt").write_text("2\n")
            source = root / "Project_CodeNet/data" / pid / "C++" / (sid + ".cpp")
            source.parent.mkdir(parents=True)
            source.write_text("int main(){}")
            rows.append({"problem_id": pid, "problem_statement": "Return an answer.", "split": split,
                         "public_tests": [{"input_path": f"tests/{pid}/input.txt", "output_path": f"tests/{pid}/output.txt"},
                                          {"input_path": "missing_fuzz.txt", "output_path": "missing_fuzz.out"}],
                         "private_tests": [{"input_path": "missing_private.txt", "output_path": "missing_private.out"}]})
        (root / "data/data_prep_index.jsonl").write_text("".join(json.dumps(r) + "\n" for r in rows))
        (root / "data/weighted_asm_summary.csv").write_text("problem_id,best_submission_id,best_weighted_count\np00001,s1,10\np00002,s2,20\n")
        (root / "data/weighted_asm_audit.meta.json").write_text(json.dumps({"weights": {"default": 1, "multiply": 3, "divide": 10}}))
        return rows

    def test_native_filter_does_not_mutate_source(self):
        with tempfile.TemporaryDirectory() as directory:
            row = self.fixture(Path(directory))[0]
            before = copy.deepcopy(row)
            filtered = baseline.original_only(row)
            self.assertEqual(len(filtered["public_tests"]), 1)
            self.assertEqual(filtered["private_tests"], [])
            self.assertEqual(row, before)
            row["public_tests"][0]["input_path"] = "fuzzed.txt"
            with self.assertRaisesRegex(ValueError, "original"):
                baseline.original_only(row)

    def test_cohort_and_split_ignore_generated_files(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            self.fixture(root)
            rows, humans, weights, hashes = baseline.prepare(root, "all")
            self.assertEqual(len(rows), 2)
            self.assertEqual(len(hashes), 2)
            self.assertEqual(weights["divide"], 10)
            train, _, _, _ = baseline.prepare(root, "train")
            self.assertEqual(list(train), ["p00001"])
            evaluation, _, _, _ = baseline.prepare(root, "eval")
            self.assertEqual(list(evaluation), ["p00002"])
            (root / "tests/p00001/output.txt").unlink()
            with self.assertRaises(FileNotFoundError):
                baseline.prepare(root, "all")

    def test_sample_only_statistics(self):
        rows = [{"status": "sample_pass", "headroom_percent": 50},
                {"status": "sample_pass", "headroom_percent": None},
                {"status": "incorrect"}, {"status": "compile_error"}]
        report = baseline.statistics_for(rows)
        self.assertEqual(report["sample_pass_percent"], 50)
        self.assertEqual(report["compared_with_sample_passing_human"], 1)
        self.assertEqual(report["median_weighted_headroom_percent"], 50)

    def test_protected_outputs_and_prompts(self):
        root = Path("/project")
        self.assertTrue(baseline.baseline_overlaps(root / "data/qwen14b_baseline", root))
        self.assertTrue(baseline.baseline_overlaps(root / "data", root))
        self.assertFalse(baseline.baseline_overlaps(root / "data/qwen15b_standard", root))
        self.assertIn("correct for all valid inputs", baseline.STANDARD)
        self.assertNotIn("assembly", baseline.STANDARD)
        self.assertIn("assembly", baseline.ASSEMBLY_AWARE)

    def test_cpu_preflight_without_torch_or_download(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            self.fixture(root)
            def compiler(command, **kwargs):
                return subprocess.CompletedProcess(command, 0, "g++ GNU test\n" if "--version" in command else "x86_64-linux-gnu\n", "")
            command = ["step2_qwen15b_baseline.py", "--root", str(root), "--sample", "1", "--preflight"]
            with patch.object(sys, "argv", command), patch.object(sys, "platform", "linux"), \
                    patch.object(baseline.subprocess, "run", side_effect=compiler), \
                    patch.dict(sys.modules, {"torch": None, "transformers": None, "huggingface_hub": None}), \
                    contextlib.redirect_stdout(io.StringIO()) as capture:
                baseline.main()
            self.assertIn("Preflight passed", capture.getvalue())
            self.assertFalse((root / "data/qwen15b_standard").exists())

    def test_generation_sample_to_full_resume_and_configuration_guard(self):
        class Tokens:
            def __len__(self):
                return 3
        class Generated:
            def __getitem__(self, key):
                return Tokens()
        class Inputs(dict):
            def to(self, device):
                return self
        class Tokenizer:
            eos_token_id = 2
            def apply_chat_template(self, *args, **kwargs):
                return "prompt"
            def __call__(self, *args, **kwargs):
                return Inputs(input_ids=types.SimpleNamespace(shape=(1, 10)))
            def decode(self, *args, **kwargs):
                return "#include <iostream>\nint main(){std::cout << 2;}"
        class Model:
            config = types.SimpleNamespace(max_position_embeddings=32768)
            generation_config = types.SimpleNamespace()
            def eval(self):
                return self
            def generate(self, **kwargs):
                return Generated()
        class OOM(RuntimeError):
            pass
        cuda = types.SimpleNamespace(is_available=lambda: True, is_bf16_supported=lambda: True,
                                     synchronize=lambda: None, get_device_name=lambda n: "A100 test",
                                     empty_cache=lambda: None, OutOfMemoryError=OOM)
        torch = types.SimpleNamespace(cuda=cuda, manual_seed=lambda s: None, bfloat16="bf16", float16="fp16",
                                      inference_mode=contextlib.nullcontext)
        loads = []
        def load_model(*args, **kwargs):
            loads.append(kwargs)
            return Model()
        transformers = types.SimpleNamespace(
            AutoModelForCausalLM=types.SimpleNamespace(from_pretrained=load_model),
            AutoTokenizer=types.SimpleNamespace(from_pretrained=lambda *a, **k: Tokenizer()))
        hub = types.SimpleNamespace(HfApi=lambda: types.SimpleNamespace(model_info=lambda *a, **k: types.SimpleNamespace(sha="a" * 40)))
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory).resolve()
            self.fixture(root)
            def compiler(command, **kwargs):
                return subprocess.CompletedProcess(command, 0, "g++ GNU test\n" if "--version" in command else "x86_64-linux-gnu\n", "")
            def evaluate(source, row, *args):
                self.assertEqual(len(row["public_tests"]), 1)
                self.assertEqual(row["private_tests"], [])
                return {"status": "correct", "tests_passed": 1, "tests_total": 1,
                        "weighted_instruction_count": 5 if "Project_CodeNet" in str(source) else 10}
            args = ["step2_qwen15b_baseline.py", "--root", str(root)]
            with patch.object(sys, "platform", "linux"), \
                    patch.object(baseline.subprocess, "run", side_effect=compiler), \
                    patch.object(baseline, "evaluate", side_effect=evaluate), \
                    patch.object(baseline.importlib.metadata, "version", return_value="test"), \
                    patch.dict(sys.modules, {"torch": torch, "transformers": transformers, "huggingface_hub": hub}), \
                    contextlib.redirect_stdout(io.StringIO()):
                with patch.object(sys, "argv", args + ["--sample", "1"]):
                    baseline.main()
                output = root / "data/qwen15b_standard"
                self.assertEqual(json.loads((output / "summary.json").read_text())["all"]["sample_passed"], 1)
                for _ in range(2):
                    with patch.object(sys, "argv", args + ["--resume"]):
                        baseline.main()
                summary = json.loads((output / "summary.json").read_text())
                self.assertEqual(summary["all"]["sample_passed"], 2)
                self.assertEqual(summary["all"]["median_weighted_headroom_percent"], 50)
                self.assertEqual(len(loads), 2)
                self.assertTrue(all(k["use_safetensors"] for k in loads))
                self.assertTrue(all(k["revision"] == "a" * 40 for k in loads))
                native = [json.loads(s) for s in (output / "native_index.jsonl").read_text().splitlines()]
                self.assertTrue(all(len(r["public_tests"]) == 1 and not r["private_tests"] for r in native))
                with patch.object(sys, "argv", args + ["--resume", "--max-new-tokens", "32"]), \
                        contextlib.redirect_stderr(io.StringIO()), self.assertRaises(SystemExit):
                    baseline.main()


if __name__ == "__main__":
    unittest.main()
