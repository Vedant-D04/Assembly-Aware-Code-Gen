#!/bin/bash
#SBATCH --job-name=rewrite-greedy-eval
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=n2c48m24
#SBATCH --cpus-per-task=1
#SBATCH --mem=8G
#SBATCH --time=01:00:00
#SBATCH --output=logs/rewrite-greedy-eval-%j.out
set -euo pipefail
umask 077
cd "$SLURM_SUBMIT_DIR"
work="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
export PYTHONPATH="$PWD/human_rewrite_sft182_tools:$PWD"
python3 -u "$PWD/rewrite_greedy_calibration_tools/check.py" evaluate \
  --project "$PWD" --work "$work" --calibration "${1:?Pass calibration directory}" \
  --output "${2:?Pass output directory}"
