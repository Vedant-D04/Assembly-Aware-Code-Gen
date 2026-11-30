#!/usr/bin/env python3
"""Full-training preflight and deterministic checkpoint validation orchestration."""
import argparse
import subprocess
import sys
from pathlib import Path

from grpo_reference_preflight import inputs, load, save, sha
from original_example_suite import load_suite, training_selection, verified_cases


def preflight(dataset_root, example_suite, expected_count):
    _, _, _, _, audit = inputs(dataset_root, 1, 42)
    suite = load_suite(example_suite, audit)
    selected = training_selection(suite, 0, 42)
    if len(selected) != expected_count:
        raise ValueError(f'Expected {expected_count} eligible training problems; found {len(selected)}. Inspect the changed audit.')
    for pid in selected:
        verified_cases(example_suite.parent, suite['problems'][pid])
    validation = load(audit / 'split_manifest.json')['validation']['problems']
    if set(selected) & set(validation):
        raise ValueError('Training/validation overlap')
    for pid in validation:
        if suite['problems'][pid]['split'] != 'validation':
            raise ValueError('Suite split differs from authoritative split manifest')
        verified_cases(example_suite.parent, suite['problems'][pid])
    print(f'Preflight passed: all {len(selected)} training and {len(validation)} validation suites verified; zero overlap; no GPU/model needed', flush=True)


def validate(args):
    run = args.run.resolve()
    training = run / 'training'
    metadata = load(training / 'smoke_metadata.json')
    if metadata['status'] != 'completed' or metadata.get('missing_training_ids'):
        raise ValueError('Do not validate a run presented as complete with incomplete training coverage')
    if metadata['host_worker']['example_suite_sha256'] != sha(args.example_suite):
        raise ValueError('Training/validation use different example suites')
    tools = Path(__file__).resolve().parent
    project = tools.parent
    validation_root = run / 'validation_checkpoints'
    validation_root.mkdir(exist_ok=False)
    def generate(output, method, adapter=None):
        command = ['bash', str(project / 'nyu_grpo_run.sh'), '--gpu', 'python', '-u',
                   str(tools / 'grpo_pilot_validation.py'), 'generate', '--dataset-root', str(args.dataset_root),
                   '--output', str(output), '--method', method, '--validation-count', '100']
        if adapter:
            command += ['--adapter', str(adapter)]
        subprocess.run(command, check=True)
    base_root = validation_root / 'base_generation'
    generate(base_root, 'base')
    checkpoints = [(f'step{step}', training / f'checkpoint-{step}') for step in [200, 400]]
    checkpoints += [('final', training / 'adapter')]
    summaries = {}
    for label, adapter in checkpoints:
        if not (adapter / 'adapter_model.safetensors').is_file():
            raise ValueError(f'Required checkpoint missing: {adapter}')
        pair = validation_root / label
        pair.mkdir()
        (pair / 'base').symlink_to((base_root / 'base').resolve(), target_is_directory=True)
        generate(pair, 'trained', adapter)
        output = pair / 'all_original_examples'
        subprocess.run([sys.executable, '-u', str(tools / 'recheck_original_examples.py'),
                        '--dataset-root', str(args.dataset_root), '--example-suite', str(args.example_suite),
                        '--validation-root', str(pair), '--output', str(output)], check=True)
        r = load(output / 'comparison_summary.json')
        summaries[label] = {k: v for k, v in r.items() if k != 'results'}
        save(validation_root / 'checkpoint_summary.json', summaries)
        print(f"{label}: {r['per_method']}; common={r['common_passing_count']}; mean reduction={r['mean_paired_instruction_reduction_percent']}", flush=True)
    print(f'Checkpoint comparisons: {validation_root / "checkpoint_summary.json"}', flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('phase', choices=['preflight', 'validate'])
    parser.add_argument('--dataset-root', type=Path, required=True)
    parser.add_argument('--example-suite', type=Path, required=True)
    parser.add_argument('--expected-count', type=int, default=538)
    parser.add_argument('--run', type=Path)
    args = parser.parse_args()
    args.dataset_root = args.dataset_root.resolve()
    args.example_suite = args.example_suite.resolve()
    preflight(args.dataset_root, args.example_suite, args.expected_count)
    if args.phase == 'validate':
        if args.run is None:
            parser.error('--run is required for validation')
        validate(args)


if __name__ == '__main__':
    main()
