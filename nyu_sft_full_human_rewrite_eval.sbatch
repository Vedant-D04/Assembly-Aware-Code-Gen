#!/bin/bash
#SBATCH --job-name=qwen14b-rewrite-sft182-eval
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=n2c48m24
#SBATCH --cpus-per-task=1
#SBATCH --mem=8G
#SBATCH --time=03:00:00
#SBATCH --output=logs/qwen14b-rewrite-sft182-eval-%j.out
set -euo pipefail
umask 077
cd "$SLURM_SUBMIT_DIR"
work="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
run="$work/sft/runs/human-rewrite-sft182-${1:?Supply the training job ID}"
python3 -u "$PWD/human_rewrite_sft182_tools/best_of_four_human_rewrite.py" evaluate \
  --dataset-root "$PWD/grpo_inputs" --example-suite "$work/grpo/original-examples-v2/manifest.json" \
  --seeds "$work/grpo/human-optimization-training/seeds-56067/validation" --pilot "$run" --run "$run/sampled"
echo "All-182 validation complete: $run/sampled/best_of_four_summary.json"
