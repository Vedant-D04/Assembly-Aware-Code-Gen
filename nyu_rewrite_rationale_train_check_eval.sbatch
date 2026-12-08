#!/bin/bash
#SBATCH --job-name=rationale-train-check-eval
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=n2c48m24
#SBATCH --cpus-per-task=1
#SBATCH --mem=8G
#SBATCH --time=01:00:00
#SBATCH --output=logs/rewrite-rationale-train-check-eval-%j.out
set -euo pipefail
umask 077
cd "$SLURM_SUBMIT_DIR"
work="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
pilot="${1:?Supply the pilot run directory}"
gen="${2:?Supply the generation job ID}"
export PYTHONPATH="$PWD/human_rewrite_sft182_tools"
python3 -u "$PWD/rewrite_rationale_tools/train_correctness.py" evaluate \
  --work "$work" --project "$PWD" --pilot "$pilot" --output "$pilot/training-check-$gen"
