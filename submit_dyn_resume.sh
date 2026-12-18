#!/bin/bash
# Resume after the dyn-*-efficient generate jobs (83376, 83384) were cancelled before starting.
# Their prepare finished, so only generate -> score -> summary run again; then the big-input rescore of all four
# dynamic-DPO test runs on scaletest/v1 and a summary over every run. Usage (as vad6929): bash submit_dyn_resume.sh
set -euo pipefail
cd -- "$(dirname -- "${BASH_SOURCE[0]}")"
unset SBATCH_EXPORT SBATCH_GET_USER_ENV SLURM_GET_USER_ENV SBATCH_HOLD SBATCH_DEPENDENCY
export SLURM_EXPORT_ENV=ALL
work="${SCRATCH:?}/assembly-aware"
exp="$work/sft/runs/expert-iter.UMQOh4"
seeds="$work/grpo/human-optimization-training/seeds-typical"
val_out="$work/scaletest/v1"
mkdir -p logs
k=--kill-on-invalid-dep=yes
sub() { local id; id=$(sbatch --parsable "$@"); [[ -n "$id" ]] || exit 1; echo "${id%%;*}"; }
summaries=()
for pair in "dyn-safe-efficient dyn-safe" "dyn-statement-efficient dyn-statement"; do
  set -- $pair; run=$1; adapter="$exp/$2/training/adapter"
  test -r "$exp/$run/prepared.json" && test -r "$adapter/adapter_model.safetensors"
  test ! -e "$exp/$run/bestof_summary.json" || { echo "$run already has a summary" >&2; exit 1; }
  V="--export=ALL,BESTOF_SPLIT=validation,BESTOF_ADAPTER=$adapter,BESTOF_SEEDS=$seeds,BESTOF_PROMPT=efficient"
  g=$(sub $V --time=02:00:00 nyu_bestof_generate.sbatch "$exp/$run")
  s=$(sub $V $k --dependency=afterok:$g --time=01:30:00 nyu_bestof_score.sbatch "$exp/$run")
  m=$(sub $V $k --dependency=afterany:$s nyu_bestof_summary.sbatch "$exp/$run")
  echo "$run: generate $g score $s summary $m"
  summaries+=("$m")
done
dep=$(IFS=:; echo "${summaries[*]}")
new=("$exp/dyn-safe-efficient" "$exp/dyn-safe-scratch" "$exp/dyn-statement-efficient" "$exp/dyn-statement-scratch")
all=()
for r in scratch-base dpo-scratch val-typical-base dpo-typical statement-dpo-efficient dpo-safe-efficient \
         dpo-safe-scratch-v2 efficient-base-v2; do all+=("$exp/$r"); done
r=$(sub $k --dependency=afterok:$dep --time=04:00:00 nyu_scaletest_cpu.sbatch rescore "$val_out" "${new[@]}")
z=$(sub $k --dependency=afterany:$r --cpus-per-task=1 --time=00:20:00 nyu_scaletest_cpu.sbatch summary "$val_out" \
    "${all[@]}" "${new[@]}")
echo "dyn resume ($(id -un), $(date -Is)): rescore $r summary $z" | tee -a "$val_out/jobs.txt"
