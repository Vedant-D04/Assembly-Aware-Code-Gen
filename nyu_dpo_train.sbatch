#!/bin/bash
#SBATCH --job-name=dpo-train
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=c12m85-a100-1
#SBATCH --gres=gpu:a100:1
#SBATCH --nodes=1
#SBATCH --ntasks=1
#SBATCH --cpus-per-task=4
#SBATCH --mem=60G
#SBATCH --time=06:00:00
#SBATCH --output=logs/dpo-train-%j.out
# Build preference pairs and continue the step 3 LoRA with DPO plus chosen NLL.
# Usage: sbatch nyu_dpo_train.sbatch TRAIN_BESTOF_RUN OUT PARENT_ADAPTER [extra dpo.py train flags]
set -euo pipefail
umask 077
cd "$SLURM_SUBMIT_DIR"
nvidia-smi --query-gpu=name,memory.total --format=csv
bash run_dpo.sh train --bestof-run "${1:?Pass the scored training best-of-8 run}" --out "${2:?Pass the output folder}" \
  --parent-adapter "${3:?Pass the parent adapter}" "${@:4}"
