#!/bin/bash
#SBATCH --job-name=gptoss120b-smoke
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=c24m170-a100-2
#SBATCH --gres=gpu:a100:2
#SBATCH --nodes=1
#SBATCH --ntasks=1
#SBATCH --cpus-per-task=8
#SBATCH --mem=120G
#SBATCH --time=03:00:00
#SBATCH --output=logs/gptoss120b-smoke-%j.out
set -euo pipefail
umask 077
cd "$SLURM_SUBMIT_DIR"

scratch="${SCRATCH:-/scratch/$(id -un)}"
work="$scratch/assembly-aware/gptoss120b"
run="$work/smoke-$SLURM_JOB_ID"
manifest="$scratch/assembly-aware/grpo/human-optimization-training/higher-count-screen-${1:-57462}/rewrite_manifest.json"
[[ -s "$manifest" ]]
export SINGULARITY_CACHEDIR="$work/cache/singularity"
export SINGULARITY_TMPDIR="$work/tmp"
mkdir -p "$run" "$work/cache/huggingface" "$work/cache/vllm" "$SINGULARITY_CACHEDIR" "$SINGULARITY_TMPDIR"
echo "Smoke-test artifacts: $run"
df -h "$work" /dev/shm
nvidia-smi

image="$work/vllm-openai-v0.15.1.sif"
(
    flock 9
    if [[ ! -s "$image" ]]; then
        staging="$work/vllm-openai-v0.15.1-$SLURM_JOB_ID.sif"
        trap 'rm -f -- "$staging"' EXIT
        singularity pull "$staging" docker://vllm/vllm-openai:v0.15.1
        mv -- "$staging" "$image"
    fi
) 9>"$work/image.lock"

nvidia-smi --query-gpu=timestamp,index,name,memory.used,memory.total,utilization.gpu \
    --format=csv -l 2 > "$run/gpu-memory.csv" &
monitor=$!
trap 'kill "$monitor" 2>/dev/null || true; wait "$monitor" 2>/dev/null || true' EXIT
export SINGULARITYENV_CUDA_VISIBLE_DEVICES="${CUDA_VISIBLE_DEVICES:?Slurm did not set GPU visibility}"
export SINGULARITYENV_HF_HOME="$work/cache/huggingface"
export SINGULARITYENV_VLLM_CACHE_ROOT="$work/cache/vllm"
export SINGULARITYENV_VLLM_MXFP4_USE_MARLIN=1
export SINGULARITYENV_VLLM_WORKER_MULTIPROC_METHOD=spawn
export SINGULARITYENV_OMP_NUM_THREADS="$SLURM_CPUS_PER_TASK"
export SINGULARITYENV_PYTHONNOUSERSITE=1
singularity exec --cleanenv --nv --bind "$scratch:$scratch" --bind "$HOME:$HOME" \
    "$image" python3 -u "$PWD/gptoss120b_nyu_smoke.py" "$manifest" "$run"
echo "Smoke test passed: $run/summary.json"
