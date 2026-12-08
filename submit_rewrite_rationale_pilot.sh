#!/bin/bash
set -euo pipefail
umask 077
cd -- "$(dirname -- "${BASH_SOURCE[0]}")"
work="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
for file in nyu_grpo_run.sh human_rewrite_sft182_tools/sft_warmup.py \
  "$work/gptoss120b/vllm-openai-v0.15.1.sif" "$work/gptoss120b/smoke-58247/summary.json"; do
  [[ -s "$file" ]] || { echo "Missing pilot prerequisite: $file" >&2; exit 1; }
done
mkdir -p logs "$work/sft/runs"
run=$(mktemp -d "$work/sft/runs/rewrite-rationale-pilot.XXXXXX")
printf '%s\n' "$run" > logs/latest-rewrite-rationale-pilot.path
printf 'Pilot directory: %s\n' "$run"
export SINGULARITYENV_PYTHONPATH="$PWD/human_rewrite_sft182_tools"
bash nyu_grpo_run.sh python -u "$PWD/rewrite_rationale_tools/pilot.py" preflight \
  --work "$work" --project "$PWD" --run "$run" --count "${1:-16}"
unset SBATCH_EXPORT SBATCH_GET_USER_ENV SLURM_GET_USER_ENV SINGULARITYENV_PYTHONPATH
export SLURM_EXPORT_ENV=ALL

teacher=$(sbatch --parsable --export=ALL nyu_rewrite_rationale_teacher.sbatch "$run")
teacher=${teacher%%;*}
printf 'Teacher=%s\n' "$teacher" | tee "$run/jobs.txt"
control=$(sbatch --parsable --export=ALL --job-name=rewrite-code-control nyu_rewrite_rationale_sft.sbatch "$run" control)
control=${control%%;*}
printf 'Control=%s\n' "$control" | tee -a "$run/jobs.txt"
rationale=$(sbatch --parsable --export=ALL --kill-on-invalid-dep=yes --dependency="afterok:$teacher" \
  --job-name=rewrite-rationale-sft nyu_rewrite_rationale_sft.sbatch "$run" rationale)
rationale=${rationale%%;*}
printf 'Rationale=%s\n' "$rationale" | tee -a "$run/jobs.txt"
