#!/bin/bash
#SBATCH --job-name=grpo-diagnostic-eval
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=n2c48m24
#SBATCH --cpus-per-task=2
#SBATCH --mem=8G
#SBATCH --time=02:00:00
#SBATCH --output=logs/grpo-diagnostic-eval-%j.out

set -euo pipefail
cd "$SLURM_SUBMIT_DIR"
echo "Job: $SLURM_JOB_ID; host: $(hostname); started: $(date -u)"
g++ --version
g++ -dumpmachine
# Deliberately use the host compiler and host Python, not Singularity.
python3 -u grpo_tools/grpo_diagnostic.py evaluate "$@"
