#!/bin/bash
#SBATCH --job-name=groq-rewrite-batch
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=n2c48m24
#SBATCH --cpus-per-task=1
#SBATCH --mem=8G
#SBATCH --time=03:00:00
#SBATCH --output=logs/groq-rewrite-batch-%j.out
set -euo pipefail
umask 077
cd "$SLURM_SUBMIT_DIR"
scratch="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
parent="$scratch/grpo/human-optimization-training"
screen="${1:?Supply CPU screen job ID}"
pilot="${2:?Supply higher-count pilot job ID}"
batch="${3:?Supply batch number}"
[[ "$batch" =~ ^[1-9][0-9]*$ ]] || { echo "Use a positive batch number"; exit 2; }
: "${GROQ_API_KEY:?Set GROQ_API_KEY before submission}"
export GROQ_MIN_REQUEST_INTERVAL_S=65
run="$parent/higher-count-screen-$screen/batch-$batch"
mkdir -p "$run"
exec 9>"$run/.lock"
flock -n 9 || { echo 'This batch is already running'; exit 1; }
tool="$PWD/human_opt_batch_tools/groq_rewrite_batch.py"
common=(--dataset-root "$PWD/grpo_inputs" --example-suite "$scratch/grpo/original-examples-v2/manifest.json"
        --screen "$parent/higher-count-screen-$screen" --pilot "$parent/groq-rewrites-higher-count-$pilot"
        --batch "$batch" --run "$run")
echo "Dataset batch artifacts: $run"
status=0
python3 -u "$tool" generate "${common[@]}" || status=$?
unset GROQ_API_KEY
python3 -u "$tool" evaluate "${common[@]}"
exit "$status"
