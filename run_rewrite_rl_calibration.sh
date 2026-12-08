#!/bin/bash
set -euo pipefail
umask 077
cd "$SLURM_SUBMIT_DIR"
work="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
out="${2:?Pass calibration run directory}"
export PYTHONPATH="$PWD/human_rewrite_sft182_tools:$PWD"
export SINGULARITYENV_PYTHONPATH="$PYTHONPATH"
script="$PWD/rewrite_rl_calibration_tools/calibrate.py"
args=(--dataset-root "$PWD/grpo_inputs" --example-suite "$work/grpo/original-examples-v2/manifest.json"
      --ranked "$work/grpo/human-optimization-training/seeds-56067/training"
      --screen "$work/grpo/human-optimization-training/higher-count-screen-57462"
      --sft "$work/sft/runs/rewrite-ordered167-62577"
      --review "$work/gptoss120b/datasets/pair-review-182.OJakh4" --run "$out")
case "$1" in
  generate)
    python3 -u "$script" prepare "${args[@]}"
    bash nyu_grpo_run.sh --gpu python -u "$script" generate "${args[@]}"
    ;;
  evaluate)
    python3 -u "$script" evaluate "${args[@]}"
    ;;
  *) printf 'Pass generate or evaluate.\n' >&2; exit 2 ;;
esac
