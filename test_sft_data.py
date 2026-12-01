"""Verify supervised masking, padding, coverage and training-only selection."""
import json
import tempfile
import unittest
from types import SimpleNamespace
from pathlib import Path
from unittest.mock import patch

import sft_data
from sft_data import encode_reference, padded_batch, coverage_status
from sft_warmup import make_training_checks


class ToyTokenizer:
    def apply_chat_template(self, messages, tokenize, add_generation_prompt):
        prompt = [11, 12, 13]
        if len(messages) == 1:
            return prompt
        return prompt + [21, 22, 2]


class SFTDataTests(unittest.TestCase):
    def test_trainer_callback_signature_and_epoch_coverage_output(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            collator = SimpleNamespace(counts={'p1': 1})
            checks = make_training_checks(object, collator, root)
            state = SimpleNamespace(epoch=1.0, global_step=1)
            checks.on_log(SimpleNamespace(), state, None, logs={'loss': 3.0, 'grad_norm': 0.2})
            checks.on_epoch_end(SimpleNamespace(), state, None)
            self.assertEqual(json.loads((root / 'coverage.json').read_text())['counts'], {'p1': 1})

    def test_missing_first_gradient_and_nonfinite_metrics_stop_training(self):
        checks = make_training_checks(object, None, None)
        state = SimpleNamespace(global_step=1)
        for logs in [{}, {'grad_norm': 0}, {'grad_norm': float('nan')}, {'grad_norm': 1, 'loss': float('inf')}]:
            with self.assertRaises(RuntimeError):
                checks.on_log(None, state, None, logs=logs)

    def test_prompt_masked_full_answer_and_eos_supervised(self):
        r = {'problem_id': 'p1', 'prompt': 'Statement and constraints', 'solution': 'int main(){}'}
        encoded = encode_reference(ToyTokenizer(), r, 100)
        self.assertEqual(encoded['labels'], [-100, -100, -100, 21, 22, 2])
        self.assertEqual(encoded['attention_mask'], [1] * 6)
        with self.assertRaises(ValueError):
            encode_reference(ToyTokenizer(), r, 5)

    def test_template_boundary_mismatch_is_not_silently_mislabelled(self):
        class Broken(ToyTokenizer):
            def apply_chat_template(self, messages, **kwargs):
                return [1, 2] if len(messages) == 1 else [1, 99, 3]
        with self.assertRaises(ValueError):
            encode_reference(Broken(), {'problem_id': 'p1', 'prompt': '', 'solution': ''}, 100)

    def test_padding_masks_by_position_not_by_eos_token_value(self):
        short = {'input_ids': [11, 2], 'attention_mask': [1, 1], 'labels': [-100, 2]}
        long = {'input_ids': [11, 21, 22, 2], 'attention_mask': [1] * 4, 'labels': [-100, 21, 22, 2]}
        batch = padded_batch([short, long], 2)
        self.assertEqual(batch['input_ids'][0], [11, 2, 2, 2])
        self.assertEqual(batch['labels'][0], [-100, 2, -100, -100])
        self.assertEqual(batch['attention_mask'][0], [1, 1, 0, 0])

    def test_coverage_requires_each_problem_in_each_epoch(self):
        self.assertTrue(coverage_status(['p1', 'p2'], {'p1': 3, 'p2': 3}, 3)['complete'])
        self.assertFalse(coverage_status(['p1', 'p2'], {'p1': 5, 'p2': 1}, 3)['complete'])
        self.assertFalse(coverage_status(['p1'], {'p1': 3, 'evaluation': 1}, 3)['complete'])

    def test_only_ready_training_references_become_targets(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            audit = root / 'data/dataset_audit_nyu'
            audit.mkdir(parents=True)
            (audit / 'split_manifest.json').write_text(json.dumps({'validation': {'problems': ['p2']}, 'evaluation': {'problems': ['p3']}}))
            for name in ['original_sample_index.jsonl', 'human_references.csv']:
                (audit / name).write_text('fixture')
            source = root / 'Project_CodeNet/data/p1/C++/s1.cpp'
            source.parent.mkdir(parents=True)
            source.write_text('int main(){return 0;}')
            humans = {'p1': {'submission_id': 's1', 'source_hash': sft_data.sha(source), 'status': 'correct'}}
            index = {'p1': {'problem_statement': 'FULL STATEMENT'}}
            suite_path = root / 'suite.json'
            suite_path.write_text('fixture')
            suite = {'problems': {'p1': {'split': 'training', 'status': 'ready'},
                                  'p2': {'split': 'validation', 'status': 'ready'},
                                  'p3': {'split': 'evaluation', 'status': 'ready'},
                                  'review': {'split': 'training', 'status': 'needs_review'}}}
            with patch.object(sft_data, 'inputs', return_value=(index, humans, [], {'compiler': {}}, audit)), \
                 patch.object(sft_data, 'load_suite', return_value=suite), \
                 patch.object(sft_data, 'verified_cases', return_value=[{}]):
                records, provenance = sft_data.prepare_references(root, suite_path, expected_count=1)
                self.assertEqual([r['problem_id'] for r in records], ['p1'])
                self.assertEqual(provenance['validation_ids'], ['p2'])
                self.assertIn('FULL STATEMENT', records[0]['prompt'])
                self.assertEqual(records[0]['solution'], source.read_text())
                with self.assertRaises(ValueError):
                    sft_data.prepare_references(root, suite_path, expected_count=538)


if __name__ == '__main__':
    unittest.main()
