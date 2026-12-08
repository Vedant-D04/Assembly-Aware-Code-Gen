#!/bin/bash
set -euo pipefail
umask 077
cd -- "$(dirname -- "${BASH_SOURCE[0]}")"
work="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
mode=()
if [[ "${1:-}" == --excerpt-mode ]]; then
  mode=(--excerpt-mode)
elif [[ $# -gt 0 ]]; then
  printf 'Usage: %s [--excerpt-mode]\n' "$0" >&2
  exit 2
fi
for file in nyu_grpo_run.sh human_rewrite_sft182_tools/grpo_pilot_validation.py \
  "$work/sft/runs/human-rewrite-sft182-59249/prepared.json" \
  "$work/grpo/original-examples-v2/manifest.json"; do
  [[ -s "$file" ]] || { printf 'Missing prerequisite: %s\n' "$file" >&2; exit 1; }
done
mkdir -p logs "$work/grpo/human-optimization"
tag=assembly-context-pilot
if [[ ${#mode[@]} -ne 0 ]]; then
  tag=assembly-excerpt-pilot
fi
run=$(mktemp -d "$work/grpo/human-optimization/$tag.XXXXXX")
printf '%s\n' "$run" > "logs/latest-$tag.path"
printf 'Run: %s\n' "$run"

unset SBATCH_EXPORT SBATCH_GET_USER_ENV SLURM_GET_USER_ENV
export SLURM_EXPORT_ENV=ALL
prep=$(sbatch --parsable --export=ALL --job-name=asm-context-prep --output=logs/asm-context-prep-%j.out \
  nyu_assembly_context_cpu.sbatch prepare "$run" "${mode[@]}")
prep=${prep%%;*}
printf 'Prepare=%s\n' "$prep" | tee "$run/jobs.txt"
gen=$(sbatch --parsable --export=ALL --kill-on-invalid-dep=yes "--dependency=afterok:$prep" \
  nyu_assembly_context_gpu.sbatch "$run")
gen=${gen%%;*}
printf 'Generate=%s\n' "$gen" | tee -a "$run/jobs.txt"
eval_job=$(sbatch --parsable --export=ALL --kill-on-invalid-dep=yes "--dependency=afterok:$gen" \
  --job-name=asm-context-eval --output=logs/asm-context-eval-%j.out nyu_assembly_context_cpu.sbatch evaluate "$run" "${mode[@]}")
printf 'Evaluate=%s\n' "${eval_job%%;*}" | tee -a "$run/jobs.txt"
