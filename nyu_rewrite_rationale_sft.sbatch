#!/bin/bash
#SBATCH --job-name=rewrite-rationale-sft
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=c12m85-a100-1
#SBATCH --gres=gpu:a100:1
#SBATCH --nodes=1
#SBATCH --ntasks=1
#SBATCH --cpus-per-task=4
#SBATCH --mem=60G
#SBATCH --time=01:00:00
#SBATCH --output=logs/rewrite-rationale-sft-%j.out
set -euo pipefail
umask 077
cd "$SLURM_SUBMIT_DIR"
work="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
run="${1:?Pass the pilot run directory}"
arm="${2:?Pass control or rationale}"
[[ "$arm" == control || "$arm" == rationale ]]
exec 8>"$run/$arm.lock"
flock -n 8
export SINGULARITYENV_PYTHONPATH="$PWD/human_rewrite_sft182_tools"
bash nyu_grpo_run.sh --gpu python -u "$PWD/rewrite_rationale_tools/pilot.py" train \
  --work "$work" --project "$PWD" --run "$run" --arm "$arm"
