#!/bin/bash
# Move the pending best-of-8 generations of the seven test runs from the 2-A100 partition to the 1-A100 partition.
# Run from code-shared on the account that owns the runs:
#   export SCRATCH=/scratch/vp2852; cd $SCRATCH/assembly-aware/code-shared && bash move_generate_1gpu.sh
# For each run it finds that run's jobs from today by their submit line. It leaves a run alone if its generation
# is already running or it has scores. Otherwise it cancels the run's queued generate, score and summary jobs and
# submits generate (1 A100) -> score -> summary again, after the run's prepare job if that is still queued.
# Training and prepare jobs are never cancelled.
set -euo pipefail
cd -- "$(dirname -- "${BASH_SOURCE[0]}")"
[[ -n "${SCRATCH:-}" ]] || { echo "export SCRATCH=/scratch/\$(id -un) first" >&2; exit 1; }
unset SBATCH_EXPORT SBATCH_GET_USER_ENV SLURM_GET_USER_ENV SBATCH_HOLD SBATCH_DEPENDENCY
export SLURM_EXPORT_ENV=ALL
work="$SCRATCH/assembly-aware"
out="$work/sft/runs/expert-iter.UMQOh4"
seeds="$work/grpo/human-optimization-training/seeds-typical"
test -f nyu_bestof_generate_1gpu.sbatch
mkdir -p logs
jobs=$(sacct -u "$(id -un)" -S "$(date -d yesterday +%F)" -X -n -P -o JobID,JobName,State,SubmitLine)
grep -qF "$out/" <<< "$jobs" || { echo "sacct shows no submit lines for $out; stopping so nothing runs twice" >&2; exit 1; }
k=--kill-on-invalid-dep=yes
sub() { local id; id=$(sbatch --parsable "$@"); [[ -n "$id" ]] || exit 1; echo "${id%%;*}"; }
active='PENDING|REQUEUED|RESV_DEL_HOLD|REQUEUE_HOLD|REQUEUE_FED|SUSPENDED|CONFIGURING|RESIZING'
{
echo "Moved to 1 A100 by $(id -un) on $(date '+%F %T')"
while read -r run adapter mode; do
  [[ "$adapter" == - ]] && adapter=none || adapter="$out/$adapter"
  mine=$(awk -F'|' -v r="$out/$run" '{n=split($4,w," "); if (w[n]==r) print}' <<< "$jobs")
  if compgen -G "$out/$run/scores/*.json" >/dev/null; then echo "$run: already scoring or scored; left alone"; continue; fi
  if grep -E '\|bestof8-generate1?\|(RUNNING|COMPLETED)\|' <<< "$mine" >/dev/null; then
    echo "$run: a generation is running or done; left alone"; continue; fi
  prep=$(awk -F'|' -v a="$active|RUNNING" '$2=="bestof8-prepare" && $3 ~ "^("a")" {print $1}' <<< "$mine" | tail -n 1)
  if [[ -z "$prep" && ! -f "$out/$run/prepared.json" ]]; then
    echo "$run: no prepared.json and no queued prepare job; skipped (send this to Vedant)"; continue; fi
  # A 2-GPU attempt that died before generating anything may have written run_meta.json with tensor parallel 2,
  # which the 1-GPU run would refuse. Move it aside only if no generation was saved.
  if [[ -f "$out/$run/run_meta.json" ]] && grep -q '"tensor_parallel_size": 2' "$out/$run/run_meta.json"; then
    if find "$out/$run/greedy" "$out/$run/samples" -name generation.json 2>/dev/null | grep -q .; then
      echo "$run: has 2-GPU generations already; left alone (send this to Vedant)"; continue; fi
    mv "$out/$run/run_meta.json" "$out/$run/run_meta.tp2-$(date +%s).json"
  fi
  old=$(awk -F'|' -v a="$active" '$2 ~ /^bestof8-(generate1?|score|summary)$/ && $3 ~ "^("a")" {print $1}' <<< "$mine")
  [[ -n "$old" ]] && scancel $old
  V="--export=ALL,BESTOF_SPLIT=validation,BESTOF_ADAPTER=$adapter,BESTOF_SEEDS=$seeds,BESTOF_PROMPT=$mode"
  d=(); [[ -n "$prep" ]] && d=($k --dependency=afterok:$prep)
  g=$(sub $V "${d[@]}" nyu_bestof_generate_1gpu.sbatch "$out/$run")
  s=$(sub $V $k --dependency=afterok:$g --time=01:30:00 nyu_bestof_score.sbatch "$out/$run")
  m=$(sub $V $k --dependency=afterany:$s nyu_bestof_summary.sbatch "$out/$run")
  echo "$run: cancelled [${old//$'\n'/ }]; generate1 $g${prep:+ (after prepare $prep)}, score $s, summary $m"
done <<'RUNS'
efficient-base - efficient
generic-base - generic
scratch-scratchdpo scratch-train/training/adapter scratch
grpo-typical grpo-1gpu/adapter rewrite
grpo-scratch grpo-1gpu/adapter scratch
dpo-safe-typical dpo-safe/training/adapter rewrite
dpo-safe-scratch dpo-safe/training/adapter scratch
RUNS
} | tee -a "$out/jobs.txt"
