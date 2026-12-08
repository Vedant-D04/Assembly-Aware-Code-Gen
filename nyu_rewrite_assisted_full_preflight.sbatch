#!/bin/bash
#SBATCH --job-name=rewrite-asm-lengths
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=n2c48m24
#SBATCH --cpus-per-task=1
#SBATCH --mem=8G
#SBATCH --time=01:00:00
#SBATCH --output=logs/rewrite-asm-lengths-%j.out
set -euo pipefail
umask 077
cd "$SLURM_SUBMIT_DIR"
work="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
review="${1:?Pass the completed pair review directory}"
run="$work/sft/runs/rewrite-asm-lengths-$SLURM_JOB_ID"
export SINGULARITYENV_PYTHONPATH="$PWD/rewrite_assisted_tools:$PWD/human_rewrite_sft182_tools:$PWD"
bash nyu_grpo_run.sh python -u "$PWD/rewrite_assisted_full_tools/train_full.py" \
  --work "$work" --project "$PWD" --review "$review" --run "$run" --preflight-only
