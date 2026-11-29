import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

from original_example_suite import extract_examples, digest, verified_cases, training_selection, load_suite
import json
import grpo_reward_worker as worker


class OriginalExamplesTests(unittest.TestCase):
    def test_all_examples_and_explanations(self):
        cases = extract_examples('Problem\nSample Input 1\n1\nSample Output 1\n2\n\nExplanation.\nSample Input 2\n3\nSample Output 2\n-1\n')
        self.assertEqual([c['output'] for c in cases], ['2\n', '-1\n'])
        with self.assertRaises(ValueError):
            extract_examples('Sample Input 1\n1\nSample Output 1\n2\nSample Input 2\n3')

    def test_original_number_gaps_and_explicit_empty_output(self):
        cases = extract_examples('Sample Input 1\nabc\nSample Output 1\nx\nSample Input 4\ndef\nSample Output4\nThe ouput should be empty.')
        self.assertEqual(cases[-1]['output'].strip(), '')
        self.assertEqual(cases[-1]['number'], 4)

    def test_training_never_selects_validation_or_unaudited(self):
        manifest = {'problems': {'a': {'split': 'training', 'status': 'ready'},
                    'b': {'split': 'validation', 'status': 'ready'},
                    'c': {'split': 'training', 'status': 'needs_review'}}}
        self.assertEqual(training_selection(manifest, 1, 42), ['a'])

    def test_extraction_only_audit_cannot_enable_training(self):
        with tempfile.TemporaryDirectory() as temp:
            path = Path(temp) / 'manifest.json'
            path.write_text(json.dumps({'protocol': 'all_original_examples_v2', 'human_checks_complete': False}))
            with self.assertRaises(ValueError):
                load_suite(path, Path(temp))

    def test_second_example_failure_receives_negative_reward(self):
        with tempfile.TemporaryDirectory() as temp:
            root = Path(temp)
            cases = []
            for n in [1, 2]:
                case = {'number': n}
                for field in ['input', 'output']:
                    path = root / f'{n}.{field}.txt'
                    path.write_text('1\n')
                    case[field + '_path'] = path.name
                    case[field + '_sha256'] = digest(path)
                cases.append(case)
            suite = {'problems': {'p1': {'status': 'ready', 'cases': cases}}}
            index = {'p1': {'time_limit': 2000, 'memory_limit': 262144}}
            with patch.object(worker, 'compile_source', return_value=(root / 'binary', {'status': 'compiled', 'weighted_instruction_count': 20})), \
                 patch.object(worker, 'run_once', side_effect=[{'status': 'sample_pass', 'wall_ms': 1}, {'status': 'sample_fail', 'wall_ms': 1}]):
                result = worker.score_completion('p1', 'int main(){}', root, root, index, {}, {}, root / 'manifest.json', suite)
            self.assertEqual(result['reward'], -1)
            self.assertEqual(result['tests_passed'], 1)
            self.assertEqual(result['tests_total'], 2)
            (root / cases[1]['input_path']).write_text('tampered')
            with self.assertRaises(ValueError):
                verified_cases(root, suite['problems']['p1'])


if __name__ == '__main__':
    unittest.main()
