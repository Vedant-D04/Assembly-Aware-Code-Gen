#!/bin/bash
#SBATCH --job-name=verify-local-patches
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=n2c48m24
#SBATCH --cpus-per-task=1
#SBATCH --mem=8G
#SBATCH --time=06:00:00
#SBATCH --output=logs/verify-local-patches-%j.out
set -euo pipefail
cd "$SLURM_SUBMIT_DIR"
scratch="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
parent="$scratch/grpo/human-optimization-training"
rank="${1:?Supply completed seed-ranking job ID}"
scan="${2:?Supply completed region-scan job ID}"
generation="${3:?Supply patch generation job ID}"
count="${4:-0}"
edit_format="${5:-window}"
python3 -u human_opt_mining_tools/mine_local_optimization_patches.py evaluate \
    --dataset-root "$PWD/grpo_inputs" --example-suite "$scratch/grpo/original-examples-v2/manifest.json" \
    --seed-manifest "$parent/seeds-$rank/training/manifest.json" \
    --regions "$parent/scan-$scan/regions.json" --run "$parent/local-patches-$generation" \
    --count "$count" --edit-format "$edit_format"
