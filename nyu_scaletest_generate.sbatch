#!/bin/bash
#SBATCH --job-name=scaletest-gen
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=c24m170-a100-2
#SBATCH --gres=gpu:a100:2
#SBATCH --nodes=1
#SBATCH --ntasks=1
#SBATCH --cpus-per-task=8
#SBATCH --mem=120G
#SBATCH --time=04:00:00
#SBATCH --output=logs/scaletest-gen-%j.out
# GPT-OSS-120B writes one input generator per problem (scaletest_tools/scaletest.py generate).
# Online: the HF cache was deleted on 12/12, so the first run re-downloads the weights (~65 GB) into $teacher/cache/huggingface.
set -euo pipefail
umask 077
cd "$SLURM_SUBMIT_DIR"
scratch="${SCRATCH:-/scratch/$(id -un)}"
work="$scratch/assembly-aware"
teacher="$work/gptoss120b"
out="${1:?Pass the scaletest output folder}"
export SINGULARITYENV_CUDA_VISIBLE_DEVICES="${CUDA_VISIBLE_DEVICES:?Slurm did not set GPU visibility}"
export SINGULARITYENV_HF_HOME="$teacher/cache/huggingface"
export SINGULARITYENV_VLLM_CACHE_ROOT="$teacher/cache/vllm"
export SINGULARITYENV_VLLM_MXFP4_USE_MARLIN=1
export SINGULARITYENV_VLLM_WORKER_MULTIPROC_METHOD=spawn
export SINGULARITYENV_OMP_NUM_THREADS="$SLURM_CPUS_PER_TASK"
export SINGULARITYENV_PYTHONNOUSERSITE=1
singularity exec --cleanenv --nv --bind "$scratch:$scratch" --bind "$HOME:$HOME" \
  "$teacher/vllm-openai-v0.15.1.sif" python3 -u "$PWD/scaletest_tools/scaletest.py" generate --out "$out"
