#!/bin/bash
# Build median-count human seeds (typical code) for the training and validation problems.
# Needs typical_humans/ (unzip typical_humans.zip here). Usage: bash submit_typical_seeds.sh
set -euo pipefail
umask 077
cd -- "$(dirname -- "${BASH_SOURCE[0]}")"
work="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
test -s typical_humans/manifest.json || { echo "typical_humans/ is missing: unzip typical_humans.zip here" >&2; exit 1; }
mkdir -p logs
out="$work/grpo/human-optimization-training/seeds-typical"
test ! -e "$out/training" || { echo "$out is already finalized" >&2; exit 1; }
unset SBATCH_EXPORT SBATCH_GET_USER_ENV SLURM_GET_USER_ENV SBATCH_HOLD SBATCH_DEPENDENCY
export SLURM_EXPORT_ENV=ALL
submit() { local id; id=$(sbatch --parsable "$@"); echo "${id%%;*}"; }
b=$(submit nyu_typical_seeds.sbatch "$out" build)
f=$(submit --kill-on-invalid-dep=yes --dependency=afterok:$b --array=0 --time=00:30:00 nyu_typical_seeds.sbatch "$out" finalize)
printf 'Typical seeds: %s\nbuild %s (array 0-39), finalize %s\n' "$out" "$b" "$f" | tee "$work/typical-seeds-jobs.txt"
