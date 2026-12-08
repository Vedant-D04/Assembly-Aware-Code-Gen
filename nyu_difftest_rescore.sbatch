#!/bin/bash
#SBATCH --job-name=difftest-rescore
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=n2c48m24
#SBATCH --cpus-per-task=1
#SBATCH --mem=8G
#SBATCH --time=02:00:00
#SBATCH --output=logs/difftest-rescore-%j.out
# Seeds run first; generated tests a seed fails are left out for that problem's rewrites.
# Reruns saved rewrites from the RL calibration (63821/63822) and any greedy check on the stronger tests.
set -euo pipefail
umask 077
cd "$SLURM_SUBMIT_DIR"
work="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
out="${1:?Pass the test output directory}"
calibration="${2:-$work/sft/runs/rewrite-rl-calibration.LM0AKF/calibration}"
tool=(python3 -u difftest_tools/difftest.py rescore --tests "$out")
"${tool[@]}" --candidates "$calibration" --glob 'trained/p*/sample-*/solution.cpp' \
  --seeds "$calibration/seeds" --prior "$calibration/reward_calibration.json" \
  --output "$out/rescore-calibration-samples.json"
for greedy in "$calibration"/greedy-check.*/; do
  [[ -d "$greedy/greedy" ]] || continue
  prior=()
  [[ -s "$greedy/greedy_comparison.json" ]] && prior=(--prior "$greedy/greedy_comparison.json")
  name=$(basename "$greedy")
  "${tool[@]}" --candidates "$greedy" --glob 'greedy/p*/solution.cpp' --seeds "$calibration/seeds" "${prior[@]}" \
    --output "$out/rescore-$name.json"
done
