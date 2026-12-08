#!/bin/bash
#SBATCH --job-name=qwen14b-recheck
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=n2c48m24
#SBATCH --cpus-per-task=2
#SBATCH --mem=8G
#SBATCH --time=04:00:00
#SBATCH --output=logs/qwen14b-recheck-%j.out

set -euo pipefail
cd "$SLURM_SUBMIT_DIR"
echo "Job: $SLURM_JOB_ID; host: $(hostname); started: $(date -u)"
bash nyu_run.sh python -u reproduce_nyu_sample.py --all --human-reference jackal-fastest
