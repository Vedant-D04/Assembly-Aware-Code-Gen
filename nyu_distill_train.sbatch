#!/bin/bash
#SBATCH --job-name=distill-train
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=c12m85-a100-1
#SBATCH --gres=gpu:a100:1
#SBATCH --nodes=1
#SBATCH --ntasks=1
#SBATCH --cpus-per-task=4
#SBATCH --mem=60G
#SBATCH --time=06:00:00
#SBATCH --output=logs/distill-train-%j.out
# Select the leanest correct GPT-OSS program per training problem and train a fresh rank-8 LoRA on them.
# Usage: sbatch nyu_distill_train.sbatch RUN POOL_DIR OUT [extra distill.py flags]
set -euo pipefail
umask 077
cd "$SLURM_SUBMIT_DIR"
export SINGULARITYENV_PYTHONPATH="$PWD/human_rewrite_sft182_tools:$PWD/bestof_tools/vendor:$PWD"
export SINGULARITYENV_HF_HUB_OFFLINE=1
bash nyu_grpo_run.sh --gpu python -u "$PWD/distill_tools/distill.py" train --run "${1:?}" --pool-dir "${2:?}" \
  --out "${3:?}" "${@:4}"
