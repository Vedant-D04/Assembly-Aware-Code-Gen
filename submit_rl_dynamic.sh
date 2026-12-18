#!/bin/bash
# On-policy RL with the executed-instruction reward, ROUNDS rounds (default 3), starting from dpo-safe.
# Each round, with the current adapter and the efficient prompt:
#   1 best of 8 on the training problems (prepare, generate on 2 GPUs, verifier score, summary)
#   2 pool (CPU): run every strong-correct sample on the large training inputs (scaletest/train-v1) with valgrind
#   3 update (1 GPU): grpo_step.py --reward dynamic
#        broken -1 | fails any test 0 | correct 1 + (min-max of -ln instructions within the group, spread <= 1)
#        RLOO advantages; groups with equal rewards skipped; checkpoint every 25 steps
#   4 test: the new adapter on the 100 validation problems (efficient prompt), then all rounds on the
#     validation large inputs (scaletest/v1) and a summary that includes dpo-safe-efficient as the start point.
# Validation only; the evaluation split is not touched. Usage (as vad6929): bash submit_rl_dynamic.sh [ROUNDS]
set -euo pipefail
cd -- "$(dirname -- "${BASH_SOURCE[0]}")"
unset SBATCH_EXPORT SBATCH_GET_USER_ENV SLURM_GET_USER_ENV SBATCH_HOLD SBATCH_DEPENDENCY
export SLURM_EXPORT_ENV=ALL
rounds="${1:-3}"
work="${SCRATCH:?}/assembly-aware"
exp="$work/sft/runs/expert-iter.UMQOh4"
seeds="$work/grpo/human-optimization-training/seeds-typical"
train_out="$work/scaletest/train-v1"
val_out="$work/scaletest/v1"
start="$exp/dpo-safe/training/adapter"
rl="$exp/rl-dynamic"
for x in "$start/adapter_model.safetensors" "$exp/train-bestof/prepared.json" "$train_out/build_summary.json" \
         "$val_out/build_summary.json" "$seeds/training/manifest.json" "$exp/dpo-safe-efficient/bestof_summary.json"; do
  test -e "$x" || { echo "missing $x" >&2; exit 1; }
done
grep -q -- '"--pool-name"' scaletest_tools/scaletest.py && grep -q -- '"--reward"' bestof_tools/grpo_step.py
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
  T="--export=ALL,BESTOF_SPLIT=training,BESTOF_ADAPTER=$parent,BESTOF_SEEDS=$seeds,BESTOF_PROMPT=efficient,BESTOF_DRAW_OFFSET=$((8 * (r - 1)))"
  p=$(sub $T "${dep[@]}" --time=03:00:00 nyu_bestof_prepare.sbatch "$d/train-bestof")
  g=$(sub $T $k --dependency=afterok:$p --time=05:00:00 nyu_bestof_generate.sbatch "$d/train-bestof")
  s=$(sub $T $k --dependency=afterok:$g --array=0-29 nyu_bestof_score.sbatch "$d/train-bestof")
  m=$(sub $T $k --dependency=afterany:$s nyu_bestof_summary.sbatch "$d/train-bestof")
  export SCALETEST_EXTRA="--pool-name rl-round$r"
  o=$(sub $k --dependency=afterok:$m --time=08:00:00 nyu_scaletest_cpu.sbatch pool "$train_out" "$d/train-bestof")
  unset SCALETEST_EXTRA
  u=$(sub $k --dependency=afterok:$o nyu_rl_dynamic.sbatch "$d/train-bestof" "$train_out/rl-round$r" "$parent" \
      "$d/training" --learning-rate 1e-5)
  V="--export=ALL,BESTOF_SPLIT=validation,BESTOF_ADAPTER=$d/training/adapter,BESTOF_SEEDS=$seeds,BESTOF_PROMPT=efficient"
  a=$(sub $V $k --dependency=afterok:$u nyu_bestof_prepare.sbatch "$d/rl-r$r-val")
  b=$(sub $V $k --dependency=afterok:$a --time=02:00:00 nyu_bestof_generate.sbatch "$d/rl-r$r-val")
  c=$(sub $V $k --dependency=afterok:$b --time=01:30:00 nyu_bestof_score.sbatch "$d/rl-r$r-val")
  e=$(sub $V $k --dependency=afterany:$c nyu_bestof_summary.sbatch "$d/rl-r$r-val")
  x=$(sub $k --dependency=afterok:$e --time=02:00:00 nyu_scaletest_cpu.sbatch rescore "$val_out" "$d/rl-r$r-val")
  echo "rl-dynamic round $r ($(id -un), $(date -Is)): prepare $p generate $g score $s summary $m pool $o update $u;" \
       "test prepare $a generate $b score $c summary $e rescore $x" | tee -a "$rl/jobs.txt"
  rescores+=("$x"); tested+=("$d/rl-r$r-val")
  parent="$d/training/adapter"; after="$u"
done
deps=$(IFS=:; echo "${rescores[*]}")
old=()
for r in scratch-base dpo-scratch val-typical-base dpo-typical statement-dpo-efficient dpo-safe-efficient \
         dpo-safe-scratch-v2 efficient-base-v2 dyn-safe-efficient dyn-safe-scratch dyn-statement-efficient \
         dyn-statement-scratch; do old+=("$exp/$r"); done
# afterany: rounds that finished are summarised even if a later round failed (missing ones are listed as such).
z=$(sub --dependency=afterany:$deps --cpus-per-task=1 --time=00:20:00 nyu_scaletest_cpu.sbatch summary "$val_out" \
    "${old[@]}" "${tested[@]}")
echo "rl-dynamic summary $z" | tee -a "$rl/jobs.txt"
