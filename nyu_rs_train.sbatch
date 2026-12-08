#!/bin/bash
#SBATCH --job-name=rs-step3-train
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=c12m85-a100-1
#SBATCH --gres=gpu:a100:1
#SBATCH --nodes=1
#SBATCH --ntasks=1
#SBATCH --cpus-per-task=4
#SBATCH --mem=60G
#SBATCH --time=12:00:00
#SBATCH --output=logs/rs-step3-train-%j.out
# Select the best real wins (within 1% runtime) from a scored training best-of-8 run and train a fresh
# LoRA on them plus the 167 records of 62577, with the 62577 recipe. Usage: sbatch nyu_rs_train.sbatch BESTOF_RUN OUT
set -euo pipefail
umask 077
cd "$SLURM_SUBMIT_DIR"
work="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
export SINGULARITYENV_PYTHONPATH="$PWD/human_rewrite_sft182_tools:$PWD/bestof_tools/vendor:$PWD"
bash nyu_grpo_run.sh --gpu python -u "$PWD/bestof_tools/train_rs.py" \
  --bestof-run "${1:?Pass the scored training best-of-8 run}" --out "${2:?Pass the output folder}" \
  --parent "$work/sft/runs/rewrite-ordered167-62577"
