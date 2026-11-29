#!/bin/bash
#SBATCH --job-name=grpo-originals-audit
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=n2c48m24
#SBATCH --cpus-per-task=2
#SBATCH --mem=4G
#SBATCH --time=02:00:00
#SBATCH --output=logs/grpo-originals-audit-%j.out
set -euo pipefail
cd /home/vad6929/projects/Assembly-Aware-Code-Gen
export SLURM_EXPORT_ENV=ALL
suite=/scratch/vad6929/assembly-aware/grpo/original-examples-v2
python3 -u grpo_tools/audit_original_examples.py --dataset-root grpo_inputs --output "$suite"
python3 -u grpo_tools/recheck_original_examples.py --dataset-root grpo_inputs \
    --example-suite "$suite/manifest.json" \
    --validation-root /scratch/vad6929/assembly-aware/grpo/validation/val100-pilot64-43513-v1 \
    --output "/scratch/vad6929/assembly-aware/grpo/validation/originals-recheck-$SLURM_JOB_ID"
