"""Reward and IPC checks; no GPU libraries or downloads needed."""

import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

import grpo_reward_worker as worker
import grpo_train_smoke as training
from grpo_reference_preflight import save


class SmokeTests(unittest.TestCase):
    def test_reward_order_and_bounds(self):
        self.assertEqual(worker.instruction_reward(100, 100), 1)
        self.assertGreater(worker.instruction_reward(100, 50), 1)
        self.assertLess(worker.instruction_reward(100, 200), 1)
        self.assertGreater(worker.instruction_reward(100, 100000), 0.5)
        self.assertLess(worker.instruction_reward(100, 0.01), 1.5)
        with self.assertRaises(ValueError):
            worker.instruction_reward(0, 1)

    def test_failure_rewards_and_infrastructure_separation(self):
        with tempfile.TemporaryDirectory() as temp:
            root = Path(temp)
            self.assertEqual(worker.score_completion("p1", "not code", root, root, {}, {}, {})["reward"], -1)
            code = "int main(){}"
            with patch.object(worker, "compile_source", return_value=(None, {"status": "compile_error"})):
                self.assertEqual(worker.score_completion("p1", code, root, root, {}, {}, {})["reward"], -1)
            with patch.object(worker, "compile_source", return_value=(None, {"status": "compile_timeout"})):
                with self.assertRaises(RuntimeError):
                    worker.score_completion("p1", code, root, root, {}, {}, {})

    def test_passing_reward_does_not_require_human_speedup(self):
        with tempfile.TemporaryDirectory() as temp:
            root = Path(temp)
            index = {"p1": {"time_limit": 2000, "memory_limit": 262144, "original_sample": {}}}
            humans = {"p1": {"weighted_instruction_count": "100"}}
            with patch.object(worker, "compile_source", return_value=(root / "candidate", {"status": "compiled", "weighted_instruction_count": 50})), \
                 patch.object(worker, "run_once", return_value={"status": "sample_pass", "wall_ms": 100}):
                result = worker.score_completion("p1", "int main(){}", root, root, index, humans, {})
            self.assertGreater(result["reward"], 1)
            with patch.object(worker, "compile_source", return_value=(root / "candidate", {"status": "compiled", "weighted_instruction_count": 50})), \
                 patch.object(worker, "run_once", return_value={"status": "sample_pass", "wall_ms": 2001}):
                self.assertEqual(worker.score_completion("p1", "int main(){}", root, root, index, humans, {})["reward"], 0)

    def test_token_penalty_applies_only_after_passing(self):
        with tempfile.TemporaryDirectory() as temp:
            root = Path(temp)
            index = {"p1": {"time_limit": 2000, "original_sample": {}}}
            humans = {"p1": {"weighted_instruction_count": "100"}}
            args = ("p1", "int main(){}", root, root, index, humans, {})
            with patch.object(worker, "compile_source", return_value=(
                root / "candidate", {"status": "compiled", "weighted_instruction_count": 50}
            )), patch.object(worker, "run_once") as run:
                run.return_value = {"status": "sample_pass", "wall_ms": 100}
                result = worker.score_completion(*args, token_penalty=0.1, generated_tokens=768, token_budget=1536)
                self.assertAlmostEqual(result["reward_before_token_penalty"], 1.30)
                self.assertAlmostEqual(result["reward_token_cost"], 0.05)
                self.assertAlmostEqual(result["reward"], 1.25)
                with self.assertRaises(ValueError):
                    worker.score_completion(*args, token_penalty=0.1, token_budget=1536)
                run.return_value = {"status": "sample_pass", "wall_ms": 2001}
                self.assertEqual(worker.score_completion(*args, token_penalty=0.1)["reward"], 0)
                run.return_value = {"status": "sample_fail"}
                self.assertEqual(worker.score_completion(*args, token_penalty=0.1)["reward"], -1)

    def test_competitive_gate_and_cleanup_adjusted_scoring(self):
        with tempfile.TemporaryDirectory() as temp:
            root = Path(temp)
            index = {"p1": {"time_limit": 2000, "original_sample": {}}}
            humans = {"p1": {"weighted_instruction_count": "100"}}
            kwargs = {"token_penalty": 0.1, "generated_tokens": 768, "token_budget": 1536,
                      "reference_binary": root / "human",
                      "cleaned_human": {"status": "sample_pass", "weighted_instruction_count": 80}}
            compiled = {"status": "compiled", "weighted_instruction_count": 75}
            cleaned = {"status": "sample_pass", "weighted_instruction_count": 40}
            with patch.object(worker, "compile_source", return_value=(root / "candidate", compiled)), \
                 patch.object(worker, "run_once", return_value={"status": "sample_pass", "wall_ms": 100}), \
                 patch("benchmark_grpo_runtime.benchmark_problem", return_value=([], {}, [], {})), \
                 patch("benchmark_grpo_runtime.paired_wall_interval") as timing, \
                 patch("recheck_original_examples.check_endl_cleanup", return_value=cleaned) as cleanup:
                timing.return_value = (1.01, [0.99, 1.025])
                result = worker.score_completion("p1", "int main(){}", root, root, index, humans, {}, **kwargs)
                self.assertAlmostEqual(result["reward"], 1.25)
                self.assertEqual(result["weighted_instruction_count"], 75)
                self.assertEqual(result["reward_candidate_weighted_count"], 40)
                timing.return_value = (1.03, [1.00, 1.05])
                result = worker.score_completion("p1", "int main(){}", root, root, index, humans, {}, **kwargs)
                self.assertEqual(result["runtime_gate"], "inconclusive_deadline_fallback")
                self.assertAlmostEqual(result["reward"], 1.25)
                cleanup.return_value = {"status": "original_example_fail"}
                result = worker.score_completion("p1", "int main(){}", root, root, index, humans, {}, **kwargs)
                self.assertEqual(result["assembly_reward_basis"], "raw_pair_fallback")
                self.assertEqual(result["reward_human_weighted_count"], 100)
                self.assertEqual(result["reward_candidate_weighted_count"], 75)
                cleanup.reset_mock()
                timing.return_value = (1.04, [1.026, 1.05])
                result = worker.score_completion("p1", "int main(){}", root, root, index, humans, {}, **kwargs)
                self.assertEqual(result["reward"], 0)
                cleanup.assert_not_called()

    def test_ipc_roundtrip_and_error_rejection(self):
        with tempfile.TemporaryDirectory() as temp:
            ipc = Path(temp)
            def write_request(path, value):
                save(path, value)
                save(ipc / (value["id"] + ".reply.json"), {"id": value["id"], "status": "ok", "results": [{"reward": 1.2}]})
            with patch.object(training, "save", side_effect=write_request):
                self.assertEqual(training.request_rewards(ipc, [{"problem_id": "p1", "text": "code"}], 0), [1.2])
            def fail_request(path, value):
                save(path, value)
                save(ipc / (value["id"] + ".reply.json"), {"status": "infrastructure_error"})
            with patch.object(training, "save", side_effect=fail_request):
                with self.assertRaises(RuntimeError):
                    training.request_rewards(ipc, [{"problem_id": "p1", "text": "code"}], 0)


if __name__ == "__main__":
    unittest.main()
