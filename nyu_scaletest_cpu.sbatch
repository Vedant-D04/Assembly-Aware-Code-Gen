#!/bin/bash
#SBATCH --job-name=scaletest-cpu
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=n2c48m24
#SBATCH --cpus-per-task=16
#SBATCH --mem=16G
#SBATCH --time=04:00:00
#SBATCH --output=logs/scaletest-cpu-%j.out
# Host CPU, outside Singularity. Usage: sbatch nyu_scaletest_cpu.sbatch PHASE OUT [RUN ...]
# PHASE is build, rescore, summary or pool. Resumable: finished problems are skipped.
# SCALETEST_EXTRA (exported) adds flags, e.g. the pool phase's --refine-dirs/--humans-dir/--min-humans/--diff-humans.
set -euo pipefail
umask 077
cd "$SLURM_SUBMIT_DIR"
work="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
phase="${1:?Pass build, rescore or summary}"; out="${2:?Pass the scaletest output folder}"; shift 2
runs=(); for r in "$@"; do runs+=("$r"); done
export PYTHONPATH="$PWD/difftest_tools:$PWD"
g++ --version | head -n 1; valgrind --version || true
python3 -u scaletest_tools/scaletest.py "$phase" --out "$out" --humans "$PWD/difftest_humans" \
  --difftest "$work/difftest/human-agreement-v1" --workers "${SLURM_CPUS_PER_TASK:-4}" \
  ${runs:+--runs "${runs[@]}"} ${SCALETEST_EXTRA:-}
