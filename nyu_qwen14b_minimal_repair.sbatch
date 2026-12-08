#!/bin/bash
#SBATCH --job-name=qwen14b-min-repair
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=c12m85-a100-1
#SBATCH --gres=gpu:a100:1
#SBATCH --cpus-per-task=4
#SBATCH --mem=48G
#SBATCH --time=02:00:00
#SBATCH --output=logs/qwen14b-min-repair-%j.out
set -euo pipefail
cd "$SLURM_SUBMIT_DIR"
scratch="${SCRATCH:-/scratch/$(id -un)}/assembly-aware/grpo"
tool="$PWD/qwen14b_minimal_repair_tools/grpo_minimal_repair.py"
run="$scratch/minimal-repair/qwen14b-$SLURM_JOB_ID"
common=(--dataset-root "$PWD/grpo_inputs" --example-suite "$scratch/original-examples-v2/manifest.json"
        --previous "$scratch/feedback/qwen14b-54653" --guided-run "$scratch/guided-repair/qwen14b-55146" --run "$run")
echo "Minimal compiler repair results: $run"
python3 -u "$tool" prepare "${common[@]}"
bash nyu_grpo_run.sh --gpu python -u "$tool" generate "${common[@]}"
python3 -u "$tool" evaluate "${common[@]}"
