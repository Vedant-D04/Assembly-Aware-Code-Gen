#!/usr/bin/env python3
"""Extract only original statement examples; certify using the NYU host compiler."""
import argparse
import math
import subprocess
import tempfile
from collections import Counter
from pathlib import Path

from grpo_reference_preflight import inputs, load, safe_path, save, sha, SCORER_SHA
from grpo_diagnostic import compile_source, run_once
from original_example_suite import extract_examples, normalise


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--dataset-root', type=Path, required=True)
    parser.add_argument('--output', type=Path, required=True)
    parser.add_argument('--extract-only', action='store_true', help='Parser inspection only; cannot authorize training')
    args = parser.parse_args()
    root, output = args.dataset_root.resolve(), args.output.resolve()
    index, humans, _, meta, audit = inputs(root, 1, 42)
    splits = load(audit / 'split_manifest.json')
    split_by_id = {pid: name for name in ['training', 'validation', 'evaluation'] for pid in splits[name]['problems']}
    compiler = subprocess.run(['g++', '--version'], capture_output=True, text=True, check=True).stdout.splitlines()[0]
    target = subprocess.run(['g++', '-dumpmachine'], capture_output=True, text=True, check=True).stdout.strip()
    if not args.extract_only and (compiler != meta['compiler']['version'] or target != meta['compiler']['target']):
        raise ValueError('Run certification outside Singularity with the audited NYU host GCC')
    if sha(Path(__file__).with_name('step1c_weighted_asm.py')) != SCORER_SHA:
        raise ValueError('Scorer hash mismatch')
    output.mkdir(parents=True, exist_ok=False)
    manifest = {'protocol': 'all_original_examples_v2', 'human_checks_complete': False,
                'generated_tests_used': False, 'compiler': compiler, 'target': target,
                'audit_hashes': {p.name: sha(p) for p in audit.glob('*.json*')},
                'problems': {}, 'scope': 'All recoverable original statement examples, not hidden tests'}
    for name in ['human_references.csv']:
        manifest['audit_hashes'][name] = sha(audit / name)
    with tempfile.TemporaryDirectory(prefix='original-examples-') as temporary:
        work = Path(temporary)
        for number, (pid, row) in enumerate(sorted(index.items()), 1):
            entry = {'split': split_by_id[pid], 'status': 'needs_review', 'cases': [],
                     'human_source_sha256': humans[pid]['source_hash']}
            manifest['problems'][pid] = entry
            try:
                examples = extract_examples(row['problem_statement'])
                first = row['original_sample']
                if any(normalise(examples[0][key]) != normalise(safe_path(root, first[field]).read_text())
                       for key, field in [('input', 'input_path'), ('output', 'output_path')]):
                    raise ValueError('First extracted example differs from the audited native pair')
                directory = output / pid
                directory.mkdir()
                for example in examples:
                    case = {'number': example['number'], 'origin': example['origin']}
                    for key in ['input', 'output']:
                        path = directory / f"{example['number']}.{key}.txt"
                        path.write_text(example[key])
                        case[key + '_path'] = str(path.relative_to(output))
                        case[key + '_sha256'] = sha(path)
                    entry['cases'].append(case)
                entry['status'] = 'extracted_unverified'
                if not args.extract_only:
                    human = humans[pid]
                    source = safe_path(root, f"Project_CodeNet/data/{pid}/C++/{human['submission_id']}.cpp")
                    binary, score = compile_source(source, work, 'human', meta['assembly']['weights'])
                    if binary is None or score['weighted_instruction_count'] != float(human['weighted_instruction_count']):
                        raise ValueError('Human compilation/weighted score did not reproduce')
                    entry['human_checks'] = []
                    for case in entry['cases']:
                        result = run_once(binary, case, output, work, float(row['time_limit']) / 1000,
                                          max(64, math.ceil(float(row.get('memory_limit', 262144)) / 1024)))
                        entry['human_checks'].append({'number': case['number'], **result})
                    entry['status'] = 'ready' if all(c['status'] == 'sample_pass' for c in entry['human_checks']) else 'needs_review'
                    if entry['status'] != 'ready':
                        entry['reason'] = 'Human reference fails additional example; inspect extraction, checker or reference before use'
            except ValueError as exc:
                entry.update(status='needs_review', reason=str(exc))
            print(f"[{number}/{len(index)}] {pid}: {entry['status']}; examples={len(entry['cases'])}", flush=True)
            save(output / 'manifest.json', manifest)
    manifest['human_checks_complete'] = not args.extract_only
    manifest['status_counts'] = dict(Counter(r['status'] for r in manifest['problems'].values()))
    save(output / 'manifest.json', manifest)
    print(manifest['status_counts'], flush=True)
    print(f"Saved {output / 'manifest.json'}; generated tests excluded", flush=True)


if __name__ == '__main__':
    main()
