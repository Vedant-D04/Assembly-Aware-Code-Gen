#!/bin/bash
#SBATCH --job-name=refine-score
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=n2c48m24
#SBATCH --cpus-per-task=1
#SBATCH --mem=8G
#SBATCH --array=0-9
#SBATCH --time=06:00:00
#SBATCH --output=logs/refine-score-%A_%a.out
set -euo pipefail
cd "$SLURM_SUBMIT_DIR"
bash run_bestof.sh refine-score "${1:?Pass the refine folder}" --shard "$SLURM_ARRAY_TASK_ID" --shards "${SLURM_ARRAY_TASK_COUNT:-10}"
