#!/bin/bash
# Rescore v3: drivers that redeclare the target function are fixed (the prototype line is dropped), which was
# 7,864 of the driver build failures in v2. Counts from scores-v2 are reused; everything else is measured on 24 CPUs.
# Usage (as vad6929): bash submit_bench_rescore_v3.sh
set -euo pipefail
cd -- "$(dirname -- "${BASH_SOURCE[0]}")"
unset SBATCH_EXPORT SBATCH_GET_USER_ENV SLURM_GET_USER_ENV SBATCH_HOLD SBATCH_DEPENDENCY
export SLURM_EXPORT_ENV=ALL
out="${SCRATCH:?}/assembly-aware/bench/multipl-e-v1"
test -s "$out/config.json" && test -d "$out/scores-v2" && test ! -e "$out/scores-v3"
grep -q -- '--reuse-counts' bench_tools/multipl_bench.py
mkdir -p logs
sub() { local id; id=$(sbatch --parsable "$@"); [[ -n "$id" ]] || exit 1; echo "${id%%;*}"; }
s=$(sub --cpus-per-task=24 --time=04:00:00 nyu_bench_cpu.sbatch score "$out" --scores-name scores-v3 \
      --reuse-counts "$out/scores-v2" 2>/dev/null || sub --time=04:00:00 nyu_bench_cpu.sbatch score "$out" \
      --scores-name scores-v3 --reuse-counts "$out/scores-v2")
m=$(sub --dependency=afterany:$s --cpus-per-task=1 --time=00:20:00 nyu_bench_cpu.sbatch summary "$out" --scores-name scores-v3)
echo "multipl-e rescore v3 ($(id -un), $(date -Is)): score $s summary $m" | tee -a "$out/jobs.txt"
