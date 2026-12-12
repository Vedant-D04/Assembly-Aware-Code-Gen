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
  score)
    export PYTHONPATH="$PWD/human_rewrite_sft182_tools:$PWD/bestof_tools/vendor:$PWD"
    if [[ -z "${SLURM_ARRAY_TASK_ID:-}" ]]; then
      python3 -u "$script" score "${args[@]}" "$@"
      exit
    fi
    # Packed scoring. NYU bills every task for 24 CPUs, so the first task to start scores every unclaimed shard
    # (its own and later ones) in parallel, one pinned core per shard, and later tasks find nothing left and exit.
    # Shards are claimed with mkdir, which is atomic, so no shard is scored twice.
    rest=(); total=""
    while [[ $# -gt 0 ]]; do
      case "$1" in
        --shard) shift 2 ;;
        --shards) total="$2"; shift 2 ;;
        *) rest+=("$1"); shift ;;
      esac
    done
    total="${total:-${SLURM_ARRAY_TASK_COUNT:?}}"
    claims="$run/score-claims"
    mkdir -p "$claims"
    # At most 12 at once, so parallel g++ builds stay inside the 8 GB the score jobs request.
    read -r -a cores <<< "$(python3 -c 'import os; print(*sorted(os.sched_getaffinity(0))[:12])')"
    me="${SLURM_ARRAY_JOB_ID:-x}_${SLURM_ARRAY_TASK_ID}"
    echo "Packed scoring from task $SLURM_ARRAY_TASK_ID: shards $SLURM_ARRAY_TASK_ID..$((total - 1)) of $total on ${#cores[@]} cores"
    worker() {
      local core="$1" s
      for ((s = SLURM_ARRAY_TASK_ID; s < total; s++)); do
        local claim="$claims/shard-$s-of-$total"
        if mkdir "$claim" 2>/dev/null; then
          mkdir "$claim/run-$$"
          echo "$me" > "$claim/owner"
        elif [[ "$(cat "$claim/owner" 2>/dev/null)" == "$me" ]] && mkdir "$claim/run-$$" 2>/dev/null; then
          : # this task was requeued after claiming the shard; score it again (finished problems are skipped)
        else
          continue
        fi
        echo "core $core: shard $s"
        taskset -c "$core" python3 -u "$script" score "${args[@]}" "${rest[@]}" --shard "$s" --shards "$total" \
          || { echo "shard $s failed" >&2; return 1; }
      done
    }
    pids=()
    for core in "${cores[@]}"; do worker "$core" & pids+=($!); done
    status=0
    for pid in "${pids[@]}"; do wait "$pid" || status=1; done
    exit $status
    ;;
  check|prepare|prepare-from|summary)
    export PYTHONPATH="$PWD/human_rewrite_sft182_tools:$PWD/bestof_tools/vendor:$PWD"
    python3 -u "$script" "$phase" "${args[@]}" "$@"
    ;;
  *) printf 'Unknown phase: %s\n' "$phase" >&2; exit 2 ;;
esac
