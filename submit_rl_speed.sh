#!/bin/bash
# Speed-weighted RL, ROUNDS rounds (default 2), starting from rl-dynamic round 3.
# Same loop as submit_rl_dynamic.sh (train best of 8 -> pool on large training inputs -> update -> validation +
# rescore), but the update uses grpo_step.py --reward speed, anchored on the seed instead of the group:
#   broken -1 | fails any test 0 | correct and slower 0.25 | correct, same speed 0.5 | leaner 1 + min(1, log2(1/r))
# Fresh draws: draw offset 24 + 8(r-1), after the 24 used by rl-dynamic.
# Afterwards: MultiPL-E arms rl-s1/s2-efficient added to multipl-e-v1, scored as scores-v4 (reusing v3 counts),
# and a CodeNet validation summary with rl-dynamic round 3 as the start point.
# Validation only; the evaluation split is not touched. Usage (as vad6929): bash submit_rl_speed.sh [ROUNDS]
set -euo pipefail
cd -- "$(dirname -- "${BASH_SOURCE[0]}")"
unset SBATCH_EXPORT SBATCH_GET_USER_ENV SLURM_GET_USER_ENV SBATCH_HOLD SBATCH_DEPENDENCY
export SLURM_EXPORT_ENV=ALL
rounds="${1:-2}"
work="${SCRATCH:?}/assembly-aware"
exp="$work/sft/runs/expert-iter.UMQOh4"
seeds="$work/grpo/human-optimization-training/seeds-typical"
train_out="$work/scaletest/train-v1"
val_out="$work/scaletest/v1"
start="$exp/rl-dynamic/round3/training/adapter"
rl="$exp/rl-speed"
bench="$work/bench/multipl-e-v1"
for x in "$start/adapter_model.safetensors" "$exp/train-bestof/prepared.json" "$train_out/build_summary.json" \
         "$val_out/build_summary.json" "$seeds/training/manifest.json" "$bench/config.json" "$bench/scores-v3"; do
  test -e "$x" || { echo "missing $x" >&2; exit 1; }
