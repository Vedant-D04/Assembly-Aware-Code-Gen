#!/bin/bash
#SBATCH --job-name=refine-generate
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=c24m170-a100-2
#SBATCH --gres=gpu:a100:2
#SBATCH --nodes=1
#SBATCH --ntasks=1
#SBATCH --cpus-per-task=8
#SBATCH --mem=120G
#SBATCH --time=06:00:00
#SBATCH --output=logs/refine-generate-%j.out
set -euo pipefail
cd "$SLURM_SUBMIT_DIR"
bash run_bestof.sh refine-generate "${1:?Pass the refine folder}" --tensor-parallel 2
