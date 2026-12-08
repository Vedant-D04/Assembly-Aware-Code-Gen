#!/bin/bash
#SBATCH --job-name=bestof8-prepare
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=n2c48m24
#SBATCH --cpus-per-task=1
#SBATCH --mem=8G
#SBATCH --time=01:00:00
#SBATCH --output=logs/bestof8-prepare-%j.out
set -euo pipefail
cd "$SLURM_SUBMIT_DIR"
bash run_bestof.sh prepare "${1:?Pass the run directory}"
