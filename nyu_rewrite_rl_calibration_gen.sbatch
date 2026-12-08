#!/bin/bash
#SBATCH --job-name=rewrite-rl-cal-gen
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=c12m85-a100-1
#SBATCH --gres=gpu:a100:1
#SBATCH --nodes=1
#SBATCH --ntasks=1
#SBATCH --cpus-per-task=4
#SBATCH --mem=60G
#SBATCH --time=03:00:00
#SBATCH --output=logs/rewrite-rl-cal-gen-%j.out
set -euo pipefail
cd "$SLURM_SUBMIT_DIR"
bash run_rewrite_rl_calibration.sh generate "${1:?Pass calibration directory}"
