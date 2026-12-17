#!/bin/bash
# Immediate experiment 1 (post-presentation): do the trained adapters gain anything from the efficient prompt?
# Same validation problems, seeds, engine and scoring as the expert-iter.UMQOh4 tests; only the prompt changes.
#   statement-dpo-efficient : statement-trained DPO adapter (scratch-scratchdpo) + EFFICIENT_PROMPT
#   dpo-safe-efficient      : correctness-oriented DPO adapter (dpo-safe-scratch) + EFFICIENT_PROMPT
# Compare against scratch-scratchdpo / dpo-safe-scratch (same adapter, plain prompt) and efficient-base (no adapter).
# Usage (as vad6929): bash submit_dpo_efficient.sh
set -euo pipefail
cd -- "$(dirname -- "${BASH_SOURCE[0]}")"
grep -q EFFICIENT_PROMPT bestof_tools/bestof.py
unset SBATCH_EXPORT SBATCH_GET_USER_ENV SLURM_GET_USER_ENV SBATCH_HOLD SBATCH_DEPENDENCY
export SLURM_EXPORT_ENV=ALL
work="${SCRATCH:?}/assembly-aware"
out="$work/sft/runs/expert-iter.UMQOh4"
seeds="$work/grpo/human-optimization-training/seeds-typical"
test -d "$seeds" && test -w "$out"
test -r "$out/scratch-train/training/adapter/adapter_model.safetensors" || { echo "missing statement-DPO adapter" >&2; exit 1; }
for d in statement-dpo-efficient dpo-safe-efficient; do
  test ! -e "$out/$d" || { echo "$out/$d already exists; not resubmitting" >&2; exit 1; }
done
mkdir -p logs
k=--kill-on-invalid-dep=yes
sub() { local id; id=$(sbatch --parsable "$@"); [[ -n "$id" ]] || exit 1; echo "${id%%;*}"; }
# The correctness-oriented DPO adapter was trained under the teammate's account. If it is not in this scratch,
# retrain it here with the identical recipe (same as submit_tests.sh) and make its test wait for training.
ds=""
if ! test -r "$out/dpo-safe/training/adapter/adapter_model.safetensors"; then
  test ! -e "$out/dpo-safe/training" || { echo "$out/dpo-safe/training exists without an adapter; check it first" >&2; exit 1; }
  for x in nyu_dpo_train.sbatch "$out/train-bestof" "$out/humans" "$out/refine1" "$out/refine2"; do
    test -e "$x" || { echo "missing $x (needed to retrain correctness-oriented DPO)" >&2; exit 1; }
  done
  mkdir -p "$out/dpo-safe"
  ds=$(sub --time=04:00:00 nyu_dpo_train.sbatch "$out/train-bestof" "$out/dpo-safe" none \
       --humans-dir "$out/humans" --refine-dirs "$out/refine1" "$out/refine2" \
       --direction-pairs 1 --correctness-pairs 2 --unchanged-pairs 0 --beta 0.5 --learning-rate 5e-6 --epochs 1)
  echo "Retraining correctness-oriented DPO under $(id -un): job $ds" | tee -a "$out/jobs.txt"
fi
chain() {  # folder adapter prompt after_job
  local V="--export=ALL,BESTOF_SPLIT=validation,BESTOF_ADAPTER=$2,BESTOF_SEEDS=$seeds,BESTOF_PROMPT=$3" d=() p g s m
  [[ -n "${4:-}" ]] && d=($k --dependency=afterok:$4)
  p=$(sub $V "${d[@]}" nyu_bestof_prepare.sbatch "$out/$1")
  g=$(sub $V $k --dependency=afterok:$p --time=02:00:00 nyu_bestof_generate.sbatch "$out/$1")
  s=$(sub $V $k --dependency=afterok:$g --time=01:30:00 nyu_bestof_score.sbatch "$out/$1")
  m=$(sub $V $k --dependency=afterany:$s nyu_bestof_summary.sbatch "$out/$1")
  echo "$1: prepare $p, generate $g, score $s, summary $m"
}
{
  echo "DPO + efficient prompt submitted by $(id -un) on $(date -Is)"
  chain statement-dpo-efficient "$out/scratch-train/training/adapter" efficient
  chain dpo-safe-efficient "$out/dpo-safe/training/adapter" efficient "$ds"
} | tee -a "$out/jobs.txt"
