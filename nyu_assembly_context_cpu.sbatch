#!/bin/bash
#SBATCH --job-name=asm-context-cpu
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=n2c48m24
#SBATCH --cpus-per-task=1
#SBATCH --mem=8G
#SBATCH --time=02:00:00
set -euo pipefail
umask 077
cd "$SLURM_SUBMIT_DIR"
work="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
export PYTHONPATH="$PWD/human_rewrite_sft182_tools:$PWD"
phase="${1:?Supply phase}"
run="${2:?Supply run directory}"
shift 2
python3 -u assembly_context_tools/pilot.py "$phase" \
  --work "$work" --project "$PWD" --run "$run" "$@"
