#!/bin/bash
# Same explicit environment handling as the successful LIBERO/GRPO submissions.
set -euo pipefail
project=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)
cd "$project"
mkdir -p logs
env -u SBATCH_EXPORT -u SBATCH_GET_USER_ENV -u SLURM_GET_USER_ENV \
    SLURM_EXPORT_ENV=ALL \
    sbatch --export=ALL --chdir="$project" \
    --output="$project/logs/grpo-val100-%j.out" nyu_grpo_validation100.sbatch
