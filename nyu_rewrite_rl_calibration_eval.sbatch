#!/bin/bash
#SBATCH --job-name=rewrite-rl-cal-eval
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=n2c48m24
#SBATCH --cpus-per-task=1
#SBATCH --mem=8G
#SBATCH --time=02:00:00
#SBATCH --output=logs/rewrite-rl-cal-eval-%j.out
set -euo pipefail
cd "$SLURM_SUBMIT_DIR"
bash run_rewrite_rl_calibration.sh evaluate "${1:?Pass calibration directory}"
