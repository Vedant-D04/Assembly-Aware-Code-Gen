"""Coverage, split and paired-comparison checks without GPU dependencies."""
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

from original_example_suite import training_selection
from grpo_train_smoke import check_epoch_coverage
from recheck_original_examples import summarize_originals
import grpo_full_training as full


class FullTrainingTests(unittest.TestCase):
    def test_select_all_only_certified_training(self):
        problems = {f'p{i:05d}': {'status': 'ready', 'split': 'training'} for i in range(538)}
        problems['review'] = {'status': 'needs_review', 'split': 'training'}
        problems['validation'] = {'status': 'ready', 'split': 'validation'}
        problems['evaluation'] = {'status': 'ready', 'split': 'evaluation'}
        selected = training_selection({'problems': problems}, 0, 42)
        self.assertEqual(len(selected), 538)
        self.assertNotIn('review', selected)
        self.assertNotIn('validation', selected)
        self.assertNotIn('evaluation', selected)

    def test_one_pass_cannot_hide_missing_or_repeated_coverage(self):
        ids = ['p1', 'p2']
        self.assertIsNone(check_epoch_coverage(ids, ids, 8, 2, 1))
        self.assertIsNotNone(check_epoch_coverage(ids, ['p1'], 8, 2, 1))
        self.assertIsNotNone(check_epoch_coverage(ids, ids, 16, 4, 1))
        self.assertIsNotNone(check_epoch_coverage(ids, ids, 4, 1, 1))
        self.assertIsNone(check_epoch_coverage(ids, ['p1'], 4, 1, None))

    def test_preflight_rejects_changed_training_count_and_split(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            suite = {'problems': {'p1': {'status': 'ready', 'split': 'training'},
                                  'p2': {'status': 'ready', 'split': 'validation'}}}
            with patch.object(full, 'inputs', return_value=({}, {}, [], {}, root)), \
                 patch.object(full, 'load_suite', return_value=suite), \
                 patch.object(full, 'load', return_value={'validation': {'problems': ['p2']}}), \
                 patch.object(full, 'verified_cases', return_value=[{}]):
                full.preflight(root, root / 'suite.json', 1)
                with self.assertRaises(ValueError):
                    full.preflight(root, root / 'suite.json', 538)
                suite['problems']['p2']['split'] = 'training'
                with self.assertRaises(ValueError):
                    full.preflight(root, root / 'suite.json', 2)

    def test_comparison_separates_correctness_from_conditional_count_gain(self):
        rows = [{'method': method, 'problem_id': pid, 'status': status, 'weighted_instruction_count': count}
                for method, pid, status, count in [
                    ('base', 'a', 'sample_pass', 100), ('trained', 'a', 'sample_pass', 80),
                    ('base', 'b', 'sample_pass', 100), ('trained', 'b', 'original_example_fail', 10),
                    ('base', 'c', 'compile_error', 0), ('trained', 'c', 'sample_pass', 500)]]
        result = summarize_originals(rows, 'test')
        self.assertEqual(result['common_passing_ids'], ['a'])
        self.assertEqual(result['lost_passing_ids'], ['b'])
        self.assertEqual(result['new_passing_ids'], ['c'])
        self.assertEqual(result['mean_paired_instruction_reduction_percent'], 20)
        self.assertEqual(result['per_method']['trained']['sample_pass'], 2)
        self.assertIsNone(summarize_originals([], 'test')['mean_paired_instruction_reduction_percent'])


if __name__ == '__main__':
    unittest.main()
