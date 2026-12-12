#!/bin/bash
# Requeue the two prompt-baseline chains (efficient-base, generic-base) after a Slurm admin hold or system cancel.
# Run from code-shared on the account that owns the runs:
#   export SCRATCH=/scratch/vp2852; cd $SCRATCH/assembly-aware/code-shared && bash requeue_baselines.sh 75836-75843
# The argument is the range of the old job IDs of both chains (prepare, generate, score, summary for each).
# It prints their state and the prepare logs, cancels whatever is left of them, moves each old run folder aside
# (nothing is deleted), and submits both chains again.
set -euo pipefail
cd -- "$(dirname -- "${BASH_SOURCE[0]}")"
range="${1:?Pass the old job ID range, for example 75836-75843}"
first="${range%-*}"; last="${range#*-}"
[[ "$first" =~ ^[0-9]+$ && "$last" =~ ^[0-9]+$ && "$last" -ge "$first" && $((last - first)) -lt 20 ]] || {
  echo "Bad range: $range" >&2; exit 1; }
[[ -n "${SCRATCH:-}" ]] || { echo "export SCRATCH=/scratch/\$(id -un) first" >&2; exit 1; }
unset SBATCH_EXPORT SBATCH_GET_USER_ENV SLURM_GET_USER_ENV SBATCH_HOLD SBATCH_DEPENDENCY
export SLURM_EXPORT_ENV=ALL
work="$SCRATCH/assembly-aware"
out="$work/sft/runs/expert-iter.UMQOh4"
seeds="$work/grpo/human-optimization-training/seeds-typical"
ids=$(seq -s, "$first" "$last")
echo "== Old jobs"
sacct -X -n -j "$ids" -o JobID%14,JobName%18,State%28,Reason%32,Elapsed || true
for id in $(seq "$first" "$last"); do
  f="logs/bestof8-prepare-$id.out"
  [[ -f "$f" ]] && { echo "== $f"; tail -n 5 "$f"; }
  # A Python error is a code problem, not a Slurm hiccup: resubmitting would fail the same way.
  if [[ -f "$f" ]] && grep -q Traceback "$f"; then echo "Prepare $id failed with a Python error; send this output to Vedant" >&2; exit 1; fi
done
# Refuse if either run already has scores: that would mean real work, not a failed start.
for r in efficient-base generic-base; do
  if [[ -d "$out/$r/scores" ]] && compgen -G "$out/$r/scores/*.json" >/dev/null; then
    echo "$out/$r already has scores; not touching it" >&2; exit 1
  fi
done
scancel $(seq "$first" "$last") 2>/dev/null || true
sleep 5
mkdir -p logs
k=--kill-on-invalid-dep=yes
sub() { local id; id=$(sbatch --parsable "$@"); [[ -n "$id" ]] || exit 1; echo "${id%%;*}"; }
{
  echo "Requeued by $(id -un) on $(date '+%F %T') (old jobs $range)"
  for pair in "efficient-base efficient" "generic-base generic"; do
    set -- $pair
    r=$1; mode=$2
    [[ -e "$out/$r" ]] && mv "$out/$r" "$out/$r.failed-$(date +%s)"
    V="--export=ALL,BESTOF_SPLIT=validation,BESTOF_ADAPTER=none,BESTOF_SEEDS=$seeds,BESTOF_PROMPT=$mode"
    p=$(sub $V nyu_bestof_prepare.sbatch "$out/$r")
    g=$(sub $V $k --dependency=afterok:$p --time=02:00:00 nyu_bestof_generate.sbatch "$out/$r")
    s=$(sub $V $k --dependency=afterok:$g --time=01:30:00 nyu_bestof_score.sbatch "$out/$r")
    m=$(sub $V $k --dependency=afterany:$s nyu_bestof_summary.sbatch "$out/$r")
    echo "$r: prepare $p, generate $g, score $s, summary $m"
  done
} | tee -a "$out/jobs.txt"
