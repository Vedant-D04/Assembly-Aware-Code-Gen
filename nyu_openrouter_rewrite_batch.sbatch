#!/bin/bash
#SBATCH --job-name=openrouter-rewrite-batch
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=n2c48m24
#SBATCH --cpus-per-task=1
#SBATCH --mem=8G
#SBATCH --time=03:00:00
#SBATCH --output=logs/openrouter-rewrite-batch-%j.out
set -euo pipefail
umask 077
cd "$SLURM_SUBMIT_DIR"
scratch="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
parent="$scratch/grpo/human-optimization-training"
screen="${1:?Supply CPU screen job ID}"
pilot="${2:?Supply higher-count pilot job ID}"
batch="${3:?Supply batch number}"
[[ "$batch" =~ ^[1-9][0-9]*$ ]] || { echo "Use a positive batch number"; exit 2; }
: "${OPENROUTER_API_KEY:?Set OPENROUTER_API_KEY before submission}"
export OPENROUTER_MIN_REQUEST_INTERVAL_S=5
end="${SLURM_JOB_END_TIME:-$(($(date +%s) + 3 * 3600))}"
export OPENROUTER_GENERATION_DEADLINE_EPOCH=$((end - 900))
groq_batch="$parent/higher-count-screen-$screen/batch-$batch"
run="$scratch/grpo/human-optimization-training/openrouter-screen-$screen/batch-$batch"
mkdir -p "$run" "$groq_batch"
exec 9>"$groq_batch/.lock"
flock -n 9 || { echo 'This batch is already running'; exit 1; }
if [[ -d "$groq_batch/completions" ]] &&
   [[ -n $(find "$groq_batch/completions" -mindepth 2 -maxdepth 2 -name generation.json -print -quit) ]]; then
    echo "Groq already saved responses for this batch"
    exit 1
fi
tool="$PWD/human_opt_openrouter_tools/openrouter_rewrite_batch.py"
common=(--dataset-root "$PWD/grpo_inputs" --example-suite "$scratch/grpo/original-examples-v2/manifest.json"
        --screen "$parent/higher-count-screen-$screen" --pilot "$parent/groq-rewrites-higher-count-$pilot"
        --batch "$batch" --run "$run")
echo "Dataset batch artifacts: $run"
status=0
python3 -u "$tool" generate "${common[@]}" || status=$?
unset OPENROUTER_API_KEY
python3 -u "$tool" evaluate "${common[@]}"
exit "$status"
