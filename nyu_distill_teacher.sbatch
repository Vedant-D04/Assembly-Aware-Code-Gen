#!/bin/bash
#SBATCH --job-name=distill-teacher
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=c24m170-a100-2
#SBATCH --gres=gpu:a100:2
#SBATCH --nodes=1
#SBATCH --ntasks=1
#SBATCH --cpus-per-task=8
#SBATCH --mem=120G
#SBATCH --time=12:00:00
#SBATCH --output=logs/distill-teacher-%j.out
# GPT-OSS-120B answers the CodeNet training prompts (distill_tools/distill.py teacher). Resumable.
# Usage: sbatch nyu_distill_teacher.sbatch RUN [extra distill.py flags]
set -euo pipefail
umask 077
cd "$SLURM_SUBMIT_DIR"
scratch="${SCRATCH:-/scratch/$(id -un)}"
work="$scratch/assembly-aware"
export SINGULARITYENV_CUDA_VISIBLE_DEVICES="${CUDA_VISIBLE_DEVICES:?Slurm did not set GPU visibility}"
export SINGULARITYENV_VLLM_WORKER_MULTIPROC_METHOD=spawn
export SINGULARITYENV_OMP_NUM_THREADS="$SLURM_CPUS_PER_TASK"
export SINGULARITYENV_PYTHONNOUSERSITE=1
export SINGULARITYENV_TOKENIZERS_PARALLELISM=false
export SINGULARITYENV_HF_HOME="$work/gptoss120b/cache/huggingface"
export SINGULARITYENV_VLLM_CACHE_ROOT="$work/gptoss120b/cache/vllm"
export SINGULARITYENV_VLLM_MXFP4_USE_MARLIN=1
singularity exec --cleanenv --nv --bind "$scratch:$scratch" --bind "$HOME:$HOME" \
  "$work/gptoss120b/vllm-openai-v0.15.1.sif" python3 -u "$PWD/distill_tools/distill.py" teacher --run "${1:?}" "${@:2}"
