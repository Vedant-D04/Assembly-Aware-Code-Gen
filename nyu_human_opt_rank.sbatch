#!/bin/bash
#SBATCH --job-name=human-opt-rank
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=n2c48m24
#SBATCH --cpus-per-task=1
#SBATCH --mem=8G
#SBATCH --time=06:00:00
#SBATCH --output=logs/human-opt-rank-%j.out
set -euo pipefail
cd "$SLURM_SUBMIT_DIR"
scratch="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
run="$scratch/grpo/human-optimization-training/seeds-$SLURM_JOB_ID"
python3 -u human_opt_train_tools/human_optimization_training.py rank \
    --dataset-root "$PWD/grpo_inputs" --example-suite "$scratch/grpo/original-examples-v2/manifest.json" \
    --shortlist "$PWD/human_opt_shortlist" --run "$run"
