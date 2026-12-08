#!/bin/bash
#SBATCH --job-name=rationale-train-check-gen
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=c12m85-a100-1
#SBATCH --gres=gpu:a100:1
#SBATCH --cpus-per-task=4
#SBATCH --mem=60G
#SBATCH --time=02:00:00
#SBATCH --output=logs/rewrite-rationale-train-check-gen-%j.out
set -euo pipefail
umask 077
cd "$SLURM_SUBMIT_DIR"
work="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
pilot="${1:?Supply the pilot run directory}"
output="$pilot/training-check-$SLURM_JOB_ID"
export SINGULARITYENV_PYTHONPATH="$PWD/human_rewrite_sft182_tools"
bash nyu_grpo_run.sh --gpu python -u "$PWD/rewrite_rationale_tools/train_correctness.py" generate \
  --work "$work" --project "$PWD" --pilot "$pilot" --output "$output"
