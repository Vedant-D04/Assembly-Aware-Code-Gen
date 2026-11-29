#!/bin/bash
# Same environment-retrieval handling as the successful LIBERO submission.
set -euo pipefail
project=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)
cd "$project"
mkdir -p logs
env -u SBATCH_EXPORT -u SBATCH_GET_USER_ENV -u SLURM_GET_USER_ENV \
    SLURM_EXPORT_ENV=ALL \
    sbatch --export=ALL --chdir="$project" \
    --output="$project/logs/grpo-pilot16-%j.out" nyu_grpo_pilot.sbatch
