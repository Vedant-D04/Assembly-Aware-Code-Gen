#!/bin/bash
#SBATCH --job-name=qwen14b-guided-repair
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=c12m85-a100-1
#SBATCH --gres=gpu:a100:1
#SBATCH --cpus-per-task=4
#SBATCH --mem=48G
#SBATCH --time=03:00:00
#SBATCH --output=logs/qwen14b-guided-repair-%j.out
set -euo pipefail
cd "$SLURM_SUBMIT_DIR"
scratch="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
run="$scratch/grpo/guided-repair/qwen14b-$SLURM_JOB_ID"
tool="$PWD/qwen14b_guided_repair_tools/grpo_reference_repair.py"
common=(--dataset-root "$PWD/grpo_inputs" --example-suite "$scratch/grpo/original-examples-v2/manifest.json"
        --previous "$scratch/grpo/feedback/qwen14b-54653" --run "$run" --compare-guided)
echo "Guided repair results: $run"
python3 -u "$tool" prepare "${common[@]}"
for arm in reference guided; do
    bash nyu_grpo_run.sh --gpu python -u "$tool" generate "${common[@]}" --arm "$arm"
done
python3 -u "$tool" evaluate "${common[@]}"
