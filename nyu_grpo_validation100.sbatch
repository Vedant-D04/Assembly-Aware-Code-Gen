#!/bin/bash
#SBATCH --job-name=grpo-val100
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=c12m85-a100-1
#SBATCH --gres=gpu:a100:1
#SBATCH --cpus-per-task=4
#SBATCH --mem=32G
#SBATCH --time=02:00:00
#SBATCH --output=logs/grpo-val100-%j.out

set -euo pipefail
ROOT=/home/vad6929/projects/Assembly-Aware-Code-Gen
cd "$ROOT"
scratch=/scratch/vad6929/assembly-aware
adapter="$scratch/grpo/runs/pilot64-43513-r0/training/adapter"
output="$scratch/grpo/validation/val100-pilot64-43513-v1"
export SLURM_EXPORT_ENV=ALL
export TMPDIR="$scratch/grpo/tmp"
export SINGULARITY_TMPDIR="$TMPDIR"
export SINGULARITY_CACHEDIR="$scratch/grpo/cache/singularity"
mkdir -p "$TMPDIR" "$SINGULARITY_CACHEDIR" "$output"
echo "Job: $SLURM_JOB_ID; host: $(hostname); output: $output"
echo "Saved adapter (read-only use): $adapter"
python3 grpo_tools/grpo_pilot_validation.py preflight \
    --dataset-root "$ROOT/grpo_inputs" --output "$output" --validation-count 100 --adapter "$adapter"
nvidia-smi
echo "Phase 1/3: fresh greedy untrained-model answers on all 100 validation problems"
bash nyu_grpo_run.sh --gpu python -u grpo_tools/grpo_pilot_validation.py generate \
    --dataset-root "$ROOT/grpo_inputs" --output "$output" --validation-count 100 --method base
echo "Phase 2/3: saved 64-step adapter answers on the same 100 validation problems"
bash nyu_grpo_run.sh --gpu python -u grpo_tools/grpo_pilot_validation.py generate \
    --dataset-root "$ROOT/grpo_inputs" --output "$output" --validation-count 100 \
    --method trained --adapter "$adapter"
echo "Phase 3/3: host compilation, original-sample checks and timing; GPU model processes have exited"
python3 -u grpo_tools/grpo_pilot_validation.py evaluate \
    --dataset-root "$ROOT/grpo_inputs" --output "$output" --validation-count 100
echo "Validation complete: $output/comparison_summary.json"
