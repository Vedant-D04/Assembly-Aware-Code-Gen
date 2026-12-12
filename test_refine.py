"""Offline checks for typical seeds, compiler-feedback refinement and refine wins in DPO (no GPU, no compiler)."""
import sys
import tempfile
import types
import unittest
from pathlib import Path
from types import SimpleNamespace

sys.path.insert(0, str(Path(__file__).resolve().parent / "bestof_tools"))
fake = types.ModuleType("sft_data")
fake.encode_reference = lambda tok, rec, limit: {"input_ids": list(range(len(rec["prompt"]) + len(rec["solution"])))}
sys.modules.setdefault("sft_data", fake)
import bestof  # noqa: E402
import dpo  # noqa: E402
import refine  # noqa: E402
import typical_seeds  # noqa: E402

WIN = {"status": "verified_improvement", "passes_original_examples": True, "strong": {"passes_generated": True},
       "paired_interval_95": [0.98, 1.005], "weighted_count": 40, "count_reduction_percent": 60.0}
CHEAPER = {**WIN, "weighted_count": 25, "count_reduction_percent": 75.0}
SAME = {"status": "weighted_count_unchanged", "passes_original_examples": True, "strong": {"passes_generated": True},
        "weighted_count": 100}
RAISED = {"status": "weighted_count_increased", "passes_original_examples": True,
          "strong": {"passes_generated": True}, "weighted_count": 120}
HIDDEN = {**WIN, "strong": {"passes_generated": False, "first_failure": {"kind": "wrong_answer"}}}
FAIL = {"status": "original_example_fail", "examples": [{"number": 2, "status": "wrong_answer"}]}
NOCOMP = {"status": "compile_error", "compiler_error": "error: 'x' was not declared"}


def program(tag):
    return f"int main(){{/*{tag}*/}}\n"


class TypicalSeeds(unittest.TestCase):
    def test_lower_median(self):
        self.assertEqual(typical_seeds.median_choice({"s3": 30, "s1": 10, "s2": 20, "s4": 40}), ("s2", 20))
        self.assertEqual(typical_seeds.median_choice({"s1": 10}), ("s1", 10))
        self.assertIsNone(typical_seeds.median_choice({}))


class Feedback(unittest.TestCase):
    def test_messages(self):
        self.assertIn("fell from 100 to 40", refine.feedback(WIN, 100, True))
        self.assertIn("hidden test (wrong_answer)", refine.feedback(HIDDEN, 100, True))
        self.assertIn("still 100", refine.feedback(SAME, 100, True))
        self.assertIn("rose from 100 to 120", refine.feedback(RAISED, 100, True))
        self.assertIn("sample test 2 (wrong_answer)", refine.feedback(FAIL, 100, True))
        self.assertIn("not declared", refine.feedback(NOCOMP, 100, True))
        self.assertIsNone(refine.feedback({"status": "invalid_output"}, 100, True))


