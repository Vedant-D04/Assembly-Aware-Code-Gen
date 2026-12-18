#!/bin/bash
# Easier external benchmark: MultiPL-E HumanEval-C++ (161) + MBPP-C++ (397), base vs trained.
#   drivers  (2 GPU, now)              GPT-OSS-120B writes a large-input stress driver per problem
#   generate (2 GPU, after RL round 3) greedy + 8 samples per problem for each arm below
#   score    (CPU)                     MultiPL-E asserts; then the driver at SCALE 0.25 and 1.0, oracle = majority of
#                                      passing answers; executed instructions inside the function (callgrind)
#   summary  (CPU)                     pass@1, any@8, and instructions vs base-plain's greedy answer
# Arms whose adapter is missing when generate starts (e.g. a failed RL round) are skipped.
# Usage (as vad6929): bash submit_bench.sh [JOB_TO_WAIT_FOR, default 84276 = RL round 3 update]
set -euo pipefail
cd -- "$(dirname -- "${BASH_SOURCE[0]}")"
unset SBATCH_EXPORT SBATCH_GET_USER_ENV SLURM_GET_USER_ENV SBATCH_HOLD SBATCH_DEPENDENCY
export SLURM_EXPORT_ENV=ALL
wait_for="${1:-84276}"
work="${SCRATCH:?}/assembly-aware"
exp="$work/sft/runs/expert-iter.UMQOh4"
rl="$exp/rl-dynamic"
out="$work/bench/multipl-e-v1"
test -s bench_tools/data/humaneval-cpp.json && test -s bench_tools/data/mbpp-cpp.json
test -r "$exp/dpo-safe/training/adapter/adapter_model.safetensors"
test ! -e "$out/config.json" || { echo "$out already prepared; use a new folder" >&2; exit 1; }
command -v valgrind >/dev/null || echo "warning: valgrind not on this login node; the CPU job checks again" >&2
mkdir -p logs "$out"
arms=(base-plain:none:plain base-efficient:none:efficient
      "dpo-safe-efficient:$exp/dpo-safe/training/adapter:efficient"
      "rl-r1-efficient:$rl/round1/training/adapter:efficient"
      "rl-r2-efficient:$rl/round2/training/adapter:efficient"
      "rl-r3-efficient:$rl/round3/training/adapter:efficient")
k=--kill-on-invalid-dep=yes
sub() { local id; id=$(sbatch --parsable "$@"); [[ -n "$id" ]] || exit 1; echo "${id%%;*}"; }
d=$(sub --time=02:00:00 nyu_bench_gpu.sbatch drivers "$out")
g=$(sub --dependency=afterany:$wait_for nyu_bench_gpu.sbatch generate "$out" "${arms[@]}")
s=$(sub $k --dependency=afterok:$d:$g nyu_bench_cpu.sbatch score "$out")
m=$(sub --dependency=afterany:$s --cpus-per-task=1 --time=00:20:00 nyu_bench_cpu.sbatch summary "$out")
echo "multipl-e bench ($(id -un), $(date -Is)): drivers $d generate $g score $s summary $m" | tee -a "$out/jobs.txt"
