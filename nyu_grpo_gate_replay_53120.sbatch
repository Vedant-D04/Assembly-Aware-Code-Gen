#!/bin/bash
#SBATCH --job-name=grpo-gate-replay
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=n2c48m24
#SBATCH --cpus-per-task=1
#SBATCH --mem=4G
#SBATCH --time=02:00:00
#SBATCH --output=logs/grpo-gate-replay-%j.out
set -euo pipefail
cd "$SLURM_SUBMIT_DIR"
grpo="${SCRATCH:-/scratch/$(id -un)}/assembly-aware/grpo"
export PYTHONPATH="$PWD/qwen14b_grpo_tools"
python3 -u replay_grpo_runtime_gate.py \
    --run "$grpo/runs/qwen14b-fullreward64-53120-r0" \
    --dataset-root grpo_inputs \
    --example-suite "$grpo/original-examples-v2/manifest.json" \
    --assembly-audit "$grpo/reviews/job53120-rollout-assembly.json" \
    --output "$grpo/reviews/job53120-gate-replay-$SLURM_JOB_ID"
