#!/bin/bash
#SBATCH --job-name=refine-prepare
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=n2c48m24
#SBATCH --cpus-per-task=1
#SBATCH --mem=8G
#SBATCH --time=00:30:00
#SBATCH --output=logs/refine-prepare-%j.out
set -euo pipefail
cd "$SLURM_SUBMIT_DIR"
bash run_bestof.sh refine-prepare "${1:?Pass the refine folder}" --source "${2:?Pass the scored source run}" "${@:3}"
