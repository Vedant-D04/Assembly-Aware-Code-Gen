#!/bin/bash
# Step 2: greedy vs best-of-8 for adapter 62577 on the validation split, scored on the
# original examples and the human-agreement tests. Prepare -> generate -> score (10 shards) -> summary.
set -euo pipefail
umask 077
cd -- "$(dirname -- "${BASH_SOURCE[0]}")"
work="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
test -s "$work/sft/runs/rewrite-ordered167-62577/training/adapter/adapter_model.safetensors"
test -s "$work/difftest/human-agreement-v1/manifest.json"
test -s "$work/gptoss120b/vllm-openai-v0.15.1.sif"
test -d human_rewrite_sft182_tools || { echo "human_rewrite_sft182_tools is missing from this folder" >&2; exit 1; }
# Refuse to queue anything unless every module the CPU steps need imports from the right files.
bash run_bestof.sh check /dev/null || { echo "Import check failed; nothing was submitted." >&2; exit 1; }
mkdir -p logs "$work/sft/runs"
parent=$(mktemp -d "$work/sft/runs/bestof8-62577.XXXXXX")
run="$parent/run"
unset SBATCH_EXPORT SBATCH_GET_USER_ENV SLURM_GET_USER_ENV SBATCH_HOLD SBATCH_DEPENDENCY
export SLURM_EXPORT_ENV=ALL
prep=$(sbatch --parsable --export=ALL nyu_bestof_prepare.sbatch "$run"); prep=${prep%%;*}
gen=$(sbatch --parsable --export=ALL --kill-on-invalid-dep=yes --dependency="afterok:$prep" \
  nyu_bestof_generate.sbatch "$run"); gen=${gen%%;*}
score=$(sbatch --parsable --export=ALL --kill-on-invalid-dep=yes --dependency="afterok:$gen" \
  nyu_bestof_score.sbatch "$run"); score=${score%%;*}
summary=$(sbatch --parsable --export=ALL --kill-on-invalid-dep=yes --dependency="afterok:$score" \
  nyu_bestof_summary.sbatch "$run"); summary=${summary%%;*}
printf 'Run directory: %s\nPrepare=%s\nGenerate=%s\nScore=%s (array 0-9)\nSummary=%s\n' \
  "$run" "$prep" "$gen" "$score" "$summary" | tee "$parent/jobs.txt"
