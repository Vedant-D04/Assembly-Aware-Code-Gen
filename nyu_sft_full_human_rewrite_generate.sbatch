#!/bin/bash
#SBATCH --job-name=qwen14b-rewrite-sft182-gen
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=c12m85-a100-1
#SBATCH --gres=gpu:a100:1
#SBATCH --cpus-per-task=4
#SBATCH --mem=60G
#SBATCH --time=05:00:00
#SBATCH --output=logs/qwen14b-rewrite-sft182-gen-%j.out
set -euo pipefail
umask 077
cd "$SLURM_SUBMIT_DIR"
work="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
run="$work/sft/runs/human-rewrite-sft182-${1:?Supply the training job ID}"
bash nyu_grpo_run.sh --gpu python -u "$PWD/human_rewrite_sft182_tools/sft_full_human_rewrites.py" generate \
  --dataset-root "$PWD/grpo_inputs" --example-suite "$work/grpo/original-examples-v2/manifest.json" \
  --dataset "$work/gptoss120b/datasets/sft-57462-v1" \
  --pilot "$work/sft/runs/human-rewrite-pilot-59098" \
  --best4 "$work/sft/runs/human-rewrite-best4-59143" --run "$run"
