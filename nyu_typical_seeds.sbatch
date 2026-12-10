#!/bin/bash
#SBATCH --job-name=typical-seeds
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=n2c48m24
#SBATCH --cpus-per-task=1
#SBATCH --mem=8G
#SBATCH --time=04:00:00
#SBATCH --array=0-39
#SBATCH --output=logs/typical-seeds-%A_%a.out
# Build median-count human seeds. Usage: sbatch nyu_typical_seeds.sbatch OUT [build|finalize]
set -euo pipefail
cd "$SLURM_SUBMIT_DIR"
work="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
phase="${2:-build}"
export PYTHONPATH="$PWD/human_rewrite_sft182_tools:$PWD/bestof_tools/vendor:$PWD"
extra=()
[[ "$phase" == build ]] && extra=(--shard "${SLURM_ARRAY_TASK_ID:-0}" --shards "${SLURM_ARRAY_TASK_COUNT:-1}")
python3 -u bestof_tools/typical_seeds.py "$phase" --dataset-root "$PWD/grpo_inputs" \
  --example-suite "$work/grpo/original-examples-v2/manifest.json" --humans "$PWD/typical_humans" \
  --out "${1:?Pass the seeds output folder}" ${extra[@]+"${extra[@]}"}
