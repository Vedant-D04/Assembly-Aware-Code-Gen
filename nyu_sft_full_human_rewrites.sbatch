#!/bin/bash
#SBATCH --job-name=qwen14b-rewrite-sft182
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=c24m170-a100-2
#SBATCH --gres=gpu:a100:2
#SBATCH --nodes=1
#SBATCH --ntasks=1
#SBATCH --cpus-per-task=8
#SBATCH --mem=120G
#SBATCH --time=04:00:00
#SBATCH --output=logs/qwen14b-rewrite-sft182-%j.out
set -euo pipefail
umask 077
cd "$SLURM_SUBMIT_DIR"
work="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
run="$work/sft/runs/human-rewrite-sft182-$SLURM_JOB_ID"
echo "All-182 training artifacts: $run"
bash nyu_grpo_run.sh --gpu python -u "$PWD/human_rewrite_sft182_tools/sft_full_human_rewrites.py" train \
  --dataset-root "$PWD/grpo_inputs" --example-suite "$work/grpo/original-examples-v2/manifest.json" \
  --dataset "$work/gptoss120b/datasets/sft-57462-v1" \
  --pilot "$work/sft/runs/human-rewrite-pilot-59098" \
  --best4 "$work/sft/runs/human-rewrite-best4-59143" --run "$run"
