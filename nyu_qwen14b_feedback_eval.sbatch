#!/bin/bash
#SBATCH --job-name=qwen14b-feedback-eval
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=n2c48m24
#SBATCH --cpus-per-task=1
#SBATCH --mem=8G
#SBATCH --time=04:00:00
#SBATCH --output=logs/qwen14b-feedback-eval-%j.out
set -euo pipefail
cd "$SLURM_SUBMIT_DIR"
scratch="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
source="$scratch/grpo/feedback/qwen14b-${1:?Supply generation job ID}"
run="$source/evaluation-$SLURM_JOB_ID"
tools="$PWD/qwen14b_feedback_tools"
common=(--dataset-root "$PWD/grpo_inputs" --example-suite "$scratch/grpo/original-examples-v2/manifest.json")
mkdir "$run"
compare() {
    local name=$1 left=$2 right=$3
    local pair="$run/comparisons/$name"
    mkdir -p "$pair"
    ln -s "$left" "$pair/base"
    ln -s "$right" "$pair/trained"
    python3 -u "$tools/recheck_original_examples.py" "${common[@]}" --endl-cleanup \
        --validation-root "$pair" --output "$pair/evaluation"
}
compare first-vs-retry "$source/first-validation/base" "$source/retry/base"
compare base-vs-correctness "$source/retry/base" "$source/feedback/base"
compare base-vs-full-reward "$source/retry/base" "$source/feedback-rl/trained"
compare correctness-vs-full-reward "$source/feedback/base" "$source/feedback-rl/trained"
python3 -u "$tools/benchmark_grpo_runtime.py" "${common[@]}" --run "$run" --output "$run/runtime"
python3 - "$run" <<'PY'
import json
import sys
from pathlib import Path

run = Path(sys.argv[1])
names = {'first-vs-retry': 'first_vs_retry', 'base-vs-correctness': 'retry_vs_feedback',
         'base-vs-full-reward': 'retry_vs_feedback_rl', 'correctness-vs-full-reward': 'feedback_vs_feedback_rl'}
training = json.loads((run.parent / 'training/smoke_metadata.json').read_text())
summary = {'training': {key: training[key] for key in (
    'status', 'optimizer_steps', 'seen_training_problems', 'candidates_scored',
    'adapter_parameters_changed', 'warning', 'max_gpu_memory_allocated_gib')}}
print('Revision training:', summary['training'])
for name, label in names.items():
    report = json.loads((run / 'comparisons' / name / 'evaluation/comparison_summary.json').read_text())
    summary[label] = {key: report[key] for key in (
        'per_method', 'common_passing_count', 'new_passing_ids', 'lost_passing_ids',
        'mean_paired_instruction_reduction_percent', 'endl_cleanup')}
    summary[label]['total_generated_tokens'] = {
        method: sum(r.get('total_generated_tokens', r.get('generated_tokens', 0)) for r in report['results']
                    if r['method'] == method) for method in ('base', 'trained')}
    print(label, report['per_method'], 'matched passes', report['common_passing_count'],
          'cleaned mean count reduction (%)', report['endl_cleanup']['mean_reduction_percent'],
          'generated tokens across both attempts', summary[label]['total_generated_tokens'])
runtime = json.loads((run / 'runtime/summary.json').read_text())
alias = {'base': 'retry', 'correctness': 'feedback', 'full_reward': 'feedback_rl', 'human': 'human'}
summary['runtime_comparisons'] = {
    '_vs_'.join(alias[m] for m in key.split('_vs_')): value for key, value in runtime['comparisons'].items()
}
summary['same_binary_control'] = runtime['same_binary_control']
(run / 'summary.json').write_text(json.dumps(summary, indent=2) + '\n')
PY
echo "Complete: $run/summary.json"
