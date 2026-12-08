#!/bin/bash
#SBATCH --job-name=gptoss120b-pilot-eval
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=n2c48m24
#SBATCH --cpus-per-task=1
#SBATCH --mem=8G
#SBATCH --time=01:00:00
#SBATCH --output=logs/gptoss120b-pilot-eval-%j.out
set -euo pipefail
umask 077
cd "$SLURM_SUBMIT_DIR"

work="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
grpo="$work/grpo"
screen="$grpo/human-optimization-training/higher-count-screen-${1:?Supply screen job ID}"
run="$work/gptoss120b/pilot-${2:?Supply pilot generation job ID}"
python3 -u "$PWD/human_opt_local_teacher_tools/gptoss120b_nyu_pilot.py" evaluate \
    --screen "$screen" --run "$run" --dataset-root "$PWD/grpo_inputs" \
    --example-suite "$grpo/original-examples-v2/manifest.json"
echo "Pilot evaluation complete: $run/rewrite_summary.json"
