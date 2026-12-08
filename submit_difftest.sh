#!/bin/bash
# Build human-agreement tests on CPU, then rescore the saved calibration rewrites.
set -euo pipefail
umask 077
cd -- "$(dirname -- "${BASH_SOURCE[0]}")"
work="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
test -s difftest_humans/humans.json
test -s "$work/grpo/original-examples-v2/manifest.json"
out="${1:-$work/difftest/human-agreement-v1}"
mkdir -p logs "$out"
printf 'Test directory: %s\n' "$out"
unset SBATCH_EXPORT SBATCH_GET_USER_ENV SLURM_GET_USER_ENV SBATCH_HOLD SBATCH_DEPENDENCY
export SLURM_EXPORT_ENV=ALL
build=$(sbatch --parsable --export=ALL nyu_difftest_build.sbatch "$out")
build=${build%%;*}
printf 'Build=%s\n' "$build" | tee -a "$out/jobs.txt"
rescore=$(sbatch --parsable --export=ALL --kill-on-invalid-dep=yes --dependency="afterok:$build" \
  nyu_difftest_rescore.sbatch "$out")
printf 'Rescore=%s\n' "${rescore%%;*}" | tee -a "$out/jobs.txt"
