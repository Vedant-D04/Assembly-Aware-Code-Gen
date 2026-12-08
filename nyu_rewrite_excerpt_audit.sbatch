#!/bin/bash
#SBATCH --job-name=rewrite-excerpt-audit
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=n2c48m24
#SBATCH --cpus-per-task=1
#SBATCH --mem=8G
#SBATCH --time=02:00:00
#SBATCH --output=logs/rewrite-excerpt-audit-%j.out
set -euo pipefail
umask 077
cd "$SLURM_SUBMIT_DIR"
work="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
review="${1:?Pass the pair review directory}"
previous="${2:?Pass the full assembly preflight JSON}"
run="$work/sft/runs/rewrite-excerpt-audit-$SLURM_JOB_ID"
map="$run/assembly_map.json"
mkdir -p "$run"
export PYTHONPATH="$PWD/human_rewrite_sft182_tools:$PWD"
export SINGULARITYENV_PYTHONPATH="$PWD/rewrite_assisted_tools:$PYTHONPATH"
echo "Excerpt audit: $run"
python3 -u "$PWD/rewrite_assisted_full_tools/map_assembly.py" \
  --project "$PWD" --review "$review" --preflight "$previous" --output "$map"
bash nyu_grpo_run.sh python -u "$PWD/rewrite_assisted_full_tools/train_full.py" \
  --work "$work" --project "$PWD" --review "$review" --run "$run/lengths" \
  --preflight-only --excerpt-map "$map"
