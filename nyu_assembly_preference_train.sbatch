#!/bin/bash
#SBATCH --job-name=qwen14b-pref-train
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=c12m85-a100-1
#SBATCH --gres=gpu:a100:1
#SBATCH --cpus-per-task=4
#SBATCH --mem=60G
#SBATCH --time=08:00:00
#SBATCH --output=logs/qwen14b-pref-train-%j.out
set -euo pipefail
cd "$SLURM_SUBMIT_DIR"
grpo="${SCRATCH:-/scratch/$(id -un)}/assembly-aware/grpo"
run="$grpo/assembly-preferences/pairs-${1:?Supply collection job ID}"
tools="$PWD/qwen14b_preference_tools"
suite="$grpo/original-examples-v2/manifest.json"
source="$grpo/runs/qwen14b-grpo538-assembly-53453"
common=(--dataset-root "$PWD/grpo_inputs" --example-suite "$suite")
model=(--model Qwen/Qwen2.5-Coder-14B-Instruct --revision aedcc2d42b622764e023cf882b6652e646b95671)
echo "Preference training and evaluation: $run"
bash nyu_grpo_run.sh --gpu python -u "$tools/train_assembly_preferences.py" train \
    "${common[@]}" --source "$source" --run "$run"
bash nyu_grpo_run.sh --gpu python -u "$tools/grpo_pilot_validation.py" generate \
    --dataset-root "$PWD/grpo_inputs" "${model[@]}" --validation-count 100 \
    --output "$run/validation" --method trained --adapter "$run/training/adapter"

baseline="${SCRATCH:-/scratch/$(id -un)}/assembly-aware/sft/runs/qwen14b-human538-51740-r0/validation_checkpoints/base_generation/base"
compare() {
    local name=$1 left=$2
    local pair="$run/comparisons/$name"
    mkdir -p "$pair"
    ln -s "$left" "$pair/base"
    ln -s "$run/validation/trained" "$pair/trained"
    python3 -u "$tools/recheck_original_examples.py" "${common[@]}" --endl-cleanup \
        --validation-root "$pair" --output "$pair/evaluation"
}
compare original-vs-preference "$baseline"
compare assembly-grpo-vs-preference "$source/validation/trained"
timing="$run/timing-inputs/comparisons"
mkdir -p "$timing"
ln -s "$grpo/reviews/qwen14b-grpo538-53454/comparisons/base-vs-full-reward" "$timing/base-vs-correctness"
ln -s "$run/comparisons/original-vs-preference" "$timing/base-vs-full-reward"
python3 -u "$tools/benchmark_grpo_runtime.py" "${common[@]}" --run "$run/timing-inputs" --output "$run/runtime"
python3 - "$run" <<'PY'
import json
import sys
from pathlib import Path
run = Path(sys.argv[1])
summary = {'training': json.loads((run / 'training/dpo_summary.json').read_text()), 'validation': {}}
for pair in sorted((run / 'comparisons').iterdir()):
    result = json.loads((pair / 'evaluation/comparison_summary.json').read_text())
    summary['validation'][pair.name] = {key: result[key] for key in (
        'per_method', 'common_passing_count', 'new_passing_ids', 'lost_passing_ids', 'endl_cleanup')}
    print(pair.name, result['per_method'], 'cleanup shared passes', result['endl_cleanup']['matched_passes'],
          'cleaned mean count reduction (%)', result['endl_cleanup']['mean_reduction_percent'])
runtime = json.loads((run / 'runtime/summary.json').read_text())
alias = {'base': 'original', 'correctness': 'assembly_grpo', 'full_reward': 'preference', 'human': 'human'}
summary['runtime_comparisons'] = {
    '_vs_'.join(alias[m] for m in key.split('_vs_')): value for key, value in runtime['comparisons'].items()
}
(run / 'summary.json').write_text(json.dumps(summary, indent=2) + '\n')
PY
echo "Complete: $run/summary.json"
