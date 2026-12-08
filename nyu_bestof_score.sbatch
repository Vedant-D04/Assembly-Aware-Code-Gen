#!/bin/bash
#SBATCH --job-name=bestof8-score
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=n2c48m24
#SBATCH --cpus-per-task=1
#SBATCH --mem=8G
#SBATCH --time=06:00:00
#SBATCH --array=0-9
#SBATCH --output=logs/bestof8-score-%A_%a.out
set -euo pipefail
cd "$SLURM_SUBMIT_DIR"
bash run_bestof.sh score "${1:?Pass the run directory}" \
  --shard "$SLURM_ARRAY_TASK_ID" --shards "${SLURM_ARRAY_TASK_COUNT:-10}"
