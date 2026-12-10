#!/bin/bash
#SBATCH --job-name=dpo-humans
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=n2c48m24
#SBATCH --cpus-per-task=1
#SBATCH --mem=8G
#SBATCH --time=06:00:00
#SBATCH --array=0-19
#SBATCH --output=logs/dpo-humans-%A_%a.out
# Verify the lowest-count and difftest humans of every problem in a scored best-of-8 run against its seed.
# Usage: sbatch nyu_dpo_humans.sbatch BESTOF_RUN OUT
set -euo pipefail
cd "$SLURM_SUBMIT_DIR"
bash run_dpo.sh humans --bestof-run "${1:?Pass the scored best-of-8 run}" --out "${2:?Pass the output folder}" \
  --shard "$SLURM_ARRAY_TASK_ID" --shards "${SLURM_ARRAY_TASK_COUNT:-20}"
