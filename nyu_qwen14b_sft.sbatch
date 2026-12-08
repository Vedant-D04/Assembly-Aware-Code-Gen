#!/bin/bash
#SBATCH --job-name=qwen14b-sft538
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=c12m85-a100-1
#SBATCH --gres=gpu:a100:1
#SBATCH --cpus-per-task=4
#SBATCH --mem=60G
#SBATCH --time=08:00:00
#SBATCH --output=logs/qwen14b-sft538-%j.out
set -euo pipefail
cd "$SLURM_SUBMIT_DIR"
export SLURM_EXPORT_ENV=ALL
scratch="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
export TMPDIR="$scratch/grpo/tmp"
export SINGULARITY_TMPDIR="$TMPDIR"
export SINGULARITY_CACHEDIR="$scratch/grpo/cache/singularity"
script="$PWD/qwen14b_sft_tools/sft_warmup.py"
common=(--dataset-root "$PWD/grpo_inputs"
        --example-suite "$scratch/grpo/original-examples-v2/manifest.json")
run="$scratch/sft/runs/qwen14b-human538-$SLURM_JOB_ID-r${SLURM_RESTART_COUNT:-0}"
mkdir -p "$run" "$TMPDIR" "$SINGULARITY_CACHEDIR"
echo "14B full SFT run: $run"
python3 -u "$script" preflight "${common[@]}"
nvidia-smi
bash nyu_grpo_run.sh --gpu python -u "$script" train "${common[@]}" \
    --model Qwen/Qwen2.5-Coder-14B-Instruct \
    --revision aedcc2d42b622764e023cf882b6652e646b95671 \
    --output "$run/training" --epochs 3
echo 'Training finished. Evaluating all three epoch checkpoints and the original 14B model.'
python3 -u "$script" validate "${common[@]}" --run "$run"
echo "Complete: $run/validation_checkpoints/sft_comparison_summary.json"
