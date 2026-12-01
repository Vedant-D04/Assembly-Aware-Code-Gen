#!/usr/bin/env python3
"""Controlled output-cleanup comparison on saved matched validation passes."""
import argparse
import csv
import math
import re
import statistics
import subprocess
import sys
import tempfile
from pathlib import Path

tools_directory = Path(__file__).resolve().parent / 'grpo_tools'
if tools_directory.is_dir():
    sys.path.insert(0, str(tools_directory))

from grpo_reference_preflight import inputs, load, save, sha, SCORER_SHA
from grpo_diagnostic import compile_source, run_once
from original_example_suite import load_suite, verified_cases
from step1c_weighted_asm import FLAGS


def cleanup_endl(source, preserve_newline=False):
    # Deliberately restricted to this reviewed subset's simple cout expressions.
    # This is not a general C++ source rewriting utility.
    replacement = " << '\\n'" if preserve_newline else ''
    result, count = re.subn(r'\s*<<\s*(?:std::)?endl\b', lambda _: replacement, source)
    if not count:
        raise ValueError('Expected endl insertions in the reviewed base program')
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--run', type=Path, required=True)
    parser.add_argument('--dataset-root', type=Path, required=True)
    parser.add_argument('--example-suite', type=Path, required=True)
    parser.add_argument('--output', type=Path, required=True)
    args = parser.parse_args()
    root, output = args.dataset_root.resolve(), args.output.resolve()
    index, _, _, meta, audit = inputs(root, 1, 42)
    suite_path = args.example_suite.resolve()
    suite = load_suite(suite_path, audit)
    compiler = subprocess.run(['g++', '--version'], capture_output=True, text=True, check=True).stdout.splitlines()[0]
    target = subprocess.run(['g++', '-dumpmachine'], capture_output=True, text=True, check=True).stdout.strip()
    if compiler != meta['compiler']['version'] or target != meta['compiler']['target']:
        raise ValueError('Use the audited NYU host GCC, outside Singularity')
    import step1c_weighted_asm as scorer
    if sha(Path(scorer.__file__)) != SCORER_SHA:
        raise ValueError('Scorer hash mismatch')
    pair = args.run.resolve() / 'validation_checkpoints/final'
    comparison = load(pair / 'all_original_examples/comparison_summary.json')
    if comparison.get('protocol') != 'all_original_examples_v2' or comparison['example_suite_sha256'] != sha(suite_path):
        raise ValueError('Comparison and example suite differ')
    rows = {(r['method'], r['problem_id']): r for r in comparison['results']}
    selected = comparison['common_passing_ids']
    expected_ids = {'p02256', 'p02765', 'p02812', 'p02836', 'p03086', 'p03219', 'p03501', 'p03631'}
    if len(selected) != 8 or set(selected) != expected_ids:
        raise ValueError('This cleanup comparison is restricted to the eight reviewed final-checkpoint pairs')
    output.mkdir(parents=True, exist_ok=False)
    result = {'scope': 'controlled_output_cleanup_on_eight_reviewed_validation_pairs', 'compiler': compiler,
              'target': target, 'flags': FLAGS, 'weights': meta['assembly']['weights'],
              'example_suite_sha256': sha(suite_path), 'script_sha256': sha(Path(__file__)),
              'official_model_outputs_modified': False, 'new_training': False, 'problems': []}
    with tempfile.TemporaryDirectory(prefix='grpo-endl-comparison-') as temporary:
        work = Path(temporary)
        for pid in selected:
            if suite['problems'][pid]['split'] != 'validation':
                raise ValueError('Non-validation ID requested')
            cases = verified_cases(suite_path.parent, suite['problems'][pid])
            programs = {}
            for method in ['base', 'trained']:
                source = pair / method / pid / 'solution.cpp'
                generation = load(pair / method / pid / 'generation.json')
                if sha(source) != generation['source_sha256'] or rows[method, pid]['status'] != 'sample_pass':
                    raise ValueError('Source changed or pair does not pass')
                programs[method] = source.read_text()
            variants = {'base_original': programs['base'], 'base_no_endl': cleanup_endl(programs['base']),
                        'base_newline': cleanup_endl(programs['base'], True), 'trained_original': programs['trained']}
            folder = output / pid
            folder.mkdir()
            record = {'problem_id': pid, 'variants': {}}
            for label, text in variants.items():
                source = folder / (label + '.cpp')
                source.write_text(text)
                binary, score = compile_source(source, work, label, meta['assembly']['weights'])
                if binary is None:
                    raise RuntimeError(f'Unexpected compilation failure {pid}/{label}: {score}')
                expected = rows['base' if label == 'base_original' else 'trained', pid]['weighted_instruction_count']
                if label in ['base_original', 'trained_original'] and score['weighted_instruction_count'] != expected:
                    raise ValueError(f'Original weighted score did not reproduce: {pid}/{label}')
                checks = [dict(number=c['number'], **run_once(binary, c, suite_path.parent, work,
                          float(index[pid]['time_limit']) / 1000,
                          max(64, math.ceil(float(index[pid].get('memory_limit', 262144)) / 1024)))) for c in cases]
                record['variants'][label] = {**score, 'source_sha256': sha(source), 'example_results': checks}
                if not all(c['status'] == 'sample_pass' for c in checks):
                    save(folder / 'failed_variant.json', record)
                    raise ValueError(f'Variant failed an original example: {pid}/{label}; stop rather than compare incorrect programs')
            scores = {k: v['weighted_instruction_count'] for k, v in record['variants'].items()}
            record.update(base_count=scores['base_original'], simple_cleanup_count=scores['base_no_endl'],
                          newline_preserving_count=scores['base_newline'], trained_count=scores['trained_original'],
                          original_reduction_percent=100 * (scores['base_original'] - scores['trained_original']) / scores['base_original'],
                          residual_reduction_vs_cleanup_percent=100 * (scores['base_no_endl'] - scores['trained_original']) / scores['base_no_endl'])
            result['problems'].append(record)
            save(output / 'summary.json', result)
            print(f"{pid}: base {scores['base_original']:g}; simple cleanup {scores['base_no_endl']:g}; newline-preserving cleanup {scores['base_newline']:g}; trained {scores['trained_original']:g}; residual reduction {record['residual_reduction_vs_cleanup_percent']:.2f}%", flush=True)
    residual = [r['residual_reduction_vs_cleanup_percent'] for r in result['problems']]
    result.update(mean_residual_reduction_percent=statistics.mean(residual), median_residual_reduction_percent=statistics.median(residual),
                  trained_lower_than_cleanup=sum(r['trained_count'] < r['simple_cleanup_count'] for r in result['problems']),
                  trained_equal_to_cleanup=sum(r['trained_count'] == r['simple_cleanup_count'] for r in result['problems']),
                  trained_higher_than_cleanup=sum(r['trained_count'] > r['simple_cleanup_count'] for r in result['problems']),
                  interpretation='Residual gains compare trained outputs to base outputs after a deterministic cleanup; not a runtime speedup or a corrected official accuracy score')
    save(output / 'summary.json', result)
    with (output / 'counts.csv').open('w', newline='') as handle:
        fields = ['problem_id', 'base_count', 'simple_cleanup_count', 'newline_preserving_count', 'trained_count',
                  'original_reduction_percent', 'residual_reduction_vs_cleanup_percent']
        writer = csv.DictWriter(handle, fieldnames=fields)
        writer.writeheader()
        writer.writerows({k: r[k] for k in fields} for r in result['problems'])
    print(f"Residual mean: {result['mean_residual_reduction_percent']:.2f}%; median: {result['median_residual_reduction_percent']:.2f}%", flush=True)
    print(f"Trained vs cleanup: lower {result['trained_lower_than_cleanup']}, equal {result['trained_equal_to_cleanup']}, higher {result['trained_higher_than_cleanup']}", flush=True)
    print(f'Saved {output / "summary.json"}; model outputs and official results unchanged', flush=True)


if __name__ == '__main__':
    main()
