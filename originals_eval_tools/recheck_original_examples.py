#!/usr/bin/env python3
"""CPU-only recheck of saved base/trained sources; never overwrites historical results."""
import argparse
import math
import subprocess
import statistics
import tempfile
from collections import Counter
from pathlib import Path

from grpo_reference_preflight import inputs, load, save, sha
from grpo_diagnostic import compile_source, run_once
from original_example_suite import load_suite, verified_cases


def summarize_originals(records, suite_hash, include_cleanup=False):
    by_method = {method: {r['problem_id']: r for r in records if r['method'] == method}
                 for method in ['base', 'trained']}
    passing = {method: {pid for pid, row in rows.items() if row['status'] == 'sample_pass'}
               for method, rows in by_method.items()}
    common = sorted(passing['base'] & passing['trained'])
    reductions = [100 * (by_method['base'][pid]['weighted_instruction_count'] - by_method['trained'][pid]['weighted_instruction_count'])
                  / by_method['base'][pid]['weighted_instruction_count'] for pid in common]
    summary = {'protocol': 'all_original_examples_v2', 'example_suite_sha256': suite_hash,
            'results': records, 'per_method': {m: dict(Counter(r['status'] for r in records if r['method'] == m)) for m in ['base', 'trained']},
            'common_passing_ids': common, 'common_passing_count': len(common),
            'lost_passing_ids': sorted(passing['base'] - passing['trained']),
            'new_passing_ids': sorted(passing['trained'] - passing['base']),
            'mean_paired_instruction_reduction_percent': statistics.mean(reductions) if reductions else None,
            'median_paired_instruction_reduction_percent': statistics.median(reductions) if reductions else None,
            'comparison_scope': 'Instruction reduction conditional on both models passing every provided original example; not a general correctness guarantee'}
    if include_cleanup:
        pairs = {}
        for pid in common:
            a, b = (by_method[m][pid]['endl_cleanup'] for m in ('base', 'trained'))
            if a['status'] == b['status'] == 'sample_pass':
                pairs[pid] = {m: row['weighted_instruction_count'] for m, row in zip(('base', 'trained'), (a, b))}
        differences = [100 * (r['base'] - r['trained']) / r['base'] for r in pairs.values()]
        summary['endl_cleanup'] = {
            'paired_counts': pairs, 'matched_passes': len(pairs),
            'mean_reduction_percent': statistics.mean(differences) if differences else None,
            'median_reduction_percent': statistics.median(differences) if differences else None,
        }
    return summary


def check_examples(binary, cases, suite_root, work, problem):
    time_limit = float(problem['time_limit']) / 1000
    memory_mb = max(64, math.ceil(float(problem.get('memory_limit', 262144)) / 1024))
    return [dict(number=case['number'], **run_once(binary, case, suite_root, work, time_limit, memory_mb))
            for case in cases]


def check_endl_cleanup(source, original_score, cases, suite_root, work, problem, weights):
    from ablate_sampled_endl import replace_endl

    cleaned, edits = replace_endl(source.read_text())
    if not edits:
        return {**original_score, 'status': 'sample_pass', 'edits': 0}
    variant = work / 'cleaned.cpp'
    variant.write_text(cleaned)
    binary, score = compile_source(variant, work, 'cleaned', weights)
    if binary is None:
        return {**score, 'edits': edits}
    checks = check_examples(binary, cases, suite_root, work, problem)
    return {**score, 'edits': edits, 'example_results': checks,
            'status': 'sample_pass' if all(c['status'] == 'sample_pass' for c in checks) else 'original_example_fail'}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--dataset-root', type=Path, required=True)
    parser.add_argument('--example-suite', type=Path, required=True)
    parser.add_argument('--validation-root', type=Path, required=True)
    parser.add_argument('--output', type=Path, required=True)
    parser.add_argument('--endl-cleanup', action='store_true')
    parser.add_argument('--split', choices=['validation', 'evaluation'], default='validation')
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
    base_meta = load(args.validation_root / 'base/run_meta.json')
    trained_meta = load(args.validation_root / 'trained/run_meta.json')
    for generation_meta in (base_meta, trained_meta):
        if generation_meta.get('split', 'validation') != args.split:
            raise ValueError('Saved generation split differs from requested split')
        if args.split == 'evaluation':
            expected = sorted(load(audit / 'split_manifest.json')['evaluation']['problems'])
            if generation_meta['validation_ids'] != expected:
                raise ValueError('Held-out evaluation must include exactly the 100 reserved problems')
    for key in ['model', 'revision', 'seed', 'do_sample', 'max_new_tokens', 'precision', 'prompt', 'split_manifest_sha256', 'original_index_sha256', 'packages']:
        if base_meta[key] != trained_meta[key]:
            raise ValueError(f'Base/trained generation settings differ: {key}')
    with tempfile.TemporaryDirectory(prefix='original-recheck-') as temporary:
        work = Path(temporary)
        selected = None
        for method in ['base', 'trained']:
            ids = load(args.validation_root / method / 'run_meta.json')['validation_ids']
            if selected is not None and ids != selected:
                raise ValueError('Base/trained selections differ')
            selected = ids
            for pid in ids:
                if suite['problems'][pid]['split'] != args.split:
                    raise ValueError('Problem is outside the requested split')
                result = {'method': method, 'problem_id': pid, 'status': 'suite_needs_review'}
                entry = suite['problems'][pid]
                if entry['status'] == 'ready':
                    cases = verified_cases(suite_path.parent, entry)
                    folder = args.validation_root / method / pid
                    record = load(folder / 'generation.json')
                    result.update(status=record['status'], generated_tokens=record['generated_tokens'])
                    if 'total_generated_tokens' in record:
                        result['total_generated_tokens'] = record['total_generated_tokens']
                    if record['status'] == 'generated':
                        source = folder / 'solution.cpp'
                        if sha(source) != record['source_sha256']:
                            raise ValueError('Saved generated source changed')
                        binary, score = compile_source(source, work, 'candidate', meta['assembly']['weights'])
                        result.update(score)
                        if binary is not None:
                            checks = check_examples(binary, cases, suite_path.parent, work, index[pid])
                            result.update(example_results=checks, tests_total=len(checks),
                                          tests_passed=sum(c['status'] == 'sample_pass' for c in checks),
                                          status='sample_pass' if all(c['status'] == 'sample_pass' for c in checks) else 'original_example_fail')
                            if args.endl_cleanup and result['status'] == 'sample_pass':
                                result['endl_cleanup'] = check_endl_cleanup(
                                    source, score, cases, suite_path.parent, work, index[pid], meta['assembly']['weights'])
                records.append(result)
                summary = summarize_originals(records, sha(suite_path), args.endl_cleanup)
                save(args.output / 'comparison_summary.json', summary)
                print(f"{method}/{pid}: {result['status']} ({result.get('tests_passed', 0)}/{result.get('tests_total', 0)})", flush=True)
    print(f"Saved {args.output / 'comparison_summary.json'}", flush=True)


if __name__ == '__main__':
    main()
