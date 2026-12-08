#!/bin/bash
#SBATCH --job-name=qwen14b-local-patches
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=c12m85-a100-1
#SBATCH --gres=gpu:a100:1
#SBATCH --cpus-per-task=4
#SBATCH --mem=48G
#SBATCH --time=08:00:00
#SBATCH --output=logs/qwen14b-local-patches-%j.out
set -euo pipefail
cd "$SLURM_SUBMIT_DIR"
scratch="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
parent="$scratch/grpo/human-optimization-training"
rank="${1:?Supply completed seed-ranking job ID}"
scan="${2:?Supply completed region-scan job ID}"
count="${3:-0}"
edit_format="${4:-window}"
bash nyu_grpo_run.sh --gpu python -u human_opt_mining_tools/mine_local_optimization_patches.py generate \
    --dataset-root "$PWD/grpo_inputs" --example-suite "$scratch/grpo/original-examples-v2/manifest.json" \
    --seed-manifest "$parent/seeds-$rank/training/manifest.json" \
    --regions "$parent/scan-$scan/regions.json" --run "$parent/local-patches-$SLURM_JOB_ID" \
    --count "$count" --edit-format "$edit_format"
