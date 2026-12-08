#!/bin/bash
# Prompt A/B: rerun greedy + 8 samples with vLLM on the 20 problems of the 14/20 HF validation,
# using that run's exact prompts. Engine, adapter, seeds and scoring match best-of-8 run L4BKru.
# Usage: bash submit_bestof_prompt_ab.sh [SOURCE_RUN] [PROMPT_DIR]
set -euo pipefail
umask 077
cd -- "$(dirname -- "${BASH_SOURCE[0]}")"
work="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
source_run="${1:-$work/sft/runs/bestof8-62577.L4BKru/run}"
prompts="${2:-$work/sft/runs/rewrite-lr-validation.23mTVT/lr_2e-5}"
test -s "$source_run/prepared.json" && test -d "$prompts"
bash run_bestof.sh check /dev/null || { echo "Import check failed; nothing was submitted." >&2; exit 1; }
mkdir -p logs "$work/sft/runs"
parent=$(mktemp -d "$work/sft/runs/bestof8-prompt-ab.XXXXXX")
run="$parent/run"
bash run_bestof.sh prepare-from "$run" --source-run "$source_run" --prompt-dir "$prompts"
unset SBATCH_EXPORT SBATCH_GET_USER_ENV SLURM_GET_USER_ENV SBATCH_HOLD SBATCH_DEPENDENCY
export SLURM_EXPORT_ENV=ALL
gen=$(sbatch --parsable --export=ALL --time=01:00:00 nyu_bestof_generate.sbatch "$run"); gen=${gen%%;*}
score=$(sbatch --parsable --export=ALL --kill-on-invalid-dep=yes --dependency="afterok:$gen" \
  nyu_bestof_score.sbatch "$run"); score=${score%%;*}
summary=$(sbatch --parsable --export=ALL --kill-on-invalid-dep=yes --dependency="afterok:$score" \
  nyu_bestof_summary.sbatch "$run"); summary=${summary%%;*}
printf 'Run directory: %s\nGenerate=%s\nScore=%s (array 0-9)\nSummary=%s\n' \
  "$run" "$gen" "$score" "$summary" | tee "$parent/jobs.txt"
