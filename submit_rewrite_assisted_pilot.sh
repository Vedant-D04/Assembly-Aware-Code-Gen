#!/bin/bash
set -euo pipefail
umask 077
cd -- "$(dirname -- "${BASH_SOURCE[0]}")"
work="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
review="${1:?Pass the completed or active pair review directory}"
[[ -s "$review/pair_manifest.json" ]]
mkdir -p logs "$work/sft/runs"
run=$(mktemp -d "$work/sft/runs/rewrite-assisted20.XXXXXX")
printf '%s\n' "$run" > logs/latest-rewrite-assisted-pilot.path
printf 'Run: %s\n' "$run"
export SINGULARITYENV_PYTHONPATH="$PWD/human_rewrite_sft182_tools"
bash nyu_grpo_run.sh python -u "$PWD/rewrite_assisted_tools/pilot.py" snapshot \
  --work "$work" --project "$PWD" --review "$review" --run "$run"
unset SBATCH_EXPORT SBATCH_GET_USER_ENV SLURM_GET_USER_ENV SINGULARITYENV_PYTHONPATH
export SLURM_EXPORT_ENV=ALL
for arm in base trained; do
  id=$(sbatch --parsable --export=ALL --job-name="rewrite-assist-$arm" \
    nyu_rewrite_assisted_arm.sbatch "$review" "$run" "$arm")
  printf '%s=%s\n' "$arm" "${id%%;*}" | tee -a "$run/jobs.txt"
done
