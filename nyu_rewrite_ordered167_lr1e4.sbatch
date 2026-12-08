#!/bin/bash
#SBATCH --job-name=rewrite-ordered167-lr1e4
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=c12m85-a100-1
#SBATCH --gres=gpu:a100:1
#SBATCH --nodes=1
#SBATCH --ntasks=1
#SBATCH --cpus-per-task=4
#SBATCH --mem=60G
#SBATCH --time=06:00:00
#SBATCH --output=logs/rewrite-ordered167-lr1e4-%j.out
set -euo pipefail
umask 077
cd "$SLURM_SUBMIT_DIR"
work="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
review="${1:?Pass the completed pair review directory}"
plan="${2:?Pass the frozen ordered plan}"
map="${3:?Pass the audited assembly excerpt map}"
run="$work/sft/runs/rewrite-ordered167-lr1e4-$SLURM_JOB_ID"
export SINGULARITYENV_PYTHONPATH="$PWD/rewrite_assisted_tools:$PWD/human_rewrite_sft182_tools:$PWD"
echo "Training artifacts: $run"
bash nyu_grpo_run.sh --gpu python -u "$PWD/rewrite_ordered167_lr1e4_tools/train_full.py" \
  --work "$work" --project "$PWD" --review "$review" --run "$run" \
  --ordered-plan "$plan" --excerpt-map "$map" --learning-rate 1e-4
