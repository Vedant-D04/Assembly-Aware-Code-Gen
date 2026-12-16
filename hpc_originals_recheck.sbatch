#!/bin/bash
#SBATCH --job-name=qwen15b-recheck
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=n2c48m24
#SBATCH --cpus-per-task=2
#SBATCH --mem=8G
#SBATCH --time=04:00:00
#SBATCH --output=logs/originals-recheck-%j.out

set -euo pipefail

cd "$HOME/Assembly-Aware-Code-Gen"

source "$HOME/miniconda3/etc/profile.d/conda.sh"
conda activate assembly-rl

export CUDA_VISIBLE_DEVICES=""
export OMP_NUM_THREADS=1

ROOT="$PWD"
SUITE="$ROOT/data/original_examples_v2"
OUTPUT="$ROOT/data/qwen15b_originals_recheck_${SLURM_JOB_ID}"

echo "=== Environment ==="
hostname
python --version
g++ --version
git rev-parse HEAD

echo "=== Phase 1: Original-example audit ==="

if [ ! -e "$SUITE" ]; then
    python -u originals_eval_tools/audit_original_examples.py \
        --dataset-root "$ROOT" \
        --output "$SUITE"
else
    echo "Existing suite found; validation required."
fi

echo "=== Phase 2: Preflight ==="

python -u step6_qwen15b_originals_recheck.py \
    --root "$ROOT" \
    --example-suite "$SUITE" \
    --output "$OUTPUT" \
    --preflight

echo "=== Phase 3: Re-evaluate saved solutions ==="

python -u step6_qwen15b_originals_recheck.py \
    --root "$ROOT" \
    --example-suite "$SUITE" \
    --output "$OUTPUT"

echo "=== Evaluation complete ==="
echo "Results: $OUTPUT"
