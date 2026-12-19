#!/bin/bash
#SBATCH --job-name=bench-cpu
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=n2c48m24
#SBATCH --cpus-per-task=16
#SBATCH --mem=16G
#SBATCH --time=06:00:00
#SBATCH --output=logs/bench-cpu-%j.out
# MultiPL-E benchmark CPU phases on the host: score (resumable) or summary.
# Usage: sbatch nyu_bench_cpu.sbatch PHASE OUT [extra multipl_bench.py flags]
set -euo pipefail
umask 077
cd "$SLURM_SUBMIT_DIR"
g++ --version | head -n 1; valgrind --version || true
python3 -u bench_tools/multipl_bench.py "${1:?Pass score or summary}" --out "${2:?Pass the output folder}" \
  --workers "${SLURM_CPUS_PER_TASK:-4}" "${@:3}"
