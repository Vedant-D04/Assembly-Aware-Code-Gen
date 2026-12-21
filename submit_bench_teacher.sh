#!/bin/bash
# Stronger-model ceiling on MultiPL-E: GPT-OSS-120B (reasoning high) answers all 558 problems with the efficient
# prompt (greedy + 8 samples), added to multipl-e-v1 as arm gptoss120b-efficient. Then rescore all arms as scores-v5
# (reusing scores-v4 counts), summary, and headroom (best known answer now includes GPT-OSS).
# Usage (as vad6929): bash submit_bench_teacher.sh
set -euo pipefail
cd -- "$(dirname -- "${BASH_SOURCE[0]}")"
unset SBATCH_EXPORT SBATCH_GET_USER_ENV SLURM_GET_USER_ENV SBATCH_HOLD SBATCH_DEPENDENCY
export SLURM_EXPORT_ENV=ALL
out="${SCRATCH:?}/assembly-aware/bench/multipl-e-v1"
test -s "$out/config.json" && test -d "$out/scores-v4" && test ! -e "$out/scores-v5"
grep -q -- 'def teacher' bench_tools/multipl_bench.py && grep -q 'teacher' nyu_bench_gpu.sbatch
mkdir -p logs
k=--kill-on-invalid-dep=yes
sub() { local id; id=$(sbatch --parsable "$@"); [[ -n "$id" ]] || exit 1; echo "${id%%;*}"; }
t=$(sub --time=10:00:00 nyu_bench_gpu.sbatch teacher "$out" gptoss120b-efficient:gptoss:efficient)
s=$(sub $k --dependency=afterok:$t --cpus-per-task=24 --time=04:00:00 nyu_bench_cpu.sbatch score "$out" \
      --scores-name scores-v5 --reuse-counts "$out/scores-v4" 2>/dev/null || \
    sub $k --dependency=afterok:$t --time=04:00:00 nyu_bench_cpu.sbatch score "$out" \
      --scores-name scores-v5 --reuse-counts "$out/scores-v4")
m=$(sub --dependency=afterany:$s --cpus-per-task=1 --time=00:20:00 nyu_bench_cpu.sbatch summary "$out" --scores-name scores-v5)
h=$(sub --dependency=afterany:$s --cpus-per-task=1 --time=00:20:00 nyu_bench_cpu.sbatch headroom "$out" --scores-name scores-v5)
echo "multipl-e gpt-oss arm ($(id -un), $(date -Is)): teacher $t score $s summary $m headroom $h" | tee -a "$out/jobs.txt"
