#!/bin/bash
#SBATCH --job-name=qwen14b-rewrite-eval
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=n2c48m24
#SBATCH --cpus-per-task=1
#SBATCH --mem=8G
#SBATCH --time=02:00:00
#SBATCH --output=logs/qwen14b-rewrite-eval-%j.out
set -euo pipefail
umask 077
cd "$SLURM_SUBMIT_DIR"
work="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
run="$work/sft/runs/human-rewrite-pilot-${1:?Supply the SFT GPU job ID}"
python3 -u "$PWD/human_rewrite_sft_tools/sft_human_rewrites_pilot.py" evaluate \
  --dataset-root "$PWD/grpo_inputs" \
  --example-suite "$work/grpo/original-examples-v2/manifest.json" \
  --dataset "$work/gptoss120b/datasets/sft-57462-v1" \
  --seeds "$work/grpo/human-optimization-training/seeds-56067/validation" --run "$run"
echo "Validation complete: $run/validation_summary.json"
