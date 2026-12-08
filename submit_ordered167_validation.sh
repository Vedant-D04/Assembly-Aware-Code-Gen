#!/bin/bash
set -euo pipefail
umask 077
cd -- "$(dirname -- "${BASH_SOURCE[0]}")"
work="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
low=62577
high="${1:-}"
if [[ -z "$high" ]]; then
  user=$(id -un)
  history=$(sacct -X -n -P -S now-7days -u "$user" --format=JobID,JobName%40,Submit)
  active=$(squeue -h -u "$user" -n rewrite-ordered167-lr1e4 -o '%i|%j|%V')
  high=$(awk -F '|' '$2 == "rewrite-ordered167-lr1e4" && $1 ~ /^[0-9]+$/ {print $3, $1}' \
    <<< "$history"$'\n'"$active" | sort | tail -n 1 | awk '{print $2}')
fi
if [[ ! "$high" =~ ^[0-9]+$ || "$high" == "$low" ]]; then
  printf 'Supply the higher-learning-rate job ID as the first argument.\n' >&2
  exit 1
fi

low_run="$work/sft/runs/rewrite-ordered167-$low"
high_run="$work/sft/runs/rewrite-ordered167-lr1e4-$high"
running=$(squeue -h -u "$(id -un)" -o '%i')
dependencies=()
for id in "$low" "$high"; do
  folder="$low_run"
  [[ "$id" == "$low" ]] || folder="$high_run"
  if grep -Fxq "$id" <<< "$running"; then
    dependencies+=("$id")
  elif ! python3 - "$folder/training/sft_metadata.json" <<'PY'
import json
import sys
from pathlib import Path

path = Path(sys.argv[1])
sys.exit(not path.is_file() or json.loads(path.read_text())["status"] != "completed")
PY
  then
    printf 'Training job %s has no completed adapter and is absent from the queue.\n' "$id" >&2
    exit 1
  fi
done

mkdir -p logs "$work/sft/runs"
run=$(mktemp -d "$work/sft/runs/rewrite-lr-validation.XXXXXX")
printf 'Training jobs: %s at 2e-5, %s at 1e-4\nValidation directory: %s\n' "$low" "$high" "$run"
printf '%s\n' "$run" > logs/latest-rewrite-lr-validation.path
unset SBATCH_EXPORT SBATCH_GET_USER_ENV SLURM_GET_USER_ENV SBATCH_HOLD SBATCH_DEPENDENCY
export SLURM_EXPORT_ENV=ALL
prep=$(sbatch --parsable --export=ALL --job-name=rewrite-lr-val-prep \
  --output=logs/rewrite-lr-val-prep-%j.out nyu_ordered167_validation_cpu.sbatch \
  prepare "$run" "$low_run" "$high_run")
prep=${prep%%;*}
printf 'Prepare=%s\n' "$prep" | tee "$run/jobs.txt"
depend=afterok:$prep
for id in "${dependencies[@]}"; do
  depend+=":$id"
done
gen=$(sbatch --parsable --export=ALL --kill-on-invalid-dep=yes --dependency="$depend" \
  nyu_ordered167_validation_gpu.sbatch "$run" "$low_run" "$high_run")
gen=${gen%%;*}
printf 'Generate=%s\n' "$gen" | tee -a "$run/jobs.txt"
evaluation=$(sbatch --parsable --export=ALL --kill-on-invalid-dep=yes --dependency="afterok:$gen" \
  --job-name=rewrite-lr-val-eval --output=logs/rewrite-lr-val-eval-%j.out \
  nyu_ordered167_validation_cpu.sbatch evaluate "$run" "$low_run" "$high_run")
printf 'Evaluate=%s\n' "${evaluation%%;*}" | tee -a "$run/jobs.txt"
