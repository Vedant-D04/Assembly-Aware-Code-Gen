#!/bin/bash
# Replace a queued single-GPU DPO job of an expert-iteration run with one 2-GPU job that trains DPO and a GRPO step
# side by side, then validate the GRPO adapter too. The DPO validations keep their place in the queue.
# Usage: bash submit_pair_train.sh EXPERT_DIR PARENT WAIT_JOBS OLD_DPO_JOB DPO_VAL_PREPARE_JOBS SEEDS
#   e.g. bash submit_pair_train.sh .../expert-iter.UMQOh4 none 73186:73178 73187 73188,73192 .../seeds-typical
set -euo pipefail
umask 077
cd -- "$(dirname -- "${BASH_SOURCE[0]}")"
work="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
out="${1:?}"; parent="${2:?}"; wait_for="${3:?}"; old="${4:?}"; vals="${5:?}"; seeds="${6:?}"
test -d "$out" && test -s nyu_pair_train.sbatch && grep -q 'base = str(args.parent_adapter) == "none"' bestof_tools/grpo_step.py
unset SBATCH_EXPORT SBATCH_GET_USER_ENV SLURM_GET_USER_ENV SBATCH_HOLD SBATCH_DEPENDENCY
export SLURM_EXPORT_ENV=ALL
submit() { local id; id=$(sbatch --parsable "$@"); echo "${id%%;*}"; }
k="--kill-on-invalid-dep=yes"
pt=$(submit $k --dependency=afterok:$wait_for nyu_pair_train.sbatch "$out" "$parent")
[[ -n "$pt" ]] || { echo "pair job was not submitted" >&2; exit 1; }
# NYU refuses user changes to a waiting job's dependency, so cancel the old DPO job (its validations are cancelled
# with it) and queue the DPO validations again behind the pair job.
scancel "$old"
val() {  # folder adapter seeds
  local V="--export=ALL,BESTOF_SPLIT=validation,BESTOF_ADAPTER=$2,BESTOF_SEEDS=$3" a b c e
  a=$(submit $V $k --dependency=afterok:$pt nyu_bestof_prepare.sbatch "$1")
  b=$(submit $V $k --dependency=afterok:$a nyu_bestof_generate.sbatch "$1")
  c=$(submit $V $k --dependency=afterok:$b nyu_bestof_score.sbatch "$1")
  e=$(submit $V $k --dependency=afterany:$c nyu_bestof_summary.sbatch "$1")
  echo "prepare $a, generate $b, score $c (array 0-9), summary $e"
}
v0=$(val "$out/val-typical" "$out/training/adapter" "$seeds")
v9=$(val "$out/val-fastest" "$out/training/adapter" "$work/grpo/human-optimization-training/seeds-56067")
v1=$(val "$out/val-typical-grpo" "$out/grpo/adapter" "$seeds")
v2=$(val "$out/val-fastest-grpo" "$out/grpo/adapter" "$work/grpo/human-optimization-training/seeds-56067")
{
  printf 'Pair training (DPO GPU 0 + GRPO GPU 1): %s, replaces %s (its validations %s were cancelled)\n' "$pt" "$old" "$vals"
  printf 'Validation, DPO adapter, typical seeds: %s\n' "$v0"
  printf 'Validation, DPO adapter, fastest seeds: %s\n' "$v9"
  printf 'Validation, GRPO adapter, typical seeds: %s\n' "$v1"
  printf 'Validation, GRPO adapter, fastest seeds: %s\n' "$v2"
} | tee -a "$out/jobs.txt"
