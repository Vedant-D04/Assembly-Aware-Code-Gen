#!/bin/bash
#SBATCH --job-name=groq-local-patch
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=n2c48m24
#SBATCH --cpus-per-task=1
#SBATCH --mem=8G
#SBATCH --time=02:00:00
#SBATCH --output=logs/groq-local-patch-%j.out
set -euo pipefail
umask 077
cd "$SLURM_SUBMIT_DIR"
scratch="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
parent="$scratch/grpo/human-optimization-training"
rank="${1:?Supply seed ranking job ID}"
scan="${2:?Supply region scan job ID}"
reference="${3:?Supply Qwen candidate-first generation job ID}"
mode="${4:-first}"
resume="${5:-$SLURM_JOB_ID}"
case "$mode" in
    first) run="$parent/groq-patches-$resume"; repair=() ;;
    repair)
        [[ -n "${5:-}" ]] || { echo "Supply completed Groq job ID for repair" >&2; exit 2; }
        run="$parent/groq-patches-$resume/repair-$SLURM_JOB_ID"
        repair=(--repair-from "$parent/groq-patches-$resume")
        ;;
    *) echo "Expected first or repair" >&2; exit 2 ;;
esac
: "${GROQ_API_KEY:?Set GROQ_API_KEY in the submission environment}"
tool="$PWD/human_opt_groq_tools/mine_local_optimization_patches.py"
common=(--dataset-root "$PWD/grpo_inputs" --example-suite "$scratch/grpo/original-examples-v2/manifest.json"
        --seed-manifest "$parent/seeds-$rank/training/manifest.json"
        --regions "$parent/scan-$scan/regions.json" --run "$run"
        --groq-reference "$parent/local-patches-$reference" --count 20 --edit-format exact-candidate)
echo "Groq pilot results: $run"
python3 -u "$tool" generate "${common[@]}" "${repair[@]}"
unset GROQ_API_KEY
python3 -u "$tool" evaluate "${common[@]}" "${repair[@]}"
