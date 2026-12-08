#!/bin/bash
#SBATCH --job-name=qwen14b-grpo-calibrate-eval
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=n2c48m24
#SBATCH --cpus-per-task=1
#SBATCH --mem=8G
#SBATCH --time=02:00:00
#SBATCH --output=logs/qwen14b-grpo-calibrate-eval-%j.out
set -euo pipefail
umask 077
cd "$SLURM_SUBMIT_DIR"
work="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
run="$work/sft/runs/human-rewrite-sft182-${1:?Supply the all-182 SFT job ID}"
python3 -u "$PWD/human_rewrite_grpo_calibration_tools/calibrate_human_rewrite_grpo.py" evaluate \
  --dataset-root "$PWD/grpo_inputs" --example-suite "$work/grpo/original-examples-v2/manifest.json" \
  --screen "$work/grpo/human-optimization-training/higher-count-screen-57462" \
  --sft "$run" --run "$run/grpo-calibration"
echo "Reward calibration complete: $run/grpo-calibration/reward_calibration.json"
