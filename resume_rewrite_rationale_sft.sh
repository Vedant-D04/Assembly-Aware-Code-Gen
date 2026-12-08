#!/bin/bash
# Recover the original pilot without resubmitting the GPT-OSS teacher.
set -euo pipefail
umask 077
cd -- "$(dirname -- "${BASH_SOURCE[0]}")"
run="${1:?Pass the original pilot run directory}"
[[ -s "$run/plan.json" && -s "$run/jobs.txt" ]]
exec 8>"$run/sft-resubmission.lock"
flock -n 8
unset SBATCH_EXPORT SBATCH_GET_USER_ENV SLURM_GET_USER_ENV
export SLURM_EXPORT_ENV=ALL

latest_job() {
  sed -n "s/^$1=//p" "$run/jobs.txt" | tail -n 1
}

job_state() {
  sacct -X -n -P -j "$1" --format=JobIDRaw,State%40 |
    awk -F '|' -v id="$1" '$1 == id { split($2, parts, " "); print parts[1]; exit }'
}

teacher=$(latest_job Teacher)
teacher_state=$(job_state "$teacher")
for label in Control Rationale; do
  previous=$(latest_job "$label")
  state=$(job_state "$previous")
  case "$state" in
    FAILED|CANCELLED*|TIMEOUT|OUT_OF_MEMORY|NODE_FAIL|BOOT_FAIL|DEADLINE) ;;
    *) printf '%s %s: %s, keeping existing job\n' "$label" "$previous" "${state:-status unavailable}"; continue ;;
  esac
  options=(--parsable --export=ALL)
  if [[ "$label" == Rationale ]]; then
    case "$teacher_state" in
      COMPLETED) ;;
      PENDING|CONFIGURING|RUNNING|COMPLETING)
        options+=(--kill-on-invalid-dep=yes "--dependency=afterok:$teacher") ;;
      *) printf 'Teacher %s has state %s. Rationale retry was not submitted.\n' "$teacher" "${teacher_state:-unavailable}"; continue ;;
    esac
    arm=rationale
    name=rewrite-rationale-sft
  else
    arm=control
    name=rewrite-code-control
  fi
  retry=$(sbatch "${options[@]}" --job-name="$name" \
    nyu_rewrite_rationale_sft.sbatch "$run" "$arm")
  printf '%s=%s\n' "$label" "${retry%%;*}" | tee -a "$run/jobs.txt"
done
