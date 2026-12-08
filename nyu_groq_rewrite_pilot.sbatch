#!/bin/bash
#SBATCH --job-name=groq-full-rewrite
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=n2c48m24
#SBATCH --cpus-per-task=1
#SBATCH --mem=8G
#SBATCH --time=02:00:00
#SBATCH --output=logs/groq-full-rewrite-%j.out
set -euo pipefail
umask 077
cd "$SLURM_SUBMIT_DIR"
scratch="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
rank="${1:?Supply seed ranking job ID}"
arm="${2:?Supply fastest or higher-count}"
cap="${3:-6144}"
resume="${4:-$SLURM_JOB_ID}"
effort="${GROQ_REWRITE_REASONING:-high}"
case "$arm" in
    fastest|higher-count) ;;
    *) echo 'Use fastest or higher-count' >&2; exit 2 ;;
esac
: "${GROQ_API_KEY:?Set GROQ_API_KEY in the submission environment}"
parent="$scratch/grpo/human-optimization-training"
run="$parent/groq-rewrites-$arm-$resume"
tool="$PWD/human_opt_rewrite_tools/groq_rewrite_pilot.py"
common=(--dataset-root "$PWD/grpo_inputs"
        --example-suite "$scratch/grpo/original-examples-v2/manifest.json"
        --seed-manifest "$parent/seeds-$rank/training/manifest.json"
        --shortlist "$PWD/human_opt_shortlist" --arm "$arm" --completion-cap "$cap"
        --reasoning-effort "$effort" --run "$run")
if [[ -n "${GROQ_REWRITE_MATCH:-}" ]]; then
    common+=(--match-higher-count-run "$parent/groq-rewrites-higher-count-$GROQ_REWRITE_MATCH")
fi
echo "Groq rewrite pilot results: $run"
python3 -u "$tool" generate "${common[@]}"
unset GROQ_API_KEY
python3 -u "$tool" evaluate "${common[@]}"
