#!/bin/bash
# Reuse the saved personal overlay read-only; installations require a separate session.
set -euo pipefail

gpu=()
if [[ "${1:-}" == "--gpu" ]]; then
    gpu=(--nv)
    shift
fi
if [[ $# -eq 0 ]]; then
    echo "Usage: bash nyu_run.sh [--gpu] COMMAND [ARGUMENTS...]" >&2
    exit 2
fi
project=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)
scratch=${SCRATCH:-/scratch/$(id -un)}
work="$scratch/assembly-aware"
overlay="$work/env/overlay-15GB-500K.ext3"
image=/share/apps/images/cuda12.6.3-cudnn9.5.1-ubuntu22.04.5.sif
[[ -f "$overlay" ]] || { echo "Missing saved overlay: $overlay" >&2; exit 1; }
[[ -f "$image" ]] || { echo "Missing container: $image" >&2; exit 1; }
mkdir -p "$work/cache/huggingface" "$work/cache/pip" "$work/cache/datasets" "$work/tmp"
if [[ ${#gpu[@]} -gt 0 && -n "${CUDA_VISIBLE_DEVICES:-}" ]]; then
    export SINGULARITYENV_CUDA_VISIBLE_DEVICES="$CUDA_VISIBLE_DEVICES"
fi
export SINGULARITYENV_OMP_NUM_THREADS="${SLURM_CPUS_PER_TASK:-4}"
export SINGULARITYENV_MKL_NUM_THREADS="${SLURM_CPUS_PER_TASK:-4}"

exec singularity exec --cleanenv "${gpu[@]}" \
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
        export HF_DATASETS_CACHE="$work/cache/datasets"
        export PIP_CACHE_DIR="$work/cache/pip"
        export TMPDIR="$work/tmp"
        export PYTHONNOUSERSITE=1
        export TOKENIZERS_PARALLELISM=false
        cd "$project"
        exec "$@"
    ' nyu-run "$work" "$project" "$@"
