#!/bin/bash
#SBATCH --job-name=qwen14b-rewrite-audit
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=n2c48m24
#SBATCH --cpus-per-task=1
#SBATCH --mem=8G
#SBATCH --time=02:00:00
#SBATCH --output=logs/qwen14b-rewrite-audit-%j.out
set -euo pipefail
umask 077
cd "$SLURM_SUBMIT_DIR"
work="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
sft="$work/sft/runs/human-rewrite-sft182-${1:?Supply the all-182 SFT job ID}"
refinement="$work/sft/runs/human-rewrite-refine-${2:?Supply the refinement job ID}"
out="$refinement/audit-$SLURM_JOB_ID"
python3 -u "$PWD/human_rewrite_audit_tools/audit_rewrite_refinement.py" \
    --dataset-root "$PWD/grpo_inputs" --example-suite "$work/grpo/original-examples-v2/manifest.json" \
    --seeds "$work/grpo/human-optimization-training/seeds-56067/validation" \
    --sft "$sft" --refinement "$refinement" --output "$out"
echo "Per-rewrite findings: $out/rewrite_audit.md"
