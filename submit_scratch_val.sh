#!/bin/bash
# From-scratch test: the model gets only the problem statement (no program, no assembly, no request to optimize).
# Each answer is scored against the typical (median-human) seed: correct, lower weighted count, not slower = win.
# Usage: bash submit_scratch_val.sh EXPERT_DIR SEEDS [TRAINING_JOB]
#   Queues the base model now, and the expert-iteration DPO and GRPO adapters after TRAINING_JOB.
set -euo pipefail
umask 077
cd -- "$(dirname -- "${BASH_SOURCE[0]}")"
out="${1:?Pass the expert-iteration folder}"; seeds="${2:?Pass the seeds folder}"; wait_for="${3:-}"
grep -q 'BESTOF_PROMPT' bestof_tools/bestof.py || { echo "bestof.py lacks the scratch prompt" >&2; exit 1; }
unset SBATCH_EXPORT SBATCH_GET_USER_ENV SLURM_GET_USER_ENV SBATCH_HOLD SBATCH_DEPENDENCY
export SLURM_EXPORT_ENV=ALL
submit() { local id; id=$(sbatch --parsable "$@"); [[ -n "$id" ]] || exit 1; echo "${id%%;*}"; }
k="--kill-on-invalid-dep=yes"
val() {  # folder adapter after
  local V="--export=ALL,BESTOF_SPLIT=validation,BESTOF_ADAPTER=$2,BESTOF_SEEDS=$seeds,BESTOF_PROMPT=scratch" d=() a b c e
  [[ -n "$3" ]] && d=($k --dependency=afterok:$3)
  a=$(submit $V "${d[@]}" nyu_bestof_prepare.sbatch "$1")
  b=$(submit $V $k --dependency=afterok:$a nyu_bestof_generate.sbatch "$1")
  c=$(submit $V $k --dependency=afterok:$b nyu_bestof_score.sbatch "$1")
  e=$(submit $V $k --dependency=afterany:$c nyu_bestof_summary.sbatch "$1")
  echo "prepare $a, generate $b, score $c (array 0-9), summary $e"
}
{
  printf 'From scratch, base model: %s\n' "$(val "$out/scratch-base" none "")"
  if [[ -n "$wait_for" ]]; then
    printf 'From scratch, DPO adapter: %s\n' "$(val "$out/scratch-dpo" "$out/training/adapter" "$wait_for")"
    printf 'From scratch, GRPO adapter: %s\n' "$(val "$out/scratch-grpo" "$out/grpo/adapter" "$wait_for")"
  fi
} | tee -a "$out/jobs.txt"
