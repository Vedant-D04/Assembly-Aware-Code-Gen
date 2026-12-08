#!/bin/bash
#SBATCH --job-name=gptoss120b-pilot
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=c24m170-a100-2
#SBATCH --gres=gpu:a100:2
#SBATCH --nodes=1
#SBATCH --ntasks=1
#SBATCH --cpus-per-task=8
#SBATCH --mem=120G
#SBATCH --time=01:30:00
#SBATCH --output=logs/gptoss120b-pilot-%j.out
set -euo pipefail
umask 077
cd "$SLURM_SUBMIT_DIR"

scratch="${SCRATCH:-/scratch/$(id -un)}"
work="$scratch/assembly-aware/gptoss120b"
grpo="$scratch/assembly-aware/grpo"
screen="$grpo/human-optimization-training/higher-count-screen-${1:?Supply screen job ID}"
smoke="$work/smoke-${2:?Supply passing smoke-test job ID}/summary.json"
run="$work/pilot-$SLURM_JOB_ID"
image="$work/vllm-openai-v0.15.1.sif"
[[ -s "$smoke" && -s "$image" ]]
echo "Pilot artifacts: $run"
export SINGULARITYENV_CUDA_VISIBLE_DEVICES="${CUDA_VISIBLE_DEVICES:?Slurm did not set GPU visibility}"
export SINGULARITYENV_HF_HOME="$work/cache/huggingface"
export SINGULARITYENV_VLLM_CACHE_ROOT="$work/cache/vllm"
export SINGULARITYENV_VLLM_MXFP4_USE_MARLIN=1
export SINGULARITYENV_VLLM_WORKER_MULTIPROC_METHOD=spawn
export SINGULARITYENV_OMP_NUM_THREADS="$SLURM_CPUS_PER_TASK"
export SINGULARITYENV_PYTHONNOUSERSITE=1
singularity exec --cleanenv --nv --bind "$scratch:$scratch" --bind "$HOME:$HOME" "$image" \
    python3 -u "$PWD/human_opt_local_teacher_tools/gptoss120b_nyu_pilot.py" generate \
    --screen "$screen" --run "$run" --dataset-root "$PWD/grpo_inputs" \
    --example-suite "$grpo/original-examples-v2/manifest.json" --smoke "$smoke"
