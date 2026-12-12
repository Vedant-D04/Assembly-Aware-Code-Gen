#!/bin/bash
# Queue the 12 Dec follow-ups on expert-iter.UMQOh4: two prompted baselines (efficient, generic) for the untrained
# model from scratch, the GRPO rerun alone on 1xA100, and a safer DPO round, each trained model tested on rewrite
# and from scratch. Usage: bash submit_followups.sh
set -euo pipefail
cd -- "$(dirname -- "${BASH_SOURCE[0]}")"
grep -q GENERIC_PROMPT bestof_tools/bestof.py && grep -q EFFICIENT_PROMPT bestof_tools/bestof.py
unset SBATCH_EXPORT SBATCH_GET_USER_ENV SLURM_GET_USER_ENV SBATCH_HOLD SBATCH_DEPENDENCY
export SLURM_EXPORT_ENV=ALL
work="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
out="$work/sft/runs/expert-iter.UMQOh4"
seeds="$work/grpo/human-optimization-training/seeds-typical"
test -s "$out/training/adapter/adapter_config.json" && test -d "$seeds"
for d in efficient-base generic-base grpo-1gpu grpo-typical grpo-scratch dpo-safe dpo-safe-typical dpo-safe-scratch; do
  test ! -e "$out/$d" || { echo "$out/$d already exists; not resubmitting" >&2; exit 1; }
done
k=--kill-on-invalid-dep=yes
sub() { local id; id=$(sbatch --parsable "$@"); [[ -n "$id" ]] || exit 1; echo "${id%%;*}"; }
chain() {  # folder adapter prompt after_job
  local V="--export=ALL,BESTOF_SPLIT=validation,BESTOF_ADAPTER=$2,BESTOF_SEEDS=$seeds,BESTOF_PROMPT=$3" d=() p g s m
  [[ -n "$4" ]] && d=($k --dependency=afterok:$4)
  p=$(sub $V "${d[@]}" nyu_bestof_prepare.sbatch "$out/$1")
  g=$(sub $V $k --dependency=afterok:$p --time=02:00:00 nyu_bestof_generate.sbatch "$out/$1")
  s=$(sub $V $k --dependency=afterok:$g --time=01:30:00 nyu_bestof_score.sbatch "$out/$1")
  m=$(sub $V $k --dependency=afterany:$s nyu_bestof_summary.sbatch "$out/$1")
  echo "$1: prepare $p, generate $g, score $s, summary $m"
}
rl=$(sub --time=04:00:00 nyu_grpo_step.sbatch "$out/train-bestof" "$out/humans" none "$out/grpo-1gpu" --learning-rate 1e-5)
mkdir -p "$out/dpo-safe"
ds=$(sub --time=04:00:00 nyu_dpo_train.sbatch "$out/train-bestof" "$out/dpo-safe" none \
     --humans-dir "$out/humans" --refine-dirs "$out/refine1" "$out/refine2" \
     --direction-pairs 1 --correctness-pairs 2 --unchanged-pairs 0 --beta 0.5 --learning-rate 5e-6 --epochs 1)
{
  chain efficient-base none efficient ""
  chain generic-base none generic ""
  echo "RL training (1xA100): $rl"
  chain grpo-typical "$out/grpo-1gpu/adapter" rewrite "$rl"
  chain grpo-scratch "$out/grpo-1gpu/adapter" scratch "$rl"
  echo "Safer DPO training (1xA100): $ds"
  chain dpo-safe-typical "$out/dpo-safe/training/adapter" rewrite "$ds"
  chain dpo-safe-scratch "$out/dpo-safe/training/adapter" scratch "$ds"
} | tee -a "$out/jobs.txt"
