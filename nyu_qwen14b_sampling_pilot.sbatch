#!/bin/bash
#SBATCH --job-name=qwen14b-sample20
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=c12m85-a100-1
#SBATCH --gres=gpu:a100:1
#SBATCH --cpus-per-task=4
#SBATCH --mem=48G
#SBATCH --time=04:00:00
#SBATCH --output=logs/qwen14b-sample20-%j.out
set -euo pipefail
cd "$SLURM_SUBMIT_DIR"
export SLURM_EXPORT_ENV=ALL
scratch=/scratch/vad6929/assembly-aware
output="$scratch/sft/pilots/qwen14b-sample20-$SLURM_JOB_ID-r${SLURM_RESTART_COUNT:-0}"
common=(--dataset-root "$PWD/grpo_inputs" --example-suite "$scratch/grpo/original-examples-v2/manifest.json")
paired=(--baseline "$scratch/sft/pilots/sample20-50667-r0/summary.json" --output "$output")
echo "Pilot results directory: $output"
bash nyu_grpo_run.sh --gpu python -u qwen14b_pilot_tools/qwen14b_sampling_pilot.py generate "${common[@]}" "${paired[@]}"
python3 -u qwen14b_pilot_tools/qwen14b_sampling_pilot.py evaluate "${common[@]}" "${paired[@]}"
python3 -u qwen14b_pilot_tools/ablate_sampled_endl.py "${common[@]}" --run "$output" --output "$output/endl-recheck" --method qwen14b
