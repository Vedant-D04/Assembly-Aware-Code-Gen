#!/bin/bash
# Resume the distillation after the train job (86490) failed on the pool's missing program text (fixed).
# Teacher, scoring and pool are done; this resubmits train and every test job after it.
# Usage (as vad6929): bash submit_distill_resume.sh
set -euo pipefail
cd -- "$(dirname -- "${BASH_SOURCE[0]}")"
unset SBATCH_EXPORT SBATCH_GET_USER_ENV SLURM_GET_USER_ENV SBATCH_HOLD SBATCH_DEPENDENCY
export SLURM_EXPORT_ENV=ALL
work="${SCRATCH:?}/assembly-aware"
exp="$work/sft/runs/expert-iter.UMQOh4"
seeds="$work/grpo/human-optimization-training/seeds-typical"
train_out="$work/scaletest/train-v1"
val_out="$work/scaletest/v1"
bench="$work/bench/multipl-e-v1"
d="$exp/distill"
test -s "$d/teacher-bestof/bestof_summary.json" && test -d "$train_out/distill"
grep -q 'the pool drops the text' distill_tools/distill.py
rm -rf "$d/training-run"  # the failed run wrote nothing but may have made the folder
test ! -e "$d/distill-val" && test ! -e "$bench/scores-v6"
k=--kill-on-invalid-dep=yes
sub() { local id; id=$(sbatch --parsable "$@"); [[ -n "$id" ]] || exit 1; echo "${id%%;*}"; }
u=$(sub nyu_distill_train.sbatch "$d/teacher-bestof" "$train_out/distill" "$d/training-run")
adapter="$d/training-run/training/adapter"
V="--export=ALL,BESTOF_SPLIT=validation,BESTOF_ADAPTER=$adapter,BESTOF_SEEDS=$seeds,BESTOF_PROMPT=efficient"
a=$(sub $V $k --dependency=afterok:$u nyu_bestof_prepare.sbatch "$d/distill-val")
b=$(sub $V $k --dependency=afterok:$a --time=02:00:00 nyu_bestof_generate.sbatch "$d/distill-val")
c=$(sub $V $k --dependency=afterok:$b --time=01:30:00 nyu_bestof_score.sbatch "$d/distill-val")
e=$(sub $V $k --dependency=afterany:$c nyu_bestof_summary.sbatch "$d/distill-val")
x=$(sub $k --dependency=afterok:$e --time=02:00:00 nyu_scaletest_cpu.sbatch rescore "$val_out" "$d/distill-val")
z=$(sub --dependency=afterany:$x --cpus-per-task=1 --time=00:20:00 nyu_scaletest_cpu.sbatch summary "$val_out" \
    "$exp/dpo-safe-efficient" "$exp/rl-speed/round1/rs-r1-val" "$exp/rl-speed/round2/rs-r2-val" "$d/distill-val")
g=$(sub $k --dependency=afterok:$u --time=03:00:00 nyu_bench_gpu.sbatch generate "$bench" "distill-efficient:$adapter:efficient")
p=$(sub $k --dependency=afterok:$g --cpus-per-task=24 --time=04:00:00 nyu_bench_cpu.sbatch score "$bench" \
      --scores-name scores-v6 --reuse-counts "$bench/scores-v5" 2>/dev/null || \
    sub $k --dependency=afterok:$g --time=04:00:00 nyu_bench_cpu.sbatch score "$bench" \
      --scores-name scores-v6 --reuse-counts "$bench/scores-v5")
q=$(sub --dependency=afterany:$p --cpus-per-task=1 --time=00:20:00 nyu_bench_cpu.sbatch summary "$bench" --scores-name scores-v6)
h=$(sub --dependency=afterany:$p --cpus-per-task=1 --time=00:20:00 nyu_bench_cpu.sbatch headroom "$bench" --scores-name scores-v6)
echo "distill resume ($(id -un), $(date -Is)): train $u; val prepare $a generate $b score $c summary $e rescore $x" \
     "codenet-summary $z; multipl-e generate $g score $p summary $q headroom $h" | tee -a "$d/jobs.txt"
