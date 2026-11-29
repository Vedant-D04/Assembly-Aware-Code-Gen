#!/bin/bash
#SBATCH --job-name=grpo-diagnostic-gen
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=c12m85-a100-1
#SBATCH --gres=gpu:a100:1
#SBATCH --cpus-per-task=4
#SBATCH --mem=24G
#SBATCH --time=01:00:00
#SBATCH --output=logs/grpo-diagnostic-gen-%j.out

set -euo pipefail
cd "$SLURM_SUBMIT_DIR"
echo "Job: $SLURM_JOB_ID; host: $(hostname); started: $(date -u)"
nvidia-smi
bash nyu_run.sh --gpu python -u grpo_tools/grpo_diagnostic.py generate "$@"
