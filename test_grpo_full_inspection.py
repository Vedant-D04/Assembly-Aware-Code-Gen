import unittest
import argparse
import json
import tempfile
import zipfile
from pathlib import Path
from contextlib import redirect_stdout
from io import StringIO

from inspect_grpo_full_run import analyse, inspect, sha


def passing(method, pid, count):
    return {'method': method, 'problem_id': pid, 'status': 'sample_pass', 'weighted_instruction_count': count,
            'generated_tokens': 100, 'tests_total': 2, 'tests_passed': 2}


class InspectionTests(unittest.TestCase):
    def summary(self):
        return {'protocol': 'all_original_examples_v2', 'results': [passing('base', 'p1', 100), passing('trained', 'p1', 70),
                passing('base', 'p2', 50), {'method': 'trained', 'problem_id': 'p2', 'status': 'compile_error'}],
                'mean_paired_instruction_reduction_percent': 30, 'median_paired_instruction_reduction_percent': 30}

    def test_conditional_reduction_and_lost_pass(self):
        r, _ = analyse(self.summary(), ['p1', 'p2'])
        self.assertEqual(r['base_passes'], 2)
        self.assertEqual(r['trained_passes'], 1)
        self.assertEqual(r['lost'], ['p2'])
        self.assertEqual(r['fewer_instructions'], 1)

    def test_incomplete_duplicate_and_changed_statistics_rejected(self):
        for change in ['missing', 'duplicate', 'statistics', 'test_coverage']:
            s = self.summary()
            if change == 'missing': s['results'].pop()
            elif change == 'duplicate': s['results'].append(s['results'][0])
            elif change == 'statistics': s['mean_paired_instruction_reduction_percent'] = 90
            else: s['results'][1]['tests_passed'] = 1
            with self.assertRaises(ValueError):
                analyse(s, ['p1', 'p2'])

    def test_saved_sources_and_failed_examples_export_without_execution(self):
        with tempfile.TemporaryDirectory() as temp:
            root = Path(temp)
            dataset = root / 'dataset'
            index = dataset / 'data/dataset_audit_nyu/original_sample_index.jsonl'
            index.parent.mkdir(parents=True)
            index.write_text('\n'.join(json.dumps({'problem_id': p, 'problem_statement': 'A test statement'}) for p in ['p1', 'p2']))
            suite_root = root / 'suite'
            suite_root.mkdir()
            suite = {'protocol': 'all_original_examples_v2', 'human_checks_complete': True,
                     'audit_hashes': {'original_sample_index.jsonl': sha(index)},
                     'problems': {p: {'split': 'validation', 'cases': []} for p in ['p1', 'p2']}}
            case = {'number': 2}
            for kind in ['input', 'output']:
                path = suite_root / (kind + '.txt')
                path.write_text('2\n')
                case[kind + '_path'], case[kind + '_sha256'] = path.name, sha(path)
            suite['problems']['p2']['cases'] = [case]
            suite_path = suite_root / 'manifest.json'
            suite_path.write_text(json.dumps(suite))
            run = root / 'run'
            pair = run / 'validation_checkpoints/final'
            summary = self.summary()
            summary['example_suite_sha256'] = sha(suite_path)
            summary['results'][-1].update(status='original_example_fail', example_results=[
                {'number': 2, 'status': 'sample_fail', 'actual_excerpt': '0\n', 'expected_excerpt': '2\n'}])
            for method in ['base', 'trained']:
                folder = pair / method
                folder.mkdir(parents=True)
                meta = {k: 'same' for k in ['model', 'revision', 'seed', 'do_sample', 'max_new_tokens', 'precision',
                                          'prompt', 'split_manifest_sha256', 'original_index_sha256', 'packages']}
                meta['validation_ids'] = ['p1', 'p2']
                (folder / 'run_meta.json').write_text(json.dumps(meta))
                for pid in ['p1', 'p2']:
                    program = folder / pid
                    program.mkdir()
                    source = program / 'solution.cpp'
                    source.write_text('int main(){return ' + ('0' if method == 'base' else '1') + ';}\n')
                    (program / 'generation.json').write_text(json.dumps({'status': 'generated', 'source_sha256': sha(source)}))
            evaluation = pair / 'all_original_examples'
            evaluation.mkdir()
            (evaluation / 'comparison_summary.json').write_text(json.dumps(summary))
            before = sha(pair / 'trained/p2/solution.cpp')
            with redirect_stdout(StringIO()):
                inspect(argparse.Namespace(run=run, output=root / 'review', example_suite=suite_path,
                                           dataset_root=dataset, checkpoints=['final']))
            self.assertEqual(sha(pair / 'trained/p2/solution.cpp'), before)
            self.assertEqual((root / 'review/final/p2/example2.input.txt').read_text(), '2\n')
            self.assertIn('Failing example', (root / 'review/final/DETAILS.txt').read_text())
            with zipfile.ZipFile(root / 'review.zip') as z:
                self.assertIn('review/final/p1/base.cpp', z.namelist())
                self.assertIsNone(z.testzip())


if __name__ == '__main__':
    unittest.main()
