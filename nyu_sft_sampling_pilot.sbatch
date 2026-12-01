#!/bin/bash
#SBATCH --job-name=sft-sample20
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=c12m85-a100-1
#SBATCH --gres=gpu:a100:1
#SBATCH --cpus-per-task=4
#SBATCH --mem=24G
#SBATCH --time=04:00:00
#SBATCH --output=logs/sft-sample20-%j.out
set -euo pipefail
cd "$SLURM_SUBMIT_DIR"
export SLURM_EXPORT_ENV=ALL
scratch=/scratch/vad6929/assembly-aware
output="$scratch/sft/pilots/sample20-$SLURM_JOB_ID-r${SLURM_RESTART_COUNT:-0}"
args=(--dataset-root "$PWD/grpo_inputs"
      --example-suite "$scratch/grpo/original-examples-v2/manifest.json"
      --adapter "$scratch/sft/runs/human538-50570-r0/training/checkpoint-405"
      --output "$output")
echo "Pilot results directory: $output"
for method in base sft_epoch3; do
    bash nyu_grpo_run.sh --gpu python -u sft_pilot_tools/sft_sampling_pilot.py "$method" "${args[@]}"
done
python3 -u sft_pilot_tools/sft_sampling_pilot.py evaluate "${args[@]}"
