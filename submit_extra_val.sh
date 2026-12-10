#!/bin/bash
# Two extra validation best-of-8 runs, independent of the DPO round 2 and GRPO jobs:
#   base-val.*   : the untrained Qwen2.5-Coder-14B-Instruct (no adapter), same prompts, seeds and scoring.
#   dpo1-noise.* : the round 1 DPO adapter again, with draws 9-16 (fresh sampling seeds) to measure run-to-run noise.
# Usage: bash submit_extra_val.sh ROUND1_FOLDER
set -euo pipefail
umask 077
cd -- "$(dirname -- "${BASH_SOURCE[0]}")"
work="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
round1="${1:?Pass the round 1 DPO folder}"
adapter="$round1/training/adapter"
test -s "$adapter/adapter_model.safetensors"
bash run_bestof.sh check /dev/null >/dev/null || { echo "bestof import check failed; nothing was submitted." >&2; exit 1; }
mkdir -p logs
unset SBATCH_EXPORT SBATCH_GET_USER_ENV SLURM_GET_USER_ENV SBATCH_HOLD SBATCH_DEPENDENCY
export SLURM_EXPORT_ENV=ALL
submit() { local id; id=$(sbatch --parsable "$@"); echo "${id%%;*}"; }
k="--kill-on-invalid-dep=yes"
chain() {  # label adapter offset
  local run; run=$(mktemp -d -u "$work/sft/runs/$1.XXXXXX")
  local V="--export=ALL,BESTOF_SPLIT=validation,BESTOF_ADAPTER=$2,BESTOF_DRAW_OFFSET=$3"
  local p g s m
  p=$(submit $V nyu_bestof_prepare.sbatch "$run")
  g=$(submit $V $k --dependency=afterok:$p nyu_bestof_generate.sbatch "$run")
  s=$(submit $V $k --dependency=afterok:$g nyu_bestof_score.sbatch "$run")
  m=$(submit $V $k --dependency=afterany:$s nyu_bestof_summary.sbatch "$run")
  printf '%s: %s\n  prepare %s, generate %s, score %s (array 0-9), summary %s\n' "$1" "$run" "$p" "$g" "$s" "$m"
}
{
  chain base-val none 0
  chain dpo1-noise "$adapter" 8
} | tee "$work/sft/runs/extra-val-jobs.$(date +%Y%m%d-%H%M%S).txt"
