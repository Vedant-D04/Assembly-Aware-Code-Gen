#!/bin/bash
#SBATCH --job-name=grpo-step
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=c12m85-a100-1
#SBATCH --gres=gpu:a100:1
#SBATCH --nodes=1
#SBATCH --ntasks=1
#SBATCH --cpus-per-task=4
#SBATCH --mem=60G
#SBATCH --time=06:00:00
#SBATCH --output=logs/grpo-step-%j.out
# One GRPO-style update with the human-gap reward. Usage: sbatch nyu_grpo_step.sbatch BESTOF_RUN HUMANS_DIR PARENT_ADAPTER OUT
set -euo pipefail
umask 077
cd "$SLURM_SUBMIT_DIR"
nvidia-smi --query-gpu=name,memory.total --format=csv
export SINGULARITYENV_PYTHONPATH="$PWD/human_rewrite_sft182_tools:$PWD/bestof_tools/vendor:$PWD"
export SINGULARITYENV_HF_HUB_OFFLINE=1
bash nyu_grpo_run.sh --gpu python -u "$PWD/bestof_tools/grpo_step.py" --bestof-run "${1:?}" --humans-dir "${2:?}" \
  --parent-adapter "${3:?}" --out "${4:?}" "${@:5}"
