#!/bin/bash
#SBATCH --job-name=qwen14b-pref-data
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=n2c48m24
#SBATCH --cpus-per-task=1
#SBATCH --mem=6G
#SBATCH --time=04:00:00
#SBATCH --output=logs/qwen14b-pref-data-%j.out
set -euo pipefail
cd "$SLURM_SUBMIT_DIR"
grpo="${SCRATCH:-/scratch/$(id -un)}/assembly-aware/grpo"
run="$grpo/assembly-preferences/pairs-$SLURM_JOB_ID"
python3 -u qwen14b_preference_tools/train_assembly_preferences.py prepare \
    --dataset-root "$PWD/grpo_inputs" --example-suite "$grpo/original-examples-v2/manifest.json" \
    --source "$grpo/runs/qwen14b-grpo538-assembly-53453" --run "$run"
echo "Complete: $run/mining_summary.json"
