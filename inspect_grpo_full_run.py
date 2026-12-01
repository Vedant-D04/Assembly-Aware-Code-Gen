#!/usr/bin/env python3
"""Inspect saved all-original-example validation; do not execute or alter programs."""
import argparse
import csv
import difflib
import hashlib
import json
import math
import shutil
import statistics
import zipfile
from pathlib import Path


def read(path):
    return json.loads(path.read_text())


def sha(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def safe(root, relative):
    if Path(relative).is_absolute() or '..' in Path(relative).parts:
        raise ValueError('Unsafe relative path')
    path = (root / relative).resolve()
    path.relative_to(root.resolve())
    return path


def analyse(summary, selected):
    if summary.get('protocol') != 'all_original_examples_v2':
        raise ValueError('Expected an all-original-example comparison')
    if not selected or len(set(selected)) != len(selected):
        raise ValueError('Empty or duplicate selection')
    rows = summary['results']
    lookup = {(r['method'], r['problem_id']): r for r in rows}
    expected = {(method, pid) for method in ['base', 'trained'] for pid in selected}
    if len(rows) != len(lookup) or set(lookup) != expected:
        raise ValueError('Incomplete, duplicate or unexpected comparison rows')
    common, lost, gained = [], [], []
    for pid in selected:
        a, b = lookup['base', pid], lookup['trained', pid]
        old_pass, new_pass = a['status'] == 'sample_pass', b['status'] == 'sample_pass'
        if old_pass and new_pass:
            for row in [a, b]:
                count = row['weighted_instruction_count']
                if isinstance(count, bool) or not isinstance(count, (int, float)) or not math.isfinite(count) or count <= 0:
                    raise ValueError(f'Invalid weighted count: {pid}')
                if row.get('tests_total', 0) < 1 or row.get('tests_passed') != row['tests_total']:
                    raise ValueError(f'Passing record lacks complete example coverage: {pid}')
            common.append({'problem_id': pid, 'base_count': a['weighted_instruction_count'],
                           'trained_count': b['weighted_instruction_count'],
                           'reduction_percent': 100 * (a['weighted_instruction_count'] - b['weighted_instruction_count']) / a['weighted_instruction_count'],
                           'base_tokens': a['generated_tokens'], 'trained_tokens': b['generated_tokens']})
        elif old_pass:
            lost.append(pid)
        elif new_pass:
            gained.append(pid)
    reductions = [r['reduction_percent'] for r in common]
    result = {'selected': len(selected), 'base_passes': len(common) + len(lost), 'trained_passes': len(common) + len(gained),
              'common': common, 'lost': lost, 'gained': gained,
              'fewer_instructions': sum(r['trained_count'] < r['base_count'] for r in common),
              'unchanged_instructions': sum(r['trained_count'] == r['base_count'] for r in common),
              'more_instructions': sum(r['trained_count'] > r['base_count'] for r in common),
              'mean_reduction_percent': statistics.mean(reductions) if reductions else None,
              'median_reduction_percent': statistics.median(reductions) if reductions else None}
    for key, value in [('mean_paired_instruction_reduction_percent', result['mean_reduction_percent']),
                       ('median_paired_instruction_reduction_percent', result['median_reduction_percent'])]:
        stored = summary.get(key)
        if (value is None) != (stored is None) or (value is not None and not math.isclose(value, stored, abs_tol=1e-8)):
            raise ValueError(f'Stored and recomputed statistics differ: {key}')
    return result, lookup


def inspect(args):
    run, output, suite_path = args.run.resolve(), args.output.resolve(), args.example_suite.resolve()
    suite = read(suite_path)
    if suite.get('protocol') != 'all_original_examples_v2' or not suite.get('human_checks_complete'):
        raise ValueError('Completed all-original-example audit required')
    index_path = args.dataset_root / 'data/dataset_audit_nyu/original_sample_index.jsonl'
    if sha(index_path) != suite['audit_hashes']['original_sample_index.jsonl']:
        raise ValueError('Statement index differs from the audited dataset')
    index = {r['problem_id']: r for r in (json.loads(line) for line in index_path.read_text().splitlines() if line.strip())}
    archive = output.with_name(output.name + '.zip')
    if output.exists() or archive.exists():
        raise ValueError('Use a new output name; existing reports are never overwritten')
    # Validate every requested summary before creating the report directory.
    prepared = []
    for label in args.checkpoints:
        pair = run / 'validation_checkpoints' / label
        summary_path = pair / 'all_original_examples/comparison_summary.json'
        summary = read(summary_path)
        if summary['example_suite_sha256'] != sha(suite_path):
            raise ValueError('Evaluation and inspection use different suites')
        base_meta, trained_meta = read(pair / 'base/run_meta.json'), read(pair / 'trained/run_meta.json')
        if base_meta['validation_ids'] != trained_meta['validation_ids']:
            raise ValueError('Generation selections differ')
        for key in ['model', 'revision', 'seed', 'do_sample', 'max_new_tokens', 'precision', 'prompt', 'split_manifest_sha256', 'original_index_sha256', 'packages']:
            if base_meta[key] != trained_meta[key]:
                raise ValueError(f'Generation metadata differs: {key}')
        selected = base_meta['validation_ids']
        if any(suite['problems'][pid]['split'] != 'validation' for pid in selected):
            raise ValueError('Inspection is restricted to validation problems')
        result, lookup = analyse(summary, selected)
        prepared.append((label, pair, summary_path, result, lookup))
    output.mkdir(parents=True)
    all_results = {}
    for label, pair, summary_path, result, lookup in prepared:
        folder = output / label
        folder.mkdir()
        shutil.copyfile(summary_path, folder / 'comparison_summary.json')
        all_results[label] = result
        lines = [f'CHECKPOINT {label}', f"Pass all original examples: base {result['base_passes']}/{result['selected']}; trained {result['trained_passes']}/{result['selected']}",
                 f"Matched pairs: {len(result['common'])}; fewer {result['fewer_instructions']}; unchanged {result['unchanged_instructions']}; more {result['more_instructions']}",
                 f"Mean reduction: {result['mean_reduction_percent']}; median: {result['median_reduction_percent']}",
                 f"Lost passes: {result['lost']}; new passes: {result['gained']}"]
        print('\n'.join(lines), flush=True)
        with (folder / 'matched_counts.csv').open('w', newline='') as handle:
            fields = ['problem_id', 'base_count', 'trained_count', 'reduction_percent', 'base_tokens', 'trained_tokens']
            writer = csv.DictWriter(handle, fieldnames=fields)
            writer.writeheader()
            writer.writerows(sorted(result['common'], key=lambda r: -r['reduction_percent']))
        for row in sorted(result['common'], key=lambda r: -r['reduction_percent']):
            print(f"{row['problem_id']}: {row['base_count']:g} -> {row['trained_count']:g}; reduction {row['reduction_percent']:.2f}%; tokens {row['base_tokens']} -> {row['trained_tokens']}", flush=True)
        focus = sorted({r['problem_id'] for r in result['common']} | set(result['lost']) | set(result['gained']))
        for pid in focus:
            destination = folder / pid
            destination.mkdir()
            (destination / 'statement.txt').write_text(index[pid]['problem_statement'])
            entry = suite['problems'][pid]
            cases = {c['number']: c for c in entry['cases']}
            programs = {}
            lines.append(f'\nPROBLEM {pid}')
            for method in ['base', 'trained']:
                row = lookup[method, pid]
                generation = read(pair / method / pid / 'generation.json')
                (destination / f'{method}.evaluation.json').write_text(json.dumps(row, indent=2) + '\n')
                (destination / f'{method}.generation.json').write_text(json.dumps(generation, indent=2) + '\n')
                source = pair / method / pid / 'solution.cpp'
                if generation['status'] == 'generated':
                    if not source.exists() or sha(source) != generation['source_sha256']:
                        raise ValueError(f'Saved source changed or missing: {method}/{pid}')
                    programs[method] = source.read_text()
                    (destination / f'{method}.cpp').write_text(programs[method])
                lines.append(f"{method}: {row['status']}; count={row.get('weighted_instruction_count')}; tests={row.get('tests_passed')}/{row.get('tests_total')}")
                if row.get('compiler_error'):
                    lines.append(row['compiler_error'])
                for checked in row.get('example_results', []):
                    if checked['status'] == 'sample_pass':
                        continue
                    case = cases[checked['number']]
                    lines.append('Failing example: ' + json.dumps(checked, ensure_ascii=False))
                    for kind in ['input', 'output']:
                        path = safe(suite_path.parent, case[kind + '_path'])
                        if sha(path) != case[kind + '_sha256']:
                            raise ValueError('Example file changed since audit')
                        target = destination / f"example{case['number']}.{kind}.txt"
                        if not target.exists():
                            shutil.copyfile(path, target)
                        lines.append(f'{kind} (first 1500 chars): ' + repr(path.read_text(errors='replace')[:1500]))
            if set(programs) == {'base', 'trained'}:
                diff = '\n'.join(difflib.unified_diff(programs['base'].splitlines(), programs['trained'].splitlines(),
                                 fromfile=f'{pid}/base.cpp', tofile=f'{pid}/trained.cpp', lineterm=''))
                (destination / 'source.diff').write_text(diff + '\n')
                lines.append(diff or '[Sources identical; do not attribute score changes to a code optimization without further checks.]')
        lines.append('\nStatic inspection material only. No programs executed or repaired. All-example passing is not proof of general correctness. No runtime speedup inferred. Counts alone do not establish why code changed.')
        (folder / 'DETAILS.txt').write_text('\n'.join(lines) + '\n')
    (output / 'inspection_summary.json').write_text(json.dumps(all_results, indent=2) + '\n')
    (output / 'README.txt').write_text('Review package: source code, statements, source diffs, saved evaluation records and failing original examples. Keep this data package out of Git. Nothing was executed or modified in the source run.\n')
    with zipfile.ZipFile(archive, 'w', zipfile.ZIP_DEFLATED) as z:
        for path in sorted(output.rglob('*')):
            if path.is_file():
                z.write(path, str(Path(output.name) / path.relative_to(output)))
    print(f'Full details: {output}', flush=True)
    print(f'Download this review bundle: {archive}', flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--run', type=Path, required=True)
    parser.add_argument('--dataset-root', type=Path, required=True)
    parser.add_argument('--example-suite', type=Path, required=True)
    parser.add_argument('--output', type=Path, required=True)
    parser.add_argument('--checkpoints', nargs='+', choices=['step200', 'step400', 'final'], default=['final'])
    args = parser.parse_args()
    if len(set(args.checkpoints)) != len(args.checkpoints):
        parser.error('Repeated checkpoint names')
    inspect(args)


if __name__ == '__main__':
    main()
