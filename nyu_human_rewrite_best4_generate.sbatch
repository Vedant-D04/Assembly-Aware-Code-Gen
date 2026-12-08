#!/bin/bash
#SBATCH --job-name=qwen14b-rewrite-best4
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=c12m85-a100-1
#SBATCH --gres=gpu:a100:1
#SBATCH --cpus-per-task=4
#SBATCH --mem=60G
#SBATCH --time=06:00:00
#SBATCH --output=logs/qwen14b-rewrite-best4-%j.out
set -euo pipefail
umask 077
cd "$SLURM_SUBMIT_DIR"
work="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
pilot="$work/sft/runs/human-rewrite-pilot-${1:?Supply the earlier LoRA GPU job ID}"
run="$work/sft/runs/human-rewrite-best4-$SLURM_JOB_ID"
echo "Best-of-four artifacts: $run"
bash nyu_grpo_run.sh --gpu python -u "$PWD/human_rewrite_best4_tools/best_of_four_human_rewrite.py" generate \
  --dataset-root "$PWD/grpo_inputs" --example-suite "$work/grpo/original-examples-v2/manifest.json" \
  --seeds "$work/grpo/human-optimization-training/seeds-56067/validation" --pilot "$pilot" --run "$run"
