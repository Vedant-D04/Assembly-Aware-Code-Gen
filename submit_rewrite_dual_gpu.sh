#!/bin/bash
set -euo pipefail
cd -- "$(dirname -- "${BASH_SOURCE[0]}")"
base_job="${1:?Pass the old baseline job ID}"
playbook_job="${2:?Pass the old playbook job ID}"
review="${3:?Pass the pair review directory}"
run=$(<logs/latest-rewrite-assisted-pilot.path)
[[ "$base_job" =~ ^[0-9]+$ && "$playbook_job" =~ ^[0-9]+$ && "$base_job" != "$playbook_job" ]]
[[ -s "$run/snapshot.json" && -s "$review/pair_manifest.json" ]]

check_old_jobs() {
  local states
  states=$(squeue -h -j "$base_job,$playbook_job" -o '%i|%j|%T')
  if ! awk -F '|' -v base="$base_job" -v playbook="$playbook_job" '
    $3 != "PENDING" && $3 != "CONFIGURING" { next }
    $1 == base && $2 == "rewrite-assist-base" { base_ok = 1 }
    $1 == playbook && $2 == "rewrite-playbook" { playbook_ok = 1 }
    END { exit !(base_ok && playbook_ok) }
  ' <<< "$states" || [[ -s "$run/base/correctness_summary.json" ]]; then
    printf 'Both old jobs must be queued or configuring and the baseline must be unfinished.\n%s\n' "$states" >&2
    return 1
  fi
}

check_old_jobs
unset SBATCH_EXPORT SBATCH_GET_USER_ENV SLURM_GET_USER_ENV
export SLURM_EXPORT_ENV=ALL
new_job=$(sbatch --parsable --hold --export=ALL --dependency="afterany:$base_job:$playbook_job" \
  nyu_rewrite_dual_gpu.sbatch "$review" "$run")
new_job=${new_job%%;*}
if ! check_old_jobs || ! scancel "$base_job" "$playbook_job"; then
  scancel "$new_job"
  exit 1
fi
printf 'Dual=%s\n' "$new_job" | tee -a "$run/jobs.txt"
scontrol release "$new_job"
