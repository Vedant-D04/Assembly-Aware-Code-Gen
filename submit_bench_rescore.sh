#!/bin/bash
# Rescore the MultiPL-E benchmark from the saved answers and drivers (no GPU), into scores-v2:
#   - a problem with a single distinct passing answer gets that answer's large-input output as its oracle
#     (v1 needed 2 distinct answers that agree, which skipped most easy problems)
#   - counts of v1 answers are reused; new ones run in parallel across all problems and answers on 24 CPUs
#   - the summary splits greedy comparisons into leaner / slower / same code / measured tie / unmeasured
# Usage (as vad6929): bash submit_bench_rescore.sh
set -euo pipefail
cd -- "$(dirname -- "${BASH_SOURCE[0]}")"
unset SBATCH_EXPORT SBATCH_GET_USER_ENV SLURM_GET_USER_ENV SBATCH_HOLD SBATCH_DEPENDENCY
export SLURM_EXPORT_ENV=ALL
out="${SCRATCH:?}/assembly-aware/bench/multipl-e-v1"
test -s "$out/config.json" && test -d "$out/scores" && test ! -e "$out/scores-v2"
grep -q -- '--reuse-counts' bench_tools/multipl_bench.py
mkdir -p logs
sub() { local id; id=$(sbatch --parsable "$@"); [[ -n "$id" ]] || exit 1; echo "${id%%;*}"; }
s=$(sub --cpus-per-task=24 --time=04:00:00 nyu_bench_cpu.sbatch score "$out" --scores-name scores-v2 \
      --reuse-counts "$out/scores" 2>/dev/null || sub --time=04:00:00 nyu_bench_cpu.sbatch score "$out" \
      --scores-name scores-v2 --reuse-counts "$out/scores")
m=$(sub --dependency=afterany:$s --cpus-per-task=1 --time=00:20:00 nyu_bench_cpu.sbatch summary "$out" --scores-name scores-v2)
echo "multipl-e rescore v2 ($(id -un), $(date -Is)): score $s summary $m" | tee -a "$out/jobs.txt"
