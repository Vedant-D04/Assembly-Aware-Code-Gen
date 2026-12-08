#!/bin/bash
#SBATCH --job-name=verify-saved-groq
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=n2c48m24
#SBATCH --cpus-per-task=1
#SBATCH --mem=4G
#SBATCH --time=00:30:00
#SBATCH --output=logs/verify-saved-groq-%j.out
set -euo pipefail
umask 077
cd "$SLURM_SUBMIT_DIR"
scratch="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
source_run="$scratch/grpo/human-optimization-training/groq-rewrites-fastest-${1:?Supply generation job ID}"
env -u GROQ_API_KEY python3 -u human_opt_saved_tools/verify_saved_groq_rewrites.py \
    --dataset-root "$PWD/grpo_inputs" \
    --example-suite "$scratch/grpo/original-examples-v2/manifest.json" \
    --run "$source_run" --output "$source_run/partial-verification-$SLURM_JOB_ID"
