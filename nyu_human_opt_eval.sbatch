#!/bin/bash
#SBATCH --job-name=human-opt-eval
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=n2c48m24
#SBATCH --cpus-per-task=1
#SBATCH --mem=8G
#SBATCH --time=04:00:00
#SBATCH --output=logs/human-opt-eval-%j.out
set -euo pipefail
cd "$SLURM_SUBMIT_DIR"
scratch="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
parent="$scratch/grpo/human-optimization-training"
python3 -u human_opt_train_tools/human_optimization_training.py evaluate \
    --dataset-root "$PWD/grpo_inputs" --example-suite "$scratch/grpo/original-examples-v2/manifest.json" \
    --seeds "$parent/seeds-${1:?Supply seed job ID}" --run "$parent/run-${2:?Supply GPU job ID}"
