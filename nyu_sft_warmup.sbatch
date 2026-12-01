#!/bin/bash
#SBATCH --job-name=sft-human538
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=c12m85-a100-1
#SBATCH --gres=gpu:a100:1
#SBATCH --cpus-per-task=4
#SBATCH --mem=32G
#SBATCH --time=08:00:00
#SBATCH --output=logs/sft-human538-%j.out
set -euo pipefail
ROOT=/home/vad6929/projects/Assembly-Aware-Code-Gen
cd "$ROOT"
export SLURM_EXPORT_ENV=ALL
export TMPDIR=/scratch/vad6929/assembly-aware/grpo/tmp
export SINGULARITY_TMPDIR="$TMPDIR"
export SINGULARITY_CACHEDIR=/scratch/vad6929/assembly-aware/grpo/cache/singularity
suite=/scratch/vad6929/assembly-aware/grpo/original-examples-v2/manifest.json
run="/scratch/vad6929/assembly-aware/sft/runs/human538-$SLURM_JOB_ID-r${SLURM_RESTART_COUNT:-0}"
mkdir -p "$run" "$TMPDIR" "$SINGULARITY_CACHEDIR"
echo "SFT job $SLURM_JOB_ID on $(hostname); output: $run"
cp sft_human538_config.json "$run/configuration_record.json"
python3 -u grpo_tools/sft_warmup.py preflight --dataset-root grpo_inputs --example-suite "$suite"
nvidia-smi
echo 'Supervised learning from human targets: full statements, assistant-only loss, no reward function.'
bash nyu_grpo_run.sh --gpu python -u grpo_tools/sft_warmup.py train \
    --dataset-root "$ROOT/grpo_inputs" --example-suite "$suite" --output "$run/training" --epochs 3
echo 'Training finished. Checking each epoch against the fresh base on 100 validation problems.'
python3 -u grpo_tools/sft_warmup.py validate \
    --dataset-root grpo_inputs --example-suite "$suite" --run "$run"
echo "Complete: $run/validation_checkpoints/sft_comparison_summary.json"
