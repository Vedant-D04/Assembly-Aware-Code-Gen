#!/bin/bash
#SBATCH --job-name=qwen14b-rewrite-best4-eval
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=n2c48m24
#SBATCH --cpus-per-task=1
#SBATCH --mem=8G
#SBATCH --time=03:00:00
#SBATCH --output=logs/qwen14b-rewrite-best4-eval-%j.out
set -euo pipefail
umask 077
cd "$SLURM_SUBMIT_DIR"
work="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
pilot="$work/sft/runs/human-rewrite-pilot-${1:?Supply the earlier LoRA GPU job ID}"
run="$work/sft/runs/human-rewrite-best4-${2:?Supply the best-of-four GPU job ID}"
python3 -u "$PWD/human_rewrite_best4_tools/best_of_four_human_rewrite.py" evaluate \
  --dataset-root "$PWD/grpo_inputs" --example-suite "$work/grpo/original-examples-v2/manifest.json" \
  --seeds "$work/grpo/human-optimization-training/seeds-56067/validation" --pilot "$pilot" --run "$run"
echo "Best-of-four validation complete: $run/best_of_four_summary.json"
