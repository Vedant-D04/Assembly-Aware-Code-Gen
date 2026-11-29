#!/bin/bash
# Runs use the GRPO overlay read-only; setup uses an exclusive writable lock.
set -euo pipefail
project=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)
scratch=${SCRATCH:-/scratch/$(id -un)}
work="$scratch/assembly-aware"
overlay="$work/env/overlay-grpo.ext3"
image=/share/apps/images/cuda12.6.3-cudnn9.5.1-ubuntu22.04.5.sif
gpu=()
if [[ "${1:-}" == "--gpu" ]]; then
    gpu=(--nv)
    shift
fi
[[ $# -gt 0 ]] || { echo "Usage: bash nyu_grpo_run.sh [--gpu] COMMAND ..." >&2; exit 2; }
[[ -f "$overlay" && -f "$image" && -f "$work/grpo/setup/cpu_smoke.json" ]] || { echo "Complete GRPO environment setup first" >&2; exit 1; }
exec 9>"$work/env/overlay-grpo.lock"
flock -n -s 9 || { echo "GRPO setup is using the overlay writable; wait for completion" >&2; exit 1; }
[[ ! -e "$work/grpo/setup/INCOMPLETE" ]] || { echo "GRPO setup has not completed successfully" >&2; exit 1; }
mkdir -p "$work/grpo/tmp" "$work/cache/huggingface" "$work/grpo/cache/datasets"
if [[ ${#gpu[@]} -gt 0 && -n "${CUDA_VISIBLE_DEVICES:-}" ]]; then
    export SINGULARITYENV_CUDA_VISIBLE_DEVICES="$CUDA_VISIBLE_DEVICES"
fi
export SINGULARITYENV_OMP_NUM_THREADS="${SLURM_CPUS_PER_TASK:-2}"
export SINGULARITYENV_MKL_NUM_THREADS="${SLURM_CPUS_PER_TASK:-2}"
# Do not exec here: this parent keeps the shared overlay lock until exit.
singularity exec --cleanenv "${gpu[@]}" \
    --bind "$scratch:$scratch" --bind "$HOME:$HOME" \
    --overlay "$overlay:ro" "$image" \
    /bin/bash -c '
        set -euo pipefail
        work=$1
        project=$2
        shift 2
        source /ext3/miniforge3/etc/profile.d/conda.sh
        conda activate /ext3/envs/assembly-ai
        export HF_HOME="$work/cache/huggingface"
        export HF_DATASETS_CACHE="$work/grpo/cache/datasets"
        export TMPDIR="$work/grpo/tmp"
        export PYTHONNOUSERSITE=1
        export TOKENIZERS_PARALLELISM=false
        cd "$project"
        exec "$@"
    ' grpo-run "$work" "$project" "$@"
