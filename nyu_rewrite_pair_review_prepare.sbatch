#!/bin/bash
#SBATCH --job-name=pair-review-prep
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=n2c48m24
#SBATCH --cpus-per-task=1
#SBATCH --mem=8G
#SBATCH --time=04:00:00
#SBATCH --output=logs/pair-review-prep-%j.out
set -euo pipefail
umask 077
cd "$SLURM_SUBMIT_DIR"
work="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
export PYTHONPATH="$PWD/human_rewrite_sft182_tools"
python3 -u rewrite_pair_review_tools/review.py prepare --project "$PWD" --work "$work" --run "${1:?Supply run}"
