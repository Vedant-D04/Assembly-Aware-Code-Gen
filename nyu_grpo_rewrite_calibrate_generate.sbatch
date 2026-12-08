#!/bin/bash
#SBATCH --job-name=qwen14b-grpo-calibrate
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=c12m85-a100-1
#SBATCH --gres=gpu:a100:1
#SBATCH --cpus-per-task=4
#SBATCH --mem=60G
#SBATCH --time=04:00:00
#SBATCH --output=logs/qwen14b-grpo-calibrate-%j.out
set -euo pipefail
umask 077
cd "$SLURM_SUBMIT_DIR"
work="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
run="$work/sft/runs/human-rewrite-sft182-${1:?Supply the all-182 SFT job ID}"
echo "GRPO reward calibration artifacts: $run/grpo-calibration"
bash nyu_grpo_run.sh --gpu python -u "$PWD/human_rewrite_grpo_calibration_tools/calibrate_human_rewrite_grpo.py" generate \
  --dataset-root "$PWD/grpo_inputs" --example-suite "$work/grpo/original-examples-v2/manifest.json" \
  --screen "$work/grpo/human-optimization-training/higher-count-screen-57462" \
  --sft "$run" --run "$run/grpo-calibration"
