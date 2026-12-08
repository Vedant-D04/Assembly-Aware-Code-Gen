#!/bin/bash
#SBATCH --job-name=rewrite-train-check
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=c12m85-a100-1
#SBATCH --gres=gpu:a100:1
#SBATCH --nodes=1
#SBATCH --ntasks=1
#SBATCH --cpus-per-task=4
#SBATCH --mem=60G
#SBATCH --time=02:00:00
#SBATCH --output=logs/rewrite-train-check-%j.out
set -euo pipefail
umask 077
cd "$SLURM_SUBMIT_DIR"
work="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
run="${1:?Pass the training run directory}"
adapter="${2:?Pass the saved checkpoint directory}"
output="$run/correctness-check-$SLURM_JOB_ID"
export PYTHONPATH="$PWD/human_rewrite_sft182_tools:$PWD"
export SINGULARITYENV_PYTHONPATH="$PYTHONPATH"
script="$PWD/ordered167_train_check_tools/check.py"
args=(--project "$PWD" --work "$work" --run "$run" --adapter "$adapter" --output "$output")
echo "Correctness check output: $output"
bash nyu_grpo_run.sh --gpu python -u "$script" generate "${args[@]}"
python3 -u "$script" evaluate "${args[@]}"