done
grep -q -- '"--pool-name"' scaletest_tools/scaletest.py && grep -q -- '"speed"' bestof_tools/grpo_step.py
test ! -e "$bench/scores-v4" || { echo "$bench/scores-v4 already exists" >&2; exit 1; }
# The large training inputs were checked against train-bestof's seeds; the RL samples must use the same seeds.
python3 - "$exp/train-bestof/prepared.json" "$seeds/training/manifest.json" <<'PY'
import hashlib, json, sys
want = json.load(open(sys.argv[1]))["seed_manifest_sha256"]
have = hashlib.sha256(open(sys.argv[2], "rb").read()).hexdigest()
sys.exit(0 if want == have else "seeds-typical/training differs from the seeds of train-bestof")
PY
test ! -e "$rl" || { echo "$rl already exists" >&2; exit 1; }
bash run_bestof.sh check /dev/null >/dev/null || { echo "bestof import check failed; nothing was submitted." >&2; exit 1; }
mkdir -p logs "$rl"
k=--kill-on-invalid-dep=yes
sub() { local id; id=$(sbatch --parsable "$@"); [[ -n "$id" ]] || exit 1; echo "${id%%;*}"; }
parent="$start"; after=""; rescores=(); tested=()
for r in $(seq 1 "$rounds"); do
  d="$rl/round$r"; mkdir -p "$d"
  dep=(); [[ -n "$after" ]] && dep=($k --dependency=afterok:$after)
  T="--export=ALL,BESTOF_SPLIT=training,BESTOF_ADAPTER=$parent,BESTOF_SEEDS=$seeds,BESTOF_PROMPT=efficient,BESTOF_DRAW_OFFSET=$((24 + 8 * (r - 1)))"
  p=$(sub $T "${dep[@]}" --time=03:00:00 nyu_bestof_prepare.sbatch "$d/train-bestof")
  g=$(sub $T $k --dependency=afterok:$p --time=05:00:00 nyu_bestof_generate.sbatch "$d/train-bestof")
  s=$(sub $T $k --dependency=afterok:$g --array=0-29 nyu_bestof_score.sbatch "$d/train-bestof")
  m=$(sub $T $k --dependency=afterany:$s nyu_bestof_summary.sbatch "$d/train-bestof")
  export SCALETEST_EXTRA="--pool-name rl-speed-round$r"
  o=$(sub $k --dependency=afterok:$m --time=08:00:00 nyu_scaletest_cpu.sbatch pool "$train_out" "$d/train-bestof")
  unset SCALETEST_EXTRA
  u=$(sub $k --dependency=afterok:$o nyu_rl_dynamic.sbatch "$d/train-bestof" "$train_out/rl-speed-round$r" "$parent" \
      "$d/training" --learning-rate 1e-5 --reward speed)
  V="--export=ALL,BESTOF_SPLIT=validation,BESTOF_ADAPTER=$d/training/adapter,BESTOF_SEEDS=$seeds,BESTOF_PROMPT=efficient"
  a=$(sub $V $k --dependency=afterok:$u nyu_bestof_prepare.sbatch "$d/rs-r$r-val")
  b=$(sub $V $k --dependency=afterok:$a --time=02:00:00 nyu_bestof_generate.sbatch "$d/rs-r$r-val")
  c=$(sub $V $k --dependency=afterok:$b --time=01:30:00 nyu_bestof_score.sbatch "$d/rs-r$r-val")
  e=$(sub $V $k --dependency=afterany:$c nyu_bestof_summary.sbatch "$d/rs-r$r-val")
  x=$(sub $k --dependency=afterok:$e --time=02:00:00 nyu_scaletest_cpu.sbatch rescore "$val_out" "$d/rs-r$r-val")
  echo "rl-speed round $r ($(id -un), $(date -Is)): prepare $p generate $g score $s summary $m pool $o update $u;" \
       "test prepare $a generate $b score $c summary $e rescore $x" | tee -a "$rl/jobs.txt"
  rescores+=("$x"); tested+=("$d/rs-r$r-val")
  parent="$d/training/adapter"; after="$u"
done
deps=$(IFS=:; echo "${rescores[*]}")
old=("$exp/dpo-safe-efficient")
for r in 1 2 3; do old+=("$exp/rl-dynamic/round$r/rl-r$r-val"); done
# afterany: rounds that finished are summarised even if a later round failed (missing ones are listed as such).
z=$(sub --dependency=afterany:$deps --cpus-per-task=1 --time=00:20:00 nyu_scaletest_cpu.sbatch summary "$val_out" \
    "${old[@]}" "${tested[@]}")
echo "rl-speed summary $z" | tee -a "$rl/jobs.txt"
# MultiPL-E: add the new arms (prepare skips an arm whose adapter is missing), generate, rescore all arms.
arms=(); for r in $(seq 1 "$rounds"); do arms+=("rl-s$r-efficient:$rl/round$r/training/adapter:efficient"); done
g=$(sub --dependency=afterany:$after --time=03:00:00 nyu_bench_gpu.sbatch generate "$bench" "${arms[@]}")
s=$(sub $k --dependency=afterok:$g --cpus-per-task=24 --time=04:00:00 nyu_bench_cpu.sbatch score "$bench" \
      --scores-name scores-v4 --reuse-counts "$bench/scores-v3" 2>/dev/null || \
    sub $k --dependency=afterok:$g --time=04:00:00 nyu_bench_cpu.sbatch score "$bench" \
      --scores-name scores-v4 --reuse-counts "$bench/scores-v3")
m=$(sub --dependency=afterany:$s --cpus-per-task=1 --time=00:20:00 nyu_bench_cpu.sbatch summary "$bench" \
      --scores-name scores-v4)
echo "rl-speed multipl-e: generate $g score $s summary $m" | tee -a "$rl/jobs.txt" "$bench/jobs.txt"
