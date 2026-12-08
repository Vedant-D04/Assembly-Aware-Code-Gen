#!/bin/bash
#SBATCH --job-name=groq-rewrite-overnight
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=n2c48m24
#SBATCH --cpus-per-task=1
#SBATCH --mem=8G
#SBATCH --time=16:00:00
#SBATCH --output=logs/groq-rewrite-overnight-%j.out
set -euo pipefail
umask 077
cd "$SLURM_SUBMIT_DIR"
: "${GROQ_API_KEY:?Set GROQ_API_KEY before submission}"

screen="${1:?Supply CPU screen job ID}"
pilot="${2:?Supply higher-count pilot job ID}"
root="${SCRATCH:-/scratch/$(id -un)}/assembly-aware/grpo/human-optimization-training/higher-count-screen-$screen"
exec 8>"$root/.overnight.lock"
flock -n 8 || { echo "An overnight job already owns this screen"; exit 1; }

end="${SLURM_JOB_END_TIME:-$(($(date +%s) + 16 * 3600))}"
export GROQ_GENERATION_DEADLINE_EPOCH=$((end - 1800))

for batch in {1..8}; do
    marker="$root/batch-$batch/.overnight-complete"
    if [[ -f "$marker" ]]; then
        echo "Batch $batch/8 already finished and verified"
        continue
    fi
    if (( $(date +%s) + 90 >= GROQ_GENERATION_DEADLINE_EPOCH )); then
        echo "Generation time budget reached before batch $batch/8"
        exit 75
    fi
    bash nyu_groq_rewrite_batch.sbatch "$screen" "$pilot" "$batch"
    touch "$marker"
done
echo "Finished all eight higher-count batches"
