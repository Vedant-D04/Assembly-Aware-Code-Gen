#!/bin/bash
#SBATCH --job-name=rewrite-lr-val-cpu
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=n2c48m24
#SBATCH --cpus-per-task=1
#SBATCH --mem=8G
#SBATCH --time=02:00:00
set -euo pipefail
umask 077
cd "$SLURM_SUBMIT_DIR"
work="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
export PYTHONPATH="$PWD/human_rewrite_sft182_tools:$PWD"
python3 -u ordered167_validation_tools/compare.py "${1:?Pass phase}" \
  --project "$PWD" --work "$work" --run "${2:?Pass validation directory}" \
  --low-run "${3:?Pass lower-learning-rate run}" --high-run "${4:?Pass higher-learning-rate run}"
