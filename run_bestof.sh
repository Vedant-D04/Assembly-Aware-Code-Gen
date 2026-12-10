#!/bin/bash
# Shared paths for the step 2 best-of-8 jobs. Usage: bash run_bestof.sh PHASE RUN_DIR [extra args]
set -euo pipefail
umask 077
cd -- "$(dirname -- "${BASH_SOURCE[0]}")"
scratch="${SCRATCH:-/scratch/$(id -un)}"
work="$scratch/assembly-aware"
phase="${1:?Pass check, prepare, generate, score or summary}"
run="${2:?Pass the run directory}"
shift 2
# BESTOF_SPLIT, BESTOF_ADAPTER (a LoRA folder, or "none" for the base model) and BESTOF_SEEDS (a seeds folder holding
# training/ and validation/) are passed with sbatch --export. Phases refine-* run bestof_tools/refine.py.
split="${BESTOF_SPLIT:-validation}"
adapter="${BESTOF_ADAPTER:-$work/sft/runs/rewrite-ordered167-62577/training/adapter}"
args=(--run "$run" --dataset-root "$PWD/grpo_inputs" --split "$split"
      --example-suite "$work/grpo/original-examples-v2/manifest.json"
      --seeds "${BESTOF_SEEDS:-$work/grpo/human-optimization-training/seeds-56067}/$split"
      --difftest "$work/difftest/human-agreement-v1"
      --adapter "$adapter")
script="$PWD/bestof_tools/bestof.py"
if [[ "$phase" == refine-* ]]; then
  script="$PWD/bestof_tools/refine.py"
  phase="${phase#refine-}"
  [[ "$phase" == check ]] && phase=invalid
fi
case "$phase" in
  generate)
    image="$work/gptoss120b/vllm-openai-v0.15.1.sif"
    mkdir -p "$work/cache/vllm"
    export SINGULARITYENV_CUDA_VISIBLE_DEVICES="${CUDA_VISIBLE_DEVICES:?Slurm did not set GPU visibility}"
    export SINGULARITYENV_HF_HOME="$work/cache/huggingface"
    export SINGULARITYENV_HF_HUB_OFFLINE=1
    export SINGULARITYENV_VLLM_CACHE_ROOT="$work/cache/vllm"
    export SINGULARITYENV_VLLM_WORKER_MULTIPROC_METHOD=spawn
    export SINGULARITYENV_OMP_NUM_THREADS="${SLURM_CPUS_PER_TASK:-4}"
    export SINGULARITYENV_PYTHONNOUSERSITE=1
    export SINGULARITYENV_TOKENIZERS_PARALLELISM=false
    singularity exec --cleanenv --nv --bind "$scratch:$scratch" --bind "$HOME:$HOME" "$image" \
      python3 -u "$script" generate "${args[@]}" "$@"
    ;;
  check|prepare|prepare-from|score|summary)
    export PYTHONPATH="$PWD/human_rewrite_sft182_tools:$PWD/bestof_tools/vendor:$PWD"
    python3 -u "$script" "$phase" "${args[@]}" "$@"
    ;;
  *) printf 'Unknown phase: %s\n' "$phase" >&2; exit 2 ;;
esac
