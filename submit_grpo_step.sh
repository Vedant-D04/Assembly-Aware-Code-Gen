#!/bin/bash
# Step 5: one GRPO-style update from the round 1 DPO adapter, using the training best-of-8 that DPO round 2
# sampled with that same adapter (on-policy), then validation best-of-8.
# Usage: bash submit_grpo_step.sh ROUND1_FOLDER ROUND2_FOLDER [JOB_TO_WAIT_FOR, e.g. the round 2 training summary]
set -euo pipefail
umask 077
cd -- "$(dirname -- "${BASH_SOURCE[0]}")"
work="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
round1="${1:?Pass the round 1 DPO folder}"; round2="${2:?Pass the round 2 folder}"; wait_for="${3:-}"
parent="$round1/training/adapter"; humans="$round1/humans"; samples="$round2/train-bestof"
test -s "$parent/adapter_model.safetensors" && test -d "$humans" && test -s "$samples/prepared.json"
bash run_bestof.sh check /dev/null >/dev/null || { echo "bestof import check failed; nothing was submitted." >&2; exit 1; }
mkdir -p logs
out=$(mktemp -d "$work/sft/runs/grpo-step5.XXXXXX")
unset SBATCH_EXPORT SBATCH_GET_USER_ENV SLURM_GET_USER_ENV SBATCH_HOLD SBATCH_DEPENDENCY
export SLURM_EXPORT_ENV=ALL
submit() { local id; id=$(sbatch --parsable "$@"); echo "${id%%;*}"; }
k="--kill-on-invalid-dep=yes"
dep=(); [[ -n "$wait_for" ]] && dep=($k --dependency=afterok:$wait_for)
V="--export=ALL,BESTOF_SPLIT=validation,BESTOF_ADAPTER=$out/training/adapter"
tr=$(submit "${dep[@]}" nyu_grpo_step.sbatch "$samples" "$humans" "$parent" "$out/training")
p=$(submit $V $k --dependency=afterok:$tr nyu_bestof_prepare.sbatch "$out/val-bestof")
g=$(submit $V $k --dependency=afterok:$p nyu_bestof_generate.sbatch "$out/val-bestof")
s=$(submit $V $k --dependency=afterok:$g nyu_bestof_score.sbatch "$out/val-bestof")
m=$(submit $V $k --dependency=afterany:$s nyu_bestof_summary.sbatch "$out/val-bestof")
{
  printf 'GRPO step folder: %s\n' "$out"
  printf 'GRPO update: %s\n' "$tr"
  printf 'Validation best-of-8: prepare %s, generate %s, score %s (array 0-9), summary %s\n' "$p" "$g" "$s" "$m"
} | tee "$out/jobs.txt"
