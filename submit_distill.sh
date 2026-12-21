#!/bin/bash
# Distil GPT-OSS-120B's lean answers into Qwen (fresh rank-8 LoRA), then test it.
#   setup    copy the plan (efficient prompt, training split) from rl-speed round 2's training best-of-8 run
#   teacher  (2 GPU, <=12 h) GPT-OSS-120B, reasoning medium, greedy + 8 samples per training problem
#   score    frozen verifier (array), summary, pool on the large training inputs (scaletest/train-v1, pool "distill")
#   train    (1 GPU) leanest correct teacher program with >=2% fewer instructions than the seed, per problem
#   test     CodeNet validation (efficient prompt) + rescore; MultiPL-E arm distill-efficient, scores-v6, headroom
# Validation only; the evaluation split is not touched. Usage (as vad6929): bash submit_distill.sh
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
source_run="$exp/rl-speed/round2/train-bestof"
source_adapter="$exp/rl-speed/round1/training/adapter"
d="$exp/distill"
for x in "$source_run/plan.json" "$source_run/scores" "$source_adapter/adapter_model.safetensors" \
         "$bench/scores-v5" "$train_out/build_summary.json" "$val_out/build_summary.json"; do
  test -e "$x" || { echo "missing $x" >&2; exit 1; }
done
test ! -e "$d" || { echo "$d already exists" >&2; exit 1; }
test ! -e "$bench/scores-v6" || { echo "$bench/scores-v6 already exists" >&2; exit 1; }
mkdir -p logs "$d"
python3 distill_tools/distill.py setup --run "$d/teacher-bestof" --source "$source_run"
k=--kill-on-invalid-dep=yes
sub() { local id; id=$(sbatch --parsable "$@"); [[ -n "$id" ]] || exit 1; echo "${id%%;*}"; }
T="--export=ALL,BESTOF_SPLIT=training,BESTOF_ADAPTER=$source_adapter,BESTOF_SEEDS=$seeds,BESTOF_PROMPT=efficient,BESTOF_DRAW_OFFSET=32"
t=$(sub nyu_distill_teacher.sbatch "$d/teacher-bestof")
s=$(sub $T $k --dependency=afterok:$t --array=0-29 nyu_bestof_score.sbatch "$d/teacher-bestof")
m=$(sub $T $k --dependency=afterany:$s nyu_bestof_summary.sbatch "$d/teacher-bestof")
export SCALETEST_EXTRA="--pool-name distill"
o=$(sub $k --dependency=afterok:$m --time=08:00:00 nyu_scaletest_cpu.sbatch pool "$train_out" "$d/teacher-bestof")
unset SCALETEST_EXTRA
u=$(sub $k --dependency=afterok:$o nyu_distill_train.sbatch "$d/teacher-bestof" "$train_out/distill" "$d/training-run")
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
echo "distill ($(id -un), $(date -Is)): teacher $t score $s summary $m pool $o train $u; val prepare $a generate $b" \
     "score $c summary $e rescore $x codenet-summary $z; multipl-e generate $g score $p summary $q headroom $h" \
  | tee -a "$d/jobs.txt"
