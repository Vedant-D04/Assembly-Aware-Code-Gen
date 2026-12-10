#!/bin/bash
#SBATCH --job-name=dpo-ceiling
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=n2c48m24
#SBATCH --cpus-per-task=1
#SBATCH --mem=4G
#SBATCH --time=00:15:00
#SBATCH --output=logs/dpo-ceiling-%j.out
# Usage: sbatch nyu_dpo_ceiling.sbatch BESTOF_RUN OUT
set -euo pipefail
cd "$SLURM_SUBMIT_DIR"
bash run_dpo.sh ceiling --bestof-run "${1:?Pass the scored best-of-8 run}" --out "${2:?Pass the folder holding humans/}"
