#!/bin/bash
#SBATCH --job-name=human-opt-scan
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=n2c48m24
#SBATCH --cpus-per-task=1
#SBATCH --mem=8G
#SBATCH --time=03:00:00
#SBATCH --output=logs/human-opt-scan-%j.out
set -euo pipefail
cd "$SLURM_SUBMIT_DIR"
scratch="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
parent="$scratch/grpo/human-optimization-training"
rank_job="${1:?Supply completed ranking job ID}"
python3 -u human_opt_scan_tools/scan_optimization_regions.py \
    --dataset-root "$PWD/grpo_inputs" --example-suite "$scratch/grpo/original-examples-v2/manifest.json" \
    --seed-manifest "$parent/seeds-$rank_job/training/manifest.json" --output "$parent/scan-$SLURM_JOB_ID"
