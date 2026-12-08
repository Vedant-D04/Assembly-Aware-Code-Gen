#!/bin/bash
#SBATCH --job-name=rewrite-rationale-teacher
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=c24m170-a100-2
#SBATCH --gres=gpu:a100:2
#SBATCH --nodes=1
#SBATCH --ntasks=1
#SBATCH --cpus-per-task=8
#SBATCH --mem=120G
#SBATCH --time=02:00:00
#SBATCH --output=logs/rewrite-rationale-teacher-%j.out
set -euo pipefail
umask 077
cd "$SLURM_SUBMIT_DIR"
scratch="${SCRATCH:-/scratch/$(id -un)}"
work="$scratch/assembly-aware"
teacher="$work/gptoss120b"
run="${1:?Pass the pilot run directory}"
echo "Teacher annotations: $run/teacher"
exec 8>"$run/teacher.lock"
flock -n 8
export SINGULARITYENV_CUDA_VISIBLE_DEVICES="${CUDA_VISIBLE_DEVICES:?Slurm did not set GPU visibility}"
export SINGULARITYENV_HF_HOME="$teacher/cache/huggingface"
export SINGULARITYENV_VLLM_CACHE_ROOT="$teacher/cache/vllm"
export SINGULARITYENV_VLLM_MXFP4_USE_MARLIN=1
export SINGULARITYENV_VLLM_WORKER_MULTIPROC_METHOD=spawn
export SINGULARITYENV_OMP_NUM_THREADS="$SLURM_CPUS_PER_TASK"
export SINGULARITYENV_PYTHONNOUSERSITE=1
singularity exec --cleanenv --nv --bind "$scratch:$scratch" --bind "$HOME:$HOME" \
  "$teacher/vllm-openai-v0.15.1.sif" python3 -u "$PWD/rewrite_rationale_tools/pilot.py" annotate \
  --work "$work" --project "$PWD" --run "$run"
