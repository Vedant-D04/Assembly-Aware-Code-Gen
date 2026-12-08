#!/bin/bash
set -euo pipefail
umask 077
cd -- "$(dirname -- "${BASH_SOURCE[0]}")"
work="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
test -s "$work/sft/runs/rewrite-ordered167-62577/training/adapter/adapter_model.safetensors"
test -s "$work/sft/runs/rewrite-excerpt-audit-62573/assembly_map.json"
mkdir -p logs "$work/sft/runs"
run=$(mktemp -d "$work/sft/runs/rewrite-grpo182-lr1e4.XXXXXX")
echo "Run: $run"
printf '%s\n' "$run" > logs/latest-rewrite-grpo182.path
unset SBATCH_EXPORT SBATCH_GET_USER_ENV SLURM_GET_USER_ENV SBATCH_HOLD SBATCH_DEPENDENCY
export SLURM_EXPORT_ENV=ALL
prep=$(sbatch --parsable --export=ALL nyu_rewrite_grpo182_prepare.sbatch "$run")
prep=${prep%%;*}
printf 'Prepare=%s\n' "$prep" | tee "$run/jobs.txt"
train=$(sbatch --parsable --export=ALL --kill-on-invalid-dep=yes --dependency="afterok:$prep" \
  nyu_rewrite_grpo182_train.sbatch "$run")
printf 'Train=%s\n' "${train%%;*}" | tee -a "$run/jobs.txt"
