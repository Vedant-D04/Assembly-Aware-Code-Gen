#!/bin/bash
#SBATCH --job-name=rl-dynamic
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=c12m85-a100-1
#SBATCH --gres=gpu:a100:1
#SBATCH --nodes=1
#SBATCH --ntasks=1
#SBATCH --cpus-per-task=4
#SBATCH --mem=60G
#SBATCH --time=06:00:00
#SBATCH --output=logs/rl-dynamic-%j.out
# One on-policy RL update with the executed-instruction reward (grpo_step.py --reward dynamic).
# Usage: sbatch nyu_rl_dynamic.sbatch BESTOF_RUN POOL_DIR PARENT_ADAPTER OUT [extra grpo_step.py flags]
set -euo pipefail
umask 077
cd "$SLURM_SUBMIT_DIR"
nvidia-smi --query-gpu=name,memory.total --format=csv
export SINGULARITYENV_PYTHONPATH="$PWD/human_rewrite_sft182_tools:$PWD/bestof_tools/vendor:$PWD"
export SINGULARITYENV_HF_HUB_OFFLINE=1
bash nyu_grpo_run.sh --gpu python -u "$PWD/bestof_tools/grpo_step.py" --reward dynamic --bestof-run "${1:?}" \
  --pool-dir "${2:?}" --parent-adapter "${3:?}" --out "${4:?}" "${@:5}"
