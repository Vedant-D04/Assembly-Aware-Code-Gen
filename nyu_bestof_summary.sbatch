#!/bin/bash
#SBATCH --job-name=bestof8-summary
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=n2c48m24
#SBATCH --cpus-per-task=1
#SBATCH --mem=4G
#SBATCH --time=00:15:00
#SBATCH --output=logs/bestof8-summary-%j.out
set -euo pipefail
cd "$SLURM_SUBMIT_DIR"
bash run_bestof.sh summary "${1:?Pass the run directory}"
