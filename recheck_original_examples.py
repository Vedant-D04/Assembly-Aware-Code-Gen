#!/usr/bin/env python3
"""CPU-only recheck of saved base/trained sources; never overwrites historical results."""
import argparse
import math
import subprocess
import tempfile
from collections import Counter
from pathlib import Path

from grpo_reference_preflight import inputs, load, save, sha
from grpo_diagnostic import compile_source, run_once
from original_example_suite import load_suite, verified_cases


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--dataset-root', type=Path, required=True)
    parser.add_argument('--example-suite', type=Path, required=True)
    parser.add_argument('--validation-root', type=Path, required=True)
    parser.add_argument('--output', type=Path, required=True)
    args = parser.parse_args()
    root, suite_path = args.dataset_root.resolve(), args.example_suite.resolve()
    index, humans, _, meta, audit = inputs(root, 1, 42)
    suite = load_suite(suite_path, audit)
    compiler = subprocess.run(['g++', '--version'], capture_output=True, text=True, check=True).stdout.splitlines()[0]
    target = subprocess.run(['g++', '-dumpmachine'], capture_output=True, text=True, check=True).stdout.strip()
    if compiler != meta['compiler']['version'] or target != meta['compiler']['target']:
        raise ValueError('Use the audited NYU host compiler')
    args.output.mkdir(parents=True, exist_ok=False)
    records = []
    with tempfile.TemporaryDirectory(prefix='original-recheck-') as temporary:
        work = Path(temporary)
        selected = None
        for method in ['base', 'trained']:
            ids = load(args.validation_root / method / 'run_meta.json')['validation_ids']
            if selected is not None and ids != selected:
                raise ValueError('Base/trained selections differ')
            selected = ids
            for pid in ids:
                if suite['problems'][pid]['split'] != 'validation':
                    raise ValueError('Only validation sources may be checked by this command')
                result = {'method': method, 'problem_id': pid, 'status': 'suite_needs_review'}
                entry = suite['problems'][pid]
                if entry['status'] == 'ready':
                    cases = verified_cases(suite_path.parent, entry)
                    folder = args.validation_root / method / pid
                    record = load(folder / 'generation.json')
                    result.update(status=record['status'], generated_tokens=record['generated_tokens'])
                    if record['status'] == 'generated':
                        source = folder / 'solution.cpp'
                        if sha(source) != record['source_sha256']:
                            raise ValueError('Saved generated source changed')
                        binary, score = compile_source(source, work, 'candidate', meta['assembly']['weights'])
                        result.update(score)
                        if binary is not None:
                            checks = [dict(number=case['number'], **run_once(binary, case, suite_path.parent, work,
                                      float(index[pid]['time_limit']) / 1000,
                                      max(64, math.ceil(float(index[pid].get('memory_limit', 262144)) / 1024)))) for case in cases]
                            result.update(example_results=checks, tests_total=len(checks),
                                          tests_passed=sum(c['status'] == 'sample_pass' for c in checks),
                                          status='sample_pass' if all(c['status'] == 'sample_pass' for c in checks) else 'original_example_fail')
                records.append(result)
                summary = {'protocol': 'all_original_examples_v2', 'example_suite_sha256': sha(suite_path),
                           'results': records, 'per_method': {m: dict(Counter(r['status'] for r in records if r['method'] == m)) for m in ['base', 'trained']}}
                save(args.output / 'comparison_summary.json', summary)
                print(f"{method}/{pid}: {result['status']} ({result.get('tests_passed', 0)}/{result.get('tests_total', 0)})", flush=True)
    print(f"Saved {args.output / 'comparison_summary.json'}", flush=True)


if __name__ == '__main__':
    main()
