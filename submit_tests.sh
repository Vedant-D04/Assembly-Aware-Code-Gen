#!/bin/bash
# Queue every pending test for expert-iter.UMQOh4. Meant to run under a teammate's account (their own CPU allowance)
# against vad6929's shared files, after share_with_teammate.sh. The training jobs stay under vad6929.
# Usage: export SCRATCH=/scratch/vad6929; bash submit_tests.sh RL_TRAIN_JOB SAFE_DPO_TRAIN_JOB
#    or: export SCRATCH=/scratch/vad6929; bash submit_tests.sh new     (also submits both training jobs itself)
set -euo pipefail
cd -- "$(dirname -- "${BASH_SOURCE[0]}")"
rl="${1:?Pass the RL training job ID, or new}"; ds="${2:-}"
[[ -n "${SCRATCH:-}" ]] || { echo "export SCRATCH=/scratch/vad6929 first" >&2; exit 1; }
grep -q GENERIC_PROMPT bestof_tools/bestof.py && grep -q EFFICIENT_PROMPT bestof_tools/bestof.py
unset SBATCH_EXPORT SBATCH_GET_USER_ENV SLURM_GET_USER_ENV SBATCH_HOLD SBATCH_DEPENDENCY
export SLURM_EXPORT_ENV=ALL
work="$SCRATCH/assembly-aware"
out="$work/sft/runs/expert-iter.UMQOh4"
seeds="$work/grpo/human-optimization-training/seeds-typical"
test -r "$out/scratch-scratchdpo/prepared.json" && test -d "$seeds" && test -w "$out"
for d in efficient-base generic-base grpo-typical grpo-scratch dpo-safe-typical dpo-safe-scratch; do
  test ! -e "$out/$d" || { echo "$out/$d already exists; not resubmitting" >&2; exit 1; }
done
test ! -e "$out/scratch-scratchdpo/scores" || { echo "scratch-scratchdpo already scored" >&2; exit 1; }
mkdir -p logs
k=--kill-on-invalid-dep=yes
sub() { local id; id=$(sbatch --parsable "$@"); [[ -n "$id" ]] || exit 1; echo "${id%%;*}"; }
if [[ "$rl" == new ]]; then
  test ! -e "$out/grpo-1gpu" && test ! -e "$out/dpo-safe/training" || { echo "training output already exists" >&2; exit 1; }
  rl=$(sub --time=04:00:00 nyu_grpo_step.sbatch "$out/train-bestof" "$out/humans" none "$out/grpo-1gpu" --learning-rate 1e-5)
  mkdir -p "$out/dpo-safe"
  ds=$(sub --time=04:00:00 nyu_dpo_train.sbatch "$out/train-bestof" "$out/dpo-safe" none \
       --humans-dir "$out/humans" --refine-dirs "$out/refine1" "$out/refine2" \
       --direction-pairs 1 --correctness-pairs 2 --unchanged-pairs 0 --beta 0.5 --learning-rate 5e-6 --epochs 1)
  echo "Training submitted by $(id -un): RL $rl, safer DPO $ds" | tee -a "$out/jobs.txt"
fi
[[ -n "$ds" ]] || { echo "Pass both training job IDs, or new" >&2; exit 1; }
chain() {  # folder adapter prompt after_job skip_prepare
  local V="--export=ALL,BESTOF_SPLIT=validation,BESTOF_ADAPTER=$2,BESTOF_SEEDS=$seeds,BESTOF_PROMPT=$3" d=() p=done g s m
  [[ -n "$4" ]] && d=($k --dependency=afterok:$4)
  if [[ "${5:-}" == yes ]]; then g=$(sub $V --time=02:00:00 nyu_bestof_generate.sbatch "$out/$1")
  else
    p=$(sub $V "${d[@]}" nyu_bestof_prepare.sbatch "$out/$1")
    g=$(sub $V $k --dependency=afterok:$p --time=02:00:00 nyu_bestof_generate.sbatch "$out/$1")
  fi
  s=$(sub $V $k --dependency=afterok:$g --time=01:30:00 nyu_bestof_score.sbatch "$out/$1")
  m=$(sub $V $k --dependency=afterany:$s nyu_bestof_summary.sbatch "$out/$1")
  echo "$1: prepare $p, generate $g, score $s, summary $m"
}
{
  echo "Tests submitted by $(id -un) with SCRATCH=$SCRATCH (RL training $rl, safer DPO training $ds)"
  chain efficient-base none efficient ""
  chain generic-base none generic ""
  chain scratch-scratchdpo "$out/scratch-train/training/adapter" scratch "" yes
  chain grpo-typical "$out/grpo-1gpu/adapter" rewrite "$rl"
  chain grpo-scratch "$out/grpo-1gpu/adapter" scratch "$rl"
  chain dpo-safe-typical "$out/dpo-safe/training/adapter" rewrite "$ds"
  chain dpo-safe-scratch "$out/dpo-safe/training/adapter" scratch "$ds"
} | tee -a "$out/jobs.txt"
