#!/bin/bash
#SBATCH --job-name=asm-context-gen
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=c12m85-a100-1
#SBATCH --gres=gpu:a100:1
#SBATCH --nodes=1
#SBATCH --ntasks=1
#SBATCH --cpus-per-task=4
#SBATCH --mem=60G
#SBATCH --time=02:00:00
#SBATCH --output=logs/asm-context-gen-%j.out
set -euo pipefail
umask 077
cd "$SLURM_SUBMIT_DIR"
work="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
export SINGULARITYENV_PYTHONPATH="$PWD/human_rewrite_sft182_tools"
bash nyu_grpo_run.sh --gpu python -u "$PWD/assembly_context_tools/pilot.py" generate \
  --work "$work" --project "$PWD" --run "${1:?Supply run directory}"
