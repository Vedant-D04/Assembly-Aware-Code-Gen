#!/bin/bash
#SBATCH --job-name=grpo-env-setup
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=n2c48m24
#SBATCH --cpus-per-task=2
#SBATCH --mem=8G
#SBATCH --time=01:00:00
#SBATCH --output=logs/grpo-env-setup-%j.out

set -euo pipefail
cd "$SLURM_SUBMIT_DIR"
echo "Job: $SLURM_JOB_ID; host: $(hostname); started: $(date -u)"
bash nyu_setup_grpo.sh
