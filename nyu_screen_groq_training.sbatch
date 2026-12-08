#!/bin/bash
#SBATCH --job-name=screen-groq-seeds
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=n2c48m24
#SBATCH --cpus-per-task=1
#SBATCH --mem=8G
#SBATCH --time=03:00:00
#SBATCH --output=logs/screen-groq-seeds-%j.out
set -euo pipefail
umask 077
cd "$SLURM_SUBMIT_DIR"
scratch="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
parent="$scratch/grpo/human-optimization-training"
rank="${1:?Supply completed seed ranking job ID}"
env -u GROQ_API_KEY python3 -u human_opt_full_screen_tools/groq_rewrite_pilot.py screen \
    --dataset-root "$PWD/grpo_inputs" --example-suite "$scratch/grpo/original-examples-v2/manifest.json" \
    --seed-manifest "$parent/seeds-$rank/training/manifest.json" --shortlist "$PWD/human_opt_shortlist" \
    --arm higher-count --run "$parent/higher-count-screen-$SLURM_JOB_ID"
