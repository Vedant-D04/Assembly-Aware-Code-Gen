#!/bin/bash
# Shared paths for the step 4 preference jobs. Usage: bash run_dpo.sh PHASE [dpo.py args]
set -euo pipefail
umask 077
cd -- "$(dirname -- "${BASH_SOURCE[0]}")"
work="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
phase="${1:?Pass check, humans, ceiling or train}"
shift
humans=(--min-humans "$PWD/dpo_humans" --diff-humans "$PWD/difftest_humans")
path="$PWD/human_rewrite_sft182_tools:$PWD/bestof_tools/vendor:$PWD"
case "$phase" in
  check)
    test -s dpo_humans/manifest.json || { echo "dpo_humans/ is missing: unzip dpo_humans.zip here" >&2; exit 1; }
    test -s difftest_humans/humans.json || { echo "difftest_humans/ is missing" >&2; exit 1; }
    # Run from bestof_tools/ so the stale root modules do not shadow vendor/ (as when dpo.py runs as a script).
    (cd bestof_tools && PYTHONPATH="$path" python3 -c "
import sys; sys.path.append('../difftest_tools')
from mine_local_optimization_patches import check_patch
from optimize_human_solutions import tested_build
from original_example_suite import verified_cases
from ablate_sampled_endl import replace_endl
from difftest import check_program
import dpo
import benchmark_grpo_runtime, mine_local_optimization_patches
print('dpo imports ok:', benchmark_grpo_runtime.__file__, mine_local_optimization_patches.__file__)")
    ;;
  humans)
    export PYTHONPATH="$path"
    python3 -u bestof_tools/dpo.py humans "${humans[@]}" --dataset-root "$PWD/grpo_inputs" \
      --example-suite "$work/grpo/original-examples-v2/manifest.json" \
      --difftest "$work/difftest/human-agreement-v1" "$@"
    ;;
  ceiling)
    PYTHONPATH="$path" python3 -u bestof_tools/dpo.py ceiling "$@"
    ;;
  train)
    export SINGULARITYENV_PYTHONPATH="$path"
    export SINGULARITYENV_HF_HUB_OFFLINE=1
    bash nyu_grpo_run.sh --gpu python -u "$PWD/bestof_tools/dpo.py" train "${humans[@]}" "$@"
    ;;
  *) printf 'Unknown phase: %s\n' "$phase" >&2; exit 2 ;;
esac
