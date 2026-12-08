#!/bin/bash
set -euo pipefail
umask 077
cd -- "$(dirname -- "${BASH_SOURCE[0]}")"
work="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
calibration="${1:-$work/sft/runs/rewrite-rl-calibration.LM0AKF/calibration}"
test -s "$calibration/calibration_plan.json"
test -s "$calibration/reward_calibration.json"
mkdir -p logs
run=$(mktemp -d "$calibration/greedy-check.XXXXXX")
printf 'Greedy check: %s\n' "$run"
unset SBATCH_EXPORT SBATCH_GET_USER_ENV SLURM_GET_USER_ENV SBATCH_HOLD SBATCH_DEPENDENCY
export SLURM_EXPORT_ENV=ALL
gen=$(sbatch --parsable --export=ALL nyu_rewrite_greedy_calibration_gen.sbatch "$calibration" "$run")
gen=${gen%%;*}
printf 'Generate=%s\n' "$gen" | tee "$run/jobs.txt"
eval_job=$(sbatch --parsable --export=ALL --kill-on-invalid-dep=yes --dependency="afterok:$gen" \
  nyu_rewrite_greedy_calibration_eval.sbatch "$calibration" "$run")
printf 'Evaluate=%s\n' "${eval_job%%;*}" | tee -a "$run/jobs.txt"
