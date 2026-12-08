"""Offline checks for bestof_tools/bestof.py (no GPU, no NYU data)."""

import json
import sys
import tempfile
import unittest
from pathlib import Path
from types import SimpleNamespace
from unittest import mock

sys.path.insert(0, str(Path(__file__).resolve().parent / "bestof_tools"))
import bestof  # noqa: E402


def output(text, tokens=10, finish="stop"):
    return SimpleNamespace(text=text, token_ids=list(range(tokens)), finish_reason=finish)


def row(status, originals=True, strong=None, reduction=None):
    r = {"status": status, "passes_original_examples": originals}
    if strong is not None:
        r["strong"] = {"passes_generated": strong}
    if reduction is not None:
        r["count_reduction_percent"] = reduction
    return r


class WriteCandidate(unittest.TestCase):
    def test_fields_match_frozen_verifier(self):
        import best_of_four_human_rewrite as b4
        with tempfile.TemporaryDirectory() as tmp:
            folder = Path(tmp) / "p00001" / "sample-3"
            bestof.write_candidate(folder, "p00001", "trained", "PROMPT", 99,
                                   output("```cpp\nint main(){}\n```"), draw=3)
            gen = json.loads((folder / "generation.json").read_text())
            self.assertEqual(gen["status"], "generated")
            self.assertEqual(gen["sample_seed"], 42 + 1 + 300000)
            self.assertEqual(gen["source_sha256"], bestof.sha(folder / "solution.cpp"))
            seed = {"retry_prompt": "PROMPT", "seed_count": 100}
            (Path(tmp) / "x.cpp").write_text("int main(){}\n")
            with mock.patch.object(b4, "check_patch", return_value=({"status": "no_patch"}, None)):
                result = b4.verify_candidate(folder, "p00001", 3, seed, Path(tmp) / "x.cpp", None, [], None,
                                             None, None, None)
            self.assertEqual(result["status"], "no_patch")

    def test_truncated_and_invalid(self):
        with tempfile.TemporaryDirectory() as tmp:
            folder = Path(tmp) / "g"
            bestof.write_candidate(folder, "p00002", "greedy", "P", 5, output("no code", 4096, "length"))
            gen = json.loads((folder / "generation.json").read_text())
            self.assertEqual(gen["status"], "invalid_output")
            self.assertTrue(gen["hit_token_limit"])
            self.assertNotIn("sample_seed", gen)


class Summary(unittest.TestCase):
    def test_arm_summary(self):
        groups = {
            "p1": [row("verified_improvement", strong=True, reduction=10.0)],
            "p2": [row("verified_improvement", strong=False, reduction=20.0)],
            "p3": [row("compile_failed", originals=False)],
            "p4": [row("weighted_count_unchanged", strong=True)],
        }
        out = bestof.arm_summary(groups, {"p1", "p2", "p4"})
        self.assertEqual(out["correct_on_originals"], 3)
        self.assertEqual(out["verified_wins"], 2)
        self.assertEqual(out["strong_wins"], 1)
        self.assertEqual(out["correct_on_strong_tests"], 2)
        self.assertEqual(out["median_best_strong_reduction_percent"], 10.0)

    def test_scored_program_must_also_pass(self):
        r = row("verified_improvement", strong=True, reduction=5.0)
        r["strong_scored_program"] = {"passes_generated": False}
        self.assertFalse(bestof.passes_strong(r))

    def test_summary_end_to_end(self):
        with tempfile.TemporaryDirectory() as tmp:
            run = Path(tmp)
            (run / "scores").mkdir()
            bestof.save(run / "plan.json", {"problems": {"p1": {}, "p2": {}}, "prompt_too_long": []})
            bestof.save(run / "run_meta.json", {"engine": "vllm"})
            fail = row("compile_failed", originals=False)
            bestof.save(run / "scores/p1.json", {"seed_count": 80, "difftest_ready": True, "candidates":
                        [fail] + [fail] * 3 + [row("verified_improvement", strong=True, reduction=8.0)] + [fail] * 4})
            bestof.save(run / "scores/p2.json", {"seed_count": 20, "difftest_ready": False, "candidates":
                        [row("verified_improvement", reduction=3.0)] + [fail] * 8})
            bestof.summary(SimpleNamespace(run=run))
            report = json.loads((run / "bestof_summary.json").read_text())
            arms = report["arms"]
            self.assertEqual(arms["greedy"]["verified_wins"], 1)
            self.assertEqual(arms["greedy"]["strong_wins"], 0)
            self.assertEqual(arms["best_of_4"]["strong_wins"], 1)
            self.assertEqual(arms["best_of_2"]["strong_wins"], 0)
            self.assertEqual(arms["greedy_plus_8"]["verified_wins"], 2)
            self.assertEqual(report["strong_correct_samples_only"], ["p1"])
            self.assertEqual(report["arms_seed_count_50_plus"]["best_of_8"]["problems"], 1)
            self.assertEqual(report["arms_seed_count_50_plus"]["best_of_8"]["strong_wins"], 1)


class Selection(unittest.TestCase):
    def test_choose_filters_and_picks_largest(self):
        sys.path.insert(0, str(Path(__file__).resolve().parent / "bestof_tools"))
        import train_rs

        class Tok:
            pass
        with tempfile.TemporaryDirectory() as tmp:
            run = Path(tmp)
            code = "```cpp\nint main(){return 0;}\n```"
            folders = bestof.candidate_folders(run, "p00001")
            for arm, draw, folder in folders:
                bestof.write_candidate(folder, "p00001", arm, "P", 10, output(code), draw=draw or None)
            win = lambda red, ub, strong=True: {**row("verified_improvement", strong=strong, reduction=red),
                                                "paired_interval_95": [0.98, ub], "generated_tokens": 5}
            cands = [row("compile_error", originals=False)] * 9
            cands[2] = win(30.0, 1.005)
            cands[3] = win(60.0, 1.02)          # too slow for the 1% rule
            cands[5] = win(70.0, 1.0, False)    # fails the stronger tests
            cands[7] = win(40.0, 1.009)
            plan = {"problems": {"p00001": {"retry_prompt": "P"}}}
            with mock.patch("sft_data.encode_reference", return_value={"input_ids": [0] * 100}):
                records, report = train_rs.choose(run, plan, {"p00001": {"candidates": cands}}, Tok(), 4096, 1.01)
            self.assertEqual(report["p00001"]["count_reduction_percent"], 40.0)
            self.assertEqual(report["p00001"]["qualifying"], 2)
            self.assertEqual(records[0]["problem_id"], "p00001#self")
            with mock.patch("sft_data.encode_reference", return_value={"input_ids": [0] * 5000}):
                _, report = train_rs.choose(run, plan, {"p00001": {"candidates": cands}}, Tok(), 4096, 1.01)
            self.assertEqual(report["p00001"]["status"], "over_token_cap")


if __name__ == "__main__":
    unittest.main()
