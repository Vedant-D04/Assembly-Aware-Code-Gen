#!/bin/bash
set -euo pipefail
umask 077
cd -- "$(dirname -- "${BASH_SOURCE[0]}")"
work="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
test -s "$work/sft/runs/rewrite-ordered167-62577/training/adapter/adapter_model.safetensors"
mkdir -p logs "$work/sft/runs"
parent=$(mktemp -d "$work/sft/runs/rewrite-rl-calibration.XXXXXX")
run="$parent/calibration"
unset SBATCH_EXPORT SBATCH_GET_USER_ENV SLURM_GET_USER_ENV SBATCH_HOLD SBATCH_DEPENDENCY
export SLURM_EXPORT_ENV=ALL
gen=$(sbatch --parsable --export=ALL nyu_rewrite_rl_calibration_gen.sbatch "$run")
gen=${gen%%;*}
printf 'Calibration directory: %s\nGenerate=%s\n' "$run" "$gen"
evaluation=$(sbatch --parsable --export=ALL --kill-on-invalid-dep=yes --dependency="afterok:$gen" \
  nyu_rewrite_rl_calibration_eval.sbatch "$run")
printf 'Evaluate=%s\n' "${evaluation%%;*}"
