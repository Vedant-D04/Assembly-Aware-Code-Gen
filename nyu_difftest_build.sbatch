#!/bin/bash
#SBATCH --job-name=difftest-build
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=n2c48m24
#SBATCH --cpus-per-task=16
#SBATCH --mem=16G
#SBATCH --time=03:00:00
#SBATCH --output=logs/difftest-build-%j.out
# CPU only, host GCC, outside Singularity. Safe to resubmit: finished problems are skipped.
set -euo pipefail
umask 077
cd "$SLURM_SUBMIT_DIR"
work="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
out="${1:?Pass the test output directory}"
export PYTHONPATH="$PWD/difftest_tools:$PWD"
g++ --version | head -n 1
python3 -u difftest_tools/difftest.py build \
  --humans "$PWD/difftest_humans" --dataset-root "$PWD/grpo_inputs" \
  --example-suite "$work/grpo/original-examples-v2/manifest.json" \
  --output "$out" --workers "${SLURM_CPUS_PER_TASK:-4}"
