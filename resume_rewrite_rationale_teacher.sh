#!/bin/bash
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
    awk -F '|' -v id="$1" '$1 == id {split($2, parts, " "); print parts[1]; exit}'
}

teacher=$(latest_job Teacher)
rationale=$(latest_job Rationale)
state=$(job_state "$teacher")
case "$state" in
  FAILED|CANCELLED*|TIMEOUT|NODE_FAIL|OUT_OF_MEMORY|BOOT_FAIL|DEADLINE) ;;
  *) printf 'Teacher %s is %s. Keeping the existing jobs.\n' "$teacher" "${state:-status unavailable}"; exit 0 ;;
esac
rationale_state=$(job_state "$rationale")
case "$rationale_state" in
  PENDING|FAILED|CANCELLED*|TIMEOUT|NODE_FAIL|OUT_OF_MEMORY|BOOT_FAIL|DEADLINE) ;;
  *) printf 'Rationale %s is %s. Check its state before replacing the dependency.\n' "$rationale" "${rationale_state:-status unavailable}"; exit 1 ;;
esac

retry=$(sbatch --parsable --export=ALL nyu_rewrite_rationale_teacher.sbatch "$run")
retry=${retry%%;*}
printf 'Teacher=%s\n' "$retry" | tee -a "$run/jobs.txt"

if [[ "$rationale_state" == PENDING ]] &&
    scontrol update "JobId=$rationale" "Dependency=afterok:$retry"; then
  printf 'Rationale %s now waits for teacher %s.\n' "$rationale" "$retry"
else
  replacement=$(sbatch --parsable --export=ALL --kill-on-invalid-dep=yes "--dependency=afterok:$retry" \
    nyu_rewrite_rationale_sft.sbatch "$run" rationale)
  printf 'Rationale=%s\n' "${replacement%%;*}" | tee -a "$run/jobs.txt"
fi
