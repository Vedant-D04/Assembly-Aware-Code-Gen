#!/bin/bash
#SBATCH --job-name=rewrite-assist
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=c12m85-a100-1
#SBATCH --gres=gpu:a100:1
#SBATCH --nodes=1
#SBATCH --ntasks=1
#SBATCH --cpus-per-task=4
#SBATCH --mem=60G
#SBATCH --time=03:00:00
#SBATCH --output=logs/rewrite-assisted-%j.out
set -euo pipefail
umask 077
cd "$SLURM_SUBMIT_DIR"
work="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
review="${1:?Pass review directory}"
run="${2:?Pass run directory}"
arm="${3:?Pass base or trained}"
[[ "$arm" == base || "$arm" == trained ]]
export PYTHONPATH="$PWD/human_rewrite_sft182_tools"
export SINGULARITYENV_PYTHONPATH="$PYTHONPATH"
common=(--work "$work" --project "$PWD" --review "$review" --run "$run" --arm "$arm")
script="$PWD/rewrite_assisted_tools/pilot.py"
if [[ "$arm" == trained ]]; then
  bash nyu_grpo_run.sh --gpu python -u "$script" train "${common[@]}"
fi
for round in first assisted; do
  bash nyu_grpo_run.sh --gpu python -u "$script" generate "${common[@]}" --round "$round"
  python3 -u "$script" evaluate "${common[@]}" --round "$round"
done
