#!/bin/bash
#SBATCH --job-name=rewrite-dual
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=c24m170-a100-2
#SBATCH --gres=gpu:a100:2
#SBATCH --nodes=1
#SBATCH --ntasks=1
#SBATCH --cpus-per-task=8
#SBATCH --mem=120G
#SBATCH --time=03:00:00
#SBATCH --output=logs/rewrite-dual-%j.out
set -euo pipefail
umask 077
cd "$SLURM_SUBMIT_DIR"
review="${1:?Pass the pair review directory}"
run="${2:?Pass the frozen pilot directory}"
export SLURM_EXPORT_ENV=ALL

launch_step() {
  local name=$1
  shift
  srun --job-name="$name" --exact --nodes=1 --ntasks=1 --cpus-per-task=4 \
    --mem=60G --gres=gpu:a100:1 bash -c '
      visible=${CUDA_VISIBLE_DEVICES:-}
      if [[ -z "$visible" || "$visible" == *,* ]]; then
        printf "Expected one GPU, got CUDA_VISIBLE_DEVICES=%q\n" "$visible" >&2
        exit 1
      fi
      printf "CUDA_VISIBLE_DEVICES=%s\n" "$visible"
      exec bash "$@"
    ' "$name" "$@"
}

launch_step baseline nyu_rewrite_assisted_arm.sbatch "$review" "$run" base \
  >"logs/rewrite-assisted-$SLURM_JOB_ID.out" 2>&1 &
baseline_pid=$!
launch_step playbook nyu_rewrite_assisted_playbook.sbatch "$run" \
  >"logs/rewrite-playbook-$SLURM_JOB_ID.out" 2>&1 &
playbook_pid=$!

baseline_status=0
playbook_status=0
wait "$baseline_pid" || baseline_status=$?
wait "$playbook_pid" || playbook_status=$?
printf 'Baseline exit code %s\nPlaybook exit code %s\n' "$baseline_status" "$playbook_status"
[[ "$baseline_status" == 0 && "$playbook_status" == 0 ]]
