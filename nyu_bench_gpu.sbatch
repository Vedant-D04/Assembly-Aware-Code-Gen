#!/bin/bash
#SBATCH --job-name=bench-gpu
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=c24m170-a100-2
#SBATCH --gres=gpu:a100:2
#SBATCH --nodes=1
#SBATCH --ntasks=1
#SBATCH --cpus-per-task=8
#SBATCH --mem=120G
#SBATCH --time=04:00:00
#SBATCH --output=logs/bench-gpu-%j.out
# MultiPL-E benchmark GPU phases (bench_tools/multipl_bench.py). Usage:
#   sbatch nyu_bench_gpu.sbatch drivers OUT                 GPT-OSS-120B writes the stress drivers
#   sbatch nyu_bench_gpu.sbatch generate OUT ARM [ARM ...]  prepare (arms whose adapter exists now), then Qwen answers
#   sbatch nyu_bench_gpu.sbatch teacher OUT NAME:gptoss:efficient  prepare, then GPT-OSS-120B answers (stronger model)
set -euo pipefail
umask 077
cd "$SLURM_SUBMIT_DIR"
scratch="${SCRATCH:-/scratch/$(id -un)}"
work="$scratch/assembly-aware"
phase="${1:?Pass drivers or generate}"; out="${2:?Pass the output folder}"; shift 2
export SINGULARITYENV_CUDA_VISIBLE_DEVICES="${CUDA_VISIBLE_DEVICES:?Slurm did not set GPU visibility}"
export SINGULARITYENV_VLLM_WORKER_MULTIPROC_METHOD=spawn
export SINGULARITYENV_OMP_NUM_THREADS="$SLURM_CPUS_PER_TASK"
export SINGULARITYENV_PYTHONNOUSERSITE=1
export SINGULARITYENV_TOKENIZERS_PARALLELISM=false
image="$work/gptoss120b/vllm-openai-v0.15.1.sif"
py=(singularity exec --cleanenv --nv --bind "$scratch:$scratch" --bind "$HOME:$HOME" "$image" python3 -u
    "$PWD/bench_tools/multipl_bench.py")
if [[ "$phase" == drivers ]]; then
  export SINGULARITYENV_HF_HOME="$work/gptoss120b/cache/huggingface"
  export SINGULARITYENV_VLLM_CACHE_ROOT="$work/gptoss120b/cache/vllm"
  export SINGULARITYENV_VLLM_MXFP4_USE_MARLIN=1
  "${py[@]}" drivers --out "$out"
elif [[ "$phase" == teacher ]]; then  # GPT-OSS-120B answers: sbatch nyu_bench_gpu.sbatch teacher OUT NAME:gptoss:efficient
  export SINGULARITYENV_HF_HOME="$work/gptoss120b/cache/huggingface"
  export SINGULARITYENV_VLLM_CACHE_ROOT="$work/gptoss120b/cache/vllm"
  export SINGULARITYENV_VLLM_MXFP4_USE_MARLIN=1
  python3 -u bench_tools/multipl_bench.py prepare --out "$out" --reference base-plain --arms "$@"
  "${py[@]}" teacher --out "$out" --batch 256
else
  export SINGULARITYENV_HF_HOME="$work/cache/huggingface"
  export SINGULARITYENV_HF_HUB_OFFLINE=1
  export SINGULARITYENV_VLLM_CACHE_ROOT="$work/cache/vllm"
  python3 -u bench_tools/multipl_bench.py prepare --out "$out" --reference base-plain --arms "$@"
  "${py[@]}" generate --out "$out"
fi
