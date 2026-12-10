import unittest
from step6_qwen15b_originals_recheck import summarize, METHODS


def row(method, pid='p00001', status='sample_pass', score=100, cleanup=None):
    r = dict(method=method, problem_id=pid, status=status,
             historical_status='correct', weighted_instruction_count=score,
             tokens=dict(input_tokens=10, generated_tokens=20, model_calls=1, skipped_prompt_tokens=0))
    if cleanup is not None:
        r['endl_cleanup'] = dict(status='sample_pass', weighted_instruction_count=cleanup)
    return r


class SummaryTests(unittest.TestCase):
    def test_matched_reduction(self):
        s = summarize([row('standard'), row('assembly_aware', score=80), row('iterative', score=120)], ['p00001'])
        self.assertEqual(s['comparisons']['assembly_aware']['raw']['mean_percent'], 20)
        self.assertEqual(s['comparisons']['iterative']['raw']['mean_percent'], -20)
        self.assertEqual(s['common_passing_ids'], ['p00001'])

    def test_failed_excluded(self):
        s = summarize([row('standard'), row('assembly_aware', status='original_example_fail', score=1)], ['p00001'])
        self.assertEqual(s['comparisons']['assembly_aware']['raw']['count'], 0)
        self.assertIsNone(s['comparisons']['assembly_aware']['raw']['mean_percent'])
        self.assertEqual(s['common_passing_ids'], [])

    def test_uncertified_denominator(self):
        s = summarize([row('standard'), row('standard', 'p00002', 'suite_needs_review'), row('standard', 'p00003', 'compile_error')], ['p00001','p00002','p00003'])
        m = s['methods']['standard']
        self.assertEqual(m['certified_problems'], 2)
        self.assertEqual(m['pass_rate_certified'], .5)
        self.assertEqual(m['statuses']['suite_needs_review'], 1)

    def test_cleanup_matched_cohort(self):
        rows = [row('standard', cleanup=80), row('assembly_aware', score=60, cleanup=60), row('standard','p00002'), row('assembly_aware','p00002',score=100)]
        c = summarize(rows,['p00001','p00002'])['comparisons']['assembly_aware']
        self.assertEqual(c['raw']['count'], 2)
        self.assertEqual(c['raw']['mean_percent'],20)
        self.assertEqual(c['raw_on_cleanup_cohort']['mean_percent'],40)
        self.assertEqual(c['cleanup']['mean_percent'],25)

    def test_failed_cleanup_excluded(self):
        a = row('standard', cleanup=80)
        b = row('iterative', cleanup=50)
        b['endl_cleanup']['status']='original_example_fail'
        c = summarize([a,b],['p00001'])['comparisons']['iterative']
        self.assertEqual(c['raw']['count'],1)
        self.assertEqual(c['cleanup']['count'],0)

    def test_tokens_include_failures(self):
        s = summarize([row('standard'), row('standard','p00002','compile_error')],['p00001','p00002'])
        self.assertEqual(s['methods']['standard']['tokens']['generated_tokens'],40)
        self.assertEqual(s['methods']['standard']['tokens']['model_calls'],2)

    def test_empty_and_partial(self):
        s = summarize([],['p00001'])
        self.assertEqual(s['expected'],3)
        self.assertEqual(s['recorded'],0)
        for m in METHODS:
            self.assertIsNone(s['methods'][m]['pass_rate_certified'])
        self.assertEqual(s['common_passing_ids'],[])


if __name__ == '__main__':
    unittest.main()
