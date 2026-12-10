"""Offline checks for bestof_tools/dpo.py pair building and the ceiling summary (no GPU, no compiler)."""
import json
import sys
import tempfile
import types
import unittest
from pathlib import Path
from types import SimpleNamespace

sys.path.insert(0, str(Path(__file__).resolve().parent / "bestof_tools"))
fake = types.ModuleType("sft_data")
fake.encode_reference = lambda tok, rec, limit: {"input_ids": list(range(len(rec["prompt"]) + len(rec["solution"])))}
sys.modules["sft_data"] = fake
import bestof  # noqa: E402
import dpo  # noqa: E402

WIN = {"status": "verified_improvement", "passes_original_examples": True, "strong": {"passes_generated": True},
       "paired_interval_95": [0.98, 1.005], "weighted_count": 40, "count_reduction_percent": 60.0}
SLOW_WIN = {**WIN, "paired_interval_95": [0.99, 1.03], "weighted_count": 30}
SAME = {"status": "weighted_count_unchanged", "passes_original_examples": True, "strong": {"passes_generated": True}}
RAISED = {"status": "weighted_count_increased", "passes_original_examples": True, "strong": {"passes_generated": True}}
WEAK = {"status": "weighted_count_increased", "passes_original_examples": True, "strong": {"passes_generated": False}}
FAIL = {"status": "original_example_fail"}


def program(tag):
    return f"int main(){{/*{tag}*/}}\n"


class PairTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        root = Path(self.tmp.name)
        self.run = root / "run"
        self.out = root / "out"
        (self.out / "humans").mkdir(parents=True)
        (self.run / "scores").mkdir(parents=True)
        bestof.save(self.run / "prepared.json", {"split": "training"})
        plan = {"problems": {}}
        self.min_humans, self.diff_humans = root / "min", root / "diff"
        rows = {"p00001": [RAISED, WIN, RAISED, FAIL, WEAK, RAISED, SAME, FAIL, FAIL],
                "p00002": [RAISED, RAISED, FAIL, FAIL, FAIL, FAIL, FAIL, FAIL, FAIL],
                "p00003": [FAIL] * 9}
        for pid, cands in rows.items():
            plan["problems"][pid] = {"retry_prompt": "P"}
            for (arm, draw, folder), row in zip(bestof.candidate_folders(self.run, pid), cands):
                folder.mkdir(parents=True)
                (folder / "solution.cpp").write_text(program(f"{pid}-{arm}-{draw}"))
            bestof.save(self.run / "scores" / f"{pid}.json",
                        {"seed_count": 100, "difftest_ready": True, "candidates": cands})
        bestof.save(self.run / "plan.json", plan)
        # p00002 gets a verified lowest-count human; p00001's human is cheaper but too slow.
        for pid, row in (("p00001", SLOW_WIN), ("p00002", {**WIN, "weighted_count": 20})):
            path = self.min_humans / f"Project_CodeNet/data/{pid}/C++/s1.cpp"
            path.parent.mkdir(parents=True)
            path.write_text(program(f"human-{pid}"))
            result = {**row, "kind": "lowest_count", "submission_id": "s1", "original_sha256": bestof.sha(path)}
            result["real_win"] = dpo.is_real_win(result)
            bestof.save(self.out / "humans" / f"{pid}.json", {"candidates": [result]})
        bestof.save(self.out / "humans" / "p00003.json", {"candidates": []})
        self.args = SimpleNamespace(bestof_run=self.run, out=self.out, min_humans=self.min_humans,
                                    diff_humans=self.diff_humans, token_cap=4096, direction_pairs=2,
                                    correctness_pairs=1)

    def tearDown(self):
        self.tmp.cleanup()

    def test_pairs(self):
        pairs, report = dpo.build_pairs(self.args, None)
        one = [p for p in pairs if p["problem_id"] == "p00001"]
        self.assertEqual([p["kind"] for p in one], ["direction", "direction", "correctness"])
        self.assertTrue(all(p["chosen_from"] == "sample-1" for p in one))  # slow human never chosen
        self.assertEqual(one[0]["rejected_from"], "greedy-0")
        self.assertEqual(one[2]["rejected_from"], "sample-3")  # FAIL before WEAK in draw order
        two = [p for p in pairs if p["problem_id"] == "p00002"]
        self.assertTrue(two and all(p["chosen_from"] == "human-lowest_count-s1" for p in two))
        self.assertEqual(report["p00003"]["status"], "no_chosen")
        for p in pairs:
            self.assertEqual(bestof.extract_code(p["chosen"]).strip(), p["chosen"][7:-4].strip())
            self.assertNotEqual(p["chosen"], p["rejected"])

    def test_unchanged_pairs(self):
        self.args.unchanged_pairs = 1
        pairs, _ = dpo.build_pairs(self.args, None)
        one = [p for p in pairs if p["problem_id"] == "p00001"]
        self.assertEqual([p["kind"] for p in one], ["direction", "direction", "unchanged", "correctness"])
        self.assertEqual(one[2]["rejected_from"], "sample-6")

    def test_token_cap(self):
        self.args.token_cap = 5
        pairs, report = dpo.build_pairs(self.args, None)
        self.assertEqual(pairs, [])
        self.assertEqual(report["p00001"]["status"], "chosen_over_token_cap")

    def test_ceiling(self):
        dpo.ceiling(self.args)
        result = json.loads((self.out / "ceiling.json").read_text())
        self.assertEqual(result["real_wins_human"], 1)
        self.assertEqual(result["real_wins_best_of_8"], 1)
        self.assertEqual(result["real_wins_greedy"], 0)
        self.assertEqual(result["either"], 2)


if __name__ == "__main__":
    unittest.main()
