#!/bin/bash
#SBATCH --job-name=qwen-human-opt
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=c12m85-a100-1
#SBATCH --gres=gpu:a100:1
#SBATCH --cpus-per-task=4
#SBATCH --mem=48G
#SBATCH --time=03:00:00
#SBATCH --output=logs/qwen-human-opt-%j.out
set -euo pipefail
cd "$SLURM_SUBMIT_DIR"
scratch="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
tool="$PWD/qwen14b_human_opt_tools/optimize_human_solutions.py"
run="$scratch/grpo/human-optimization/qwen-$SLURM_JOB_ID"
common=(--dataset-root "$PWD/grpo_inputs" --example-suite "$scratch/grpo/original-examples-v2/manifest.json" --run "$run")
echo "Human optimization artifacts: $run"
python3 -u "$tool" prepare "${common[@]}"
for size in 1.5b 14b; do
    echo "Optimizing the same human programs with $size"
    bash nyu_grpo_run.sh --gpu python -u "$tool" generate "${common[@]}" --model-size "$size"
done
python3 -u "$tool" evaluate "${common[@]}"