class RefineRounds(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        root = Path(self.tmp.name)
        self.root = root
        self.run = root / "run"
        (self.run / "scores").mkdir(parents=True)
        (self.run / "seeds").mkdir()
        bestof.save(self.run / "prepared.json", {"split": "training", "adapter_sha256": "A"})
        plan = {"problems": {}}
        rows = {"p00001": [RAISED, WIN, RAISED, FAIL, SAME, WIN, NOCOMP, FAIL, HIDDEN],
                "p00002": [FAIL] * 9}
        for pid, cands in rows.items():
            (self.run / "seeds" / f"{pid}.cpp").write_text(program("seed"))
            plan["problems"][pid] = {"retry_prompt": f"PROMPT-{pid}", "seed_count": 100,
                                     "seed_sha256": bestof.sha(self.run / "seeds" / f"{pid}.cpp")}
            for (arm, draw, folder), row in zip(bestof.candidate_folders(self.run, pid), cands):
                folder.mkdir(parents=True)
                (folder / "solution.cpp").write_text(program(f"{pid}-{arm}-{draw}"))
            bestof.save(self.run / "scores" / f"{pid}.json",
                        {"seed_count": 100, "difftest_ready": True, "candidates": cands})
        bestof.save(self.run / "plan.json", plan)
        self.saved = refine.bestof.fingerprints
        refine.bestof.fingerprints = lambda args: {"adapter_sha256": "A"}

    def tearDown(self):
        refine.bestof.fingerprints = self.saved
        self.tmp.cleanup()

    def prepare(self, folder, source):
        refine.prepare(SimpleNamespace(run=folder, source=source, per_problem=4))
        return bestof.load(folder / "refine.json")

    def test_two_rounds_and_dpo(self):
        r1 = self.prepare(self.root / "r1", self.run)
        one = r1["items"]["p00001"]
        self.assertEqual(r1["round"], 1)
        self.assertEqual([i["parent_tier"] for i in one], [0, 1, 1, 1])  # one win, then correct answers
        self.assertEqual(one[0]["parent_status"], "verified_improvement")
        self.assertTrue(one[0]["prompt"].startswith("PROMPT-p00001\n\nYour previous answer:"))
        self.assertEqual([i["parent_tier"] for i in r1["items"]["p00002"]], [2, 2, 2, 2])
        self.assertEqual(r1["prior_win_ids"], ["p00001"])
        # Round 1 answers: p00002 now wins, p00001's best gets cheaper.
        (self.root / "r1" / "scores").mkdir()
        scored = {"p00001": [CHEAPER, SAME, RAISED, FAIL], "p00002": [WIN, FAIL, FAIL, FAIL]}
        for pid, rows in scored.items():
            for item, row in zip(r1["items"][pid], rows):
                folder = self.root / "r1" / "cand" / pid / item["key"]
                folder.mkdir(parents=True)
                (folder / "solution.cpp").write_text(program(f"r1-{pid}-{item['key']}"))
            bestof.save(self.root / "r1" / "scores" / f"{pid}.json",
                        {"seed_count": 100, "difftest_ready": True,
                         "candidates": [{**row, "real_win": refine.real_win(row), "parent_tier": item["parent_tier"]}
                                        for item, row in zip(r1["items"][pid], rows)]})
        refine.summary(SimpleNamespace(run=self.root / "r1"))
        report = bestof.load(self.root / "r1" / "refine_summary.json")
        self.assertEqual((report["problems_with_real_win_before"], report["problems_with_real_win_after"],
                          report["newly_won_problems"]), (1, 2, 1))
        r2 = self.prepare(self.root / "r2", self.root / "r1")
        self.assertEqual(r2["round"], 2)
        self.assertEqual(r2["prior_win_ids"], ["p00001", "p00002"])
        self.assertTrue(r2["items"]["p00002"][0]["prompt"].startswith("PROMPT-p00002\n\nYour previous answer:"))
        self.assertEqual(r2["items"]["p00002"][0]["prompt"].count("Your previous answer"), 1)  # not nested
        # DPO: the refined, cheaper win becomes the chosen answer for the single-shot prompt.
        out = self.root / "out"
        (out / "humans").mkdir(parents=True)
        for pid in ("p00001", "p00002"):
            bestof.save(out / "humans" / f"{pid}.json", {"candidates": []})
        args = SimpleNamespace(bestof_run=self.run, out=out, min_humans=self.root, diff_humans=self.root,
                               token_cap=4096, direction_pairs=2, correctness_pairs=1, unchanged_pairs=1,
                               refine_dirs=[self.root / "r1"])
        pairs, report = dpo.build_pairs(args, None)
        self.assertEqual(report["p00001"]["chosen_from"], "refine-r1-0")
        self.assertEqual(report["p00002"]["chosen_from"], "refine-r1-0")
        self.assertTrue(all(p["prompt"] == f"PROMPT-{p['problem_id']}" for p in pairs))


class ScratchPairs(RefineRounds):
    def test_statement_only_prompt_and_seed_rejected(self):
        plan = bestof.load(self.run / "plan.json")
        for pid in plan["problems"]:
            plan["problems"][pid]["retry_prompt"] = (f"Optimize.\nProblem statement:\nAdd two numbers ({pid}).\n\n"
                                                     f"Starting count: 100\n\nAccepted C++:\n...")
        bestof.save(self.run / "plan.json", plan)
        out = self.root / "out"
        (out / "humans").mkdir(parents=True)
        for pid in plan["problems"]:
            bestof.save(out / "humans" / f"{pid}.json", {"candidates": []})
        args = SimpleNamespace(bestof_run=self.run, out=out, min_humans=self.root, diff_humans=self.root,
                               token_cap=4096, direction_pairs=2, correctness_pairs=1, unchanged_pairs=1,
                               refine_dirs=[], prompt_mode="scratch")
        pairs, report = dpo.build_pairs(args, None)
        one = [p for p in pairs if p["problem_id"] == "p00001"]
        self.assertTrue(one)
        self.assertEqual(one[0]["prompt"], bestof.scratch_prompt("Add two numbers (p00001)."))
        self.assertIn("seed", [p["rejected_from"] for p in one])
        self.assertNotIn("Starting count", one[0]["prompt"])


if __name__ == "__main__":
    unittest.main()
