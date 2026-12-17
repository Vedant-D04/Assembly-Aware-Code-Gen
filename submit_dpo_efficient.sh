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
for a in "$out/scratch-train/training/adapter" "$out/dpo-safe/training/adapter"; do
  test -r "$a/adapter_model.safetensors" || { echo "missing adapter $a" >&2; exit 1; }
done
for d in statement-dpo-efficient dpo-safe-efficient; do
  test ! -e "$out/$d" || { echo "$out/$d already exists; not resubmitting" >&2; exit 1; }
done
mkdir -p logs
k=--kill-on-invalid-dep=yes
sub() { local id; id=$(sbatch --parsable "$@"); [[ -n "$id" ]] || exit 1; echo "${id%%;*}"; }
chain() {  # folder adapter prompt
  local V="--export=ALL,BESTOF_SPLIT=validation,BESTOF_ADAPTER=$2,BESTOF_SEEDS=$seeds,BESTOF_PROMPT=$3" p g s m
  p=$(sub $V nyu_bestof_prepare.sbatch "$out/$1")
  g=$(sub $V $k --dependency=afterok:$p --time=02:00:00 nyu_bestof_generate.sbatch "$out/$1")
  s=$(sub $V $k --dependency=afterok:$g --time=01:30:00 nyu_bestof_score.sbatch "$out/$1")
  m=$(sub $V $k --dependency=afterany:$s nyu_bestof_summary.sbatch "$out/$1")
  echo "$1: prepare $p, generate $g, score $s, summary $m"
}
{
  echo "DPO + efficient prompt submitted by $(id -un) on $(date -Is)"
  chain statement-dpo-efficient "$out/scratch-train/training/adapter" efficient
  chain dpo-safe-efficient "$out/dpo-safe/training/adapter" efficient
} | tee -a "$out/jobs.txt"
