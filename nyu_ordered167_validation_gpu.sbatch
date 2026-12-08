#!/bin/bash
#SBATCH --job-name=rewrite-lr-val-gen
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=c12m85-a100-1
#SBATCH --gres=gpu:a100:1
#SBATCH --nodes=1
#SBATCH --ntasks=1
#SBATCH --cpus-per-task=4
#SBATCH --mem=60G
#SBATCH --time=03:00:00
#SBATCH --output=logs/rewrite-lr-val-gen-%j.out
set -euo pipefail
umask 077
cd "$SLURM_SUBMIT_DIR"
work="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
export SINGULARITYENV_PYTHONPATH="$PWD/human_rewrite_sft182_tools:$PWD"
bash nyu_grpo_run.sh --gpu python -u "$PWD/ordered167_validation_tools/compare.py" generate \
  --project "$PWD" --work "$work" --run "${1:?Pass validation directory}" \
  --low-run "${2:?Pass lower-learning-rate run}" --high-run "${3:?Pass higher-learning-rate run}"
