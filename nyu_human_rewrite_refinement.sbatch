#!/bin/bash
#SBATCH --job-name=qwen14b-rewrite-refine
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=c12m85-a100-1
#SBATCH --gres=gpu:a100:1
#SBATCH --cpus-per-task=4
#SBATCH --mem=60G
#SBATCH --time=06:00:00
#SBATCH --output=logs/qwen14b-rewrite-refine-%j.out
set -euo pipefail
umask 077
cd "$SLURM_SUBMIT_DIR"
work="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
sft="$work/sft/runs/human-rewrite-sft182-${1:?Supply the all-182 SFT job ID}"
run="$work/sft/runs/human-rewrite-refine-$SLURM_JOB_ID"
tool="$PWD/human_rewrite_refinement_tools/iterative_human_rewrite.py"
common=(--dataset-root "$PWD/grpo_inputs"
        --example-suite "$work/grpo/original-examples-v2/manifest.json"
        --seeds "$work/grpo/human-optimization-training/seeds-56067/validation"
        --sft "$sft" --run "$run")
echo "Refinement artifacts: $run"
for round in 1 2 3; do
    echo "Feedback round $round of 3"
    python3 -u "$tool" prepare --round "$round" "${common[@]}"
    bash nyu_grpo_run.sh --gpu python -u "$tool" generate --round "$round" "${common[@]}"
    python3 -u "$tool" evaluate --round "$round" "${common[@]}"
done
echo "Refinement complete: $run/refinement_summary.json"
