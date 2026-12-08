#!/bin/bash
set -euo pipefail
umask 077
cd -- "$(dirname -- "${BASH_SOURCE[0]}")"
work="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
for file in human_rewrite_sft182_tools/grpo_reference_preflight.py \
  "$work/gptoss120b/vllm-openai-v0.15.1.sif" "$work/gptoss120b/smoke-58247/summary.json" \
  "$work/gptoss120b/datasets/sft-57462-v1/training.jsonl"; do
  [[ -s "$file" ]] || { printf 'Missing prerequisite: %s\n' "$file" >&2; exit 1; }
done
mkdir -p logs "$work/gptoss120b/datasets"
run=$(mktemp -d "$work/gptoss120b/datasets/pair-review-182.XXXXXX")
printf '%s\n' "$run" > logs/latest-pair-review.path
printf 'Run: %s\n' "$run"
unset SBATCH_EXPORT SBATCH_GET_USER_ENV SLURM_GET_USER_ENV
export SLURM_EXPORT_ENV=ALL
prep=$(sbatch --parsable --export=ALL nyu_rewrite_pair_review_prepare.sbatch "$run")
prep=${prep%%;*}
printf 'Prepare=%s\n' "$prep" | tee "$run/jobs.txt"
teacher=$(sbatch --parsable --export=ALL --kill-on-invalid-dep=yes "--dependency=afterok:$prep" \
  nyu_rewrite_pair_review_teacher.sbatch "$run")
printf 'Teacher=%s\n' "${teacher%%;*}" | tee -a "$run/jobs.txt"
