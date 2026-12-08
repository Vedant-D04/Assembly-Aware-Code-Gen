#!/bin/bash
#SBATCH --job-name=rewrite-playbook
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=c12m85-a100-1
#SBATCH --gres=gpu:a100:1
#SBATCH --cpus-per-task=4
#SBATCH --mem=60G
#SBATCH --time=00:30:00
#SBATCH --output=logs/rewrite-playbook-%j.out
set -euo pipefail
umask 077
cd "$SLURM_SUBMIT_DIR"
run="${1:?Pass the trained pilot run directory}"
export SINGULARITYENV_PYTHONPATH="$PWD/human_rewrite_sft182_tools"
bash nyu_grpo_run.sh --gpu python -u "$PWD/rewrite_assisted_tools/playbook.py" \
  --run "$run" --output "$run/trained/playbook-$SLURM_JOB_ID.txt"
