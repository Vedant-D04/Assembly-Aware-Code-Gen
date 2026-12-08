#!/bin/bash
#SBATCH --job-name=qwen14b-rewrite-sft
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=c12m85-a100-1
#SBATCH --gres=gpu:a100:1
#SBATCH --cpus-per-task=4
#SBATCH --mem=60G
#SBATCH --time=05:00:00
#SBATCH --output=logs/qwen14b-rewrite-sft-%j.out
set -euo pipefail
umask 077
cd "$SLURM_SUBMIT_DIR"
work="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
run="$work/sft/runs/human-rewrite-pilot-$SLURM_JOB_ID"
tool="$PWD/human_rewrite_sft_tools/sft_human_rewrites_pilot.py"
common=(--dataset-root "$PWD/grpo_inputs"
        --example-suite "$work/grpo/original-examples-v2/manifest.json"
        --dataset "$work/gptoss120b/datasets/sft-57462-v1"
        --seeds "$work/grpo/human-optimization-training/seeds-56067/validation"
        --run "$run")
echo "Rewrite SFT pilot artifacts: $run"
python3 -u "$tool" prepare "${common[@]}"
bash nyu_grpo_run.sh --gpu python -u "$tool" train "${common[@]}"
bash nyu_grpo_run.sh --gpu python -u "$tool" generate "${common[@]}"
