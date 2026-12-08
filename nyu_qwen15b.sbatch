#!/bin/bash
#SBATCH --job-name=qwen15b-baseline
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=c12m85-a100-1
#SBATCH --gres=gpu:a100:1
#SBATCH --cpus-per-task=4
#SBATCH --mem=24G
#SBATCH --time=01:00:00
#SBATCH --output=logs/qwen15b-%j.out

set -euo pipefail
cd "$SLURM_SUBMIT_DIR"
echo "Job: $SLURM_JOB_ID; host: $(hostname); started: $(date -u)"
nvidia-smi
# Without arguments, run the standard-prompt ten-problem trial.
# Override by passing Python CLI arguments after the sbatch filename.
if [[ $# -eq 0 ]]; then
    set -- --sample 10 --seed 42 --prompt-mode standard --resume
fi
bash nyu_run.sh --gpu python -u step2_qwen15b_baseline.py "$@"
