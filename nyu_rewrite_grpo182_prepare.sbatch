#!/bin/bash
#SBATCH --job-name=rewrite-grpo182-prep
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=n2c48m24
#SBATCH --cpus-per-task=1
#SBATCH --mem=8G
#SBATCH --time=01:00:00
#SBATCH --output=logs/rewrite-grpo182-prep-%j.out
set -euo pipefail
umask 077
cd "$SLURM_SUBMIT_DIR"
work="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
run="${1:?Pass the GRPO run directory}"
export SINGULARITYENV_PYTHONPATH="$PWD/human_rewrite_sft182_tools:$PWD"
bash nyu_grpo_run.sh python -u "$PWD/rewrite_grpo182_tools/prepare.py" \
  --dataset-root "$PWD/grpo_inputs" --example-suite "$work/grpo/original-examples-v2/manifest.json" \
  --review "$work/gptoss120b/datasets/pair-review-182.OJakh4" \
  --parent "$work/sft/runs/rewrite-ordered167-62577" \
  --excerpt-map "$work/sft/runs/rewrite-excerpt-audit-62573/assembly_map.json" --output "$run/seeds"
