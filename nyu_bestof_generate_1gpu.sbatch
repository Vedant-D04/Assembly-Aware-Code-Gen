#!/bin/bash
#SBATCH --job-name=bestof8-generate1
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=c12m85-a100-1
#SBATCH --gres=gpu:a100:1
#SBATCH --nodes=1
#SBATCH --ntasks=1
#SBATCH --cpus-per-task=4
#SBATCH --mem=60G
#SBATCH --time=04:00:00
#SBATCH --output=logs/bestof8-generate1-%j.out
# Same as nyu_bestof_generate.sbatch, on one A100 (tensor parallel 1) for when the 2-GPU partition will not boot.
# The 14B model in bf16 (about 30 GB) fits a 40 GB A100 with room for a few 7,168-token sequences of KV cache.
set -euo pipefail
cd "$SLURM_SUBMIT_DIR"
bash run_bestof.sh generate "${1:?Pass the run directory}" --tensor-parallel 1
