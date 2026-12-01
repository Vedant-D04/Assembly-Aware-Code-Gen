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
    is_fast = True
    eos_token_id = 2

    def apply_chat_template(self, messages, tokenize, add_generation_prompt):
        assert tokenize is False
        prompt = 'USER:' + messages[0]['content'] + '\nASSISTANT:\n'
        if len(messages) == 1:
            return prompt
        return prompt + messages[-1]['content'] + '<END>\n'

    def __call__(self, text, add_special_tokens, return_offsets_mapping, truncation):
        assert not add_special_tokens and return_offsets_mapping and not truncation
        ids, offsets = [], []
        i = 0
        while i < len(text):
            width = 5 if text.startswith('<END>', i) else 1
            ids.append(2 if width == 5 else ord(text[i]) + 10)
            offsets.append((i, i + width))
            i += width
        return {'input_ids': ids, 'offset_mapping': offsets}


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
        tokenizer = ToyTokenizer()
        encoded = encode_reference(tokenizer, r, 1000)
        prefix = tokenizer.apply_chat_template([{'role': 'user', 'content': r['prompt']}], tokenize=False, add_generation_prompt=True)
        self.assertEqual(encoded['labels'][:len(prefix)], [-100] * len(prefix))
        self.assertEqual(encoded['labels'][len(prefix):], [ord(c) + 10 for c in r['solution']] + [2, 20])
        self.assertEqual(encoded['attention_mask'], [1] * len(encoded['input_ids']))
        with self.assertRaises(ValueError):
            encode_reference(ToyTokenizer(), r, 5)

    def test_template_boundary_mismatch_is_not_silently_mislabelled(self):
        class Broken(ToyTokenizer):
            def apply_chat_template(self, messages, **kwargs):
                return 'PREFIX' if len(messages) == 1 else 'CHANGED PREFIX ANSWER'
        with self.assertRaises(ValueError):
            encode_reference(Broken(), {'problem_id': 'p1', 'prompt': '', 'solution': 'code'}, 100)

    def test_merged_prompt_and_answer_newlines_preserve_all_code(self):
        class MergeNewlines(ToyTokenizer):
            def __call__(self, text, **kwargs):
                basic = super().__call__(text, **kwargs)
                boundary = text.index('\n\n')
                first = next(i for i, span in enumerate(basic['offset_mapping']) if span[0] == boundary)
                basic['input_ids'][first:first + 2] = [999]
                basic['offset_mapping'][first:first + 2] = [(boundary, boundary + 2)]
                return basic
        r = {'problem_id': 'p02413', 'prompt': 'Problem', 'solution': '\n#include <iostream>\nint main(){}\n'}
        tokenizer = MergeNewlines()
        full_text = tokenizer.apply_chat_template([{'role': 'user', 'content': r['prompt']},
                     {'role': 'assistant', 'content': r['solution']}], tokenize=False, add_generation_prompt=False)
        raw = tokenizer(full_text, add_special_tokens=False, return_offsets_mapping=True, truncation=False)
        encoded = encode_reference(tokenizer, r, 1000)
        self.assertEqual(encoded['input_ids'], raw['input_ids'])
        self.assertEqual(encoded['boundary_masked_tokens'], 1)
        self.assertEqual(encoded['labels'][encoded['input_ids'].index(999)], -100)
        self.assertIn(ord('#') + 10, encoded['labels'])
        self.assertIn(2, encoded['labels'])

    def test_nonwhitespace_boundary_overlap_is_rejected(self):
        class MergeCode(ToyTokenizer):
            def __call__(self, text, **kwargs):
                raw = super().__call__(text, **kwargs)
                boundary = text.index('\n#')
                first = next(i for i, span in enumerate(raw['offset_mapping']) if span[0] == boundary)
                raw['input_ids'][first:first + 2] = [999]
                raw['offset_mapping'][first:first + 2] = [(boundary, boundary + 2)]
                return raw
        with self.assertRaises(ValueError):
            encode_reference(MergeCode(), {'problem_id': 'p1', 'prompt': 'Problem', 'solution': '#include <iostream>'}, 1000)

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
