#!/bin/bash
#SBATCH --job-name=qwen-fast-human
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=c12m85-a100-1
#SBATCH --gres=gpu:a100:1
#SBATCH --cpus-per-task=4
#SBATCH --mem=48G
#SBATCH --time=03:00:00
#SBATCH --output=logs/qwen-fast-human-%j.out
set -euo pipefail
cd "$SLURM_SUBMIT_DIR"
scratch="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
tool="$PWD/qwen_fastest_human_tools/optimize_human_solutions.py"
run="$scratch/grpo/human-optimization/fastest-$SLURM_JOB_ID"
snapshot="$PWD/data/native_tradeoff_all/summary.json"
if [[ ! -f "$snapshot" ]]; then
    snapshot="$PWD/data/native_tradeoff_all_summary.json"
fi
[[ -f "$snapshot" ]] || { echo "Missing transferred Jackal runtime summary" >&2; exit 1; }
common=(--dataset-root "$PWD/grpo_inputs" --example-suite "$scratch/grpo/original-examples-v2/manifest.json" --run "$run")
echo "Fastest-human optimization artifacts: $run"
python3 -u "$tool" prepare "${common[@]}" --fastest-summary "$snapshot" --fastest-source-root "$PWD"
for size in 1.5b 14b; do
    echo "Optimizing the same historically fastest human programs with $size"
    bash nyu_grpo_run.sh --gpu python -u "$tool" generate "${common[@]}" --model-size "$size"
done
python3 -u "$tool" evaluate "${common[@]}"
