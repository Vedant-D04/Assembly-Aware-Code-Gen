#!/bin/bash
# Execution-profile feedback at test time (validation only).
# For each source run, up to 4 strong-correct answers per problem get a profile on the large inputs (executed
# instructions at 1/4 and full size, growth, hottest source lines from callgrind). The same model then writes one
# revised answer per profiled answer (refine.py --profile). The revised answers are scored with the usual verifier
# and then on the large inputs, so they can be compared with the source run's own best of 8.
#   profile-efficient-base   : base model, efficient prompt (source efficient-base-v2)
#   profile-statement-dpo    : statement DPO, efficient prompt (source statement-dpo-efficient)
# Usage (as vad6929): bash submit_profile_refine.sh
set -euo pipefail
cd -- "$(dirname -- "${BASH_SOURCE[0]}")"
unset SBATCH_EXPORT SBATCH_GET_USER_ENV SLURM_GET_USER_ENV SBATCH_HOLD SBATCH_DEPENDENCY
export SLURM_EXPORT_ENV=ALL
work="${SCRATCH:?}/assembly-aware"
exp="$work/sft/runs/expert-iter.UMQOh4"
seeds="$work/grpo/human-optimization-training/seeds-typical"
val_out="$work/scaletest/v1"
grep -q -- '"--profile"' bestof_tools/refine.py && grep -q '"profile"' scaletest_tools/scaletest.py
mkdir -p logs
k=--kill-on-invalid-dep=yes
sub() { local id; id=$(sbatch --parsable "$@"); [[ -n "$id" ]] || exit 1; echo "${id%%;*}"; }
summaries=(); new=()
for spec in "profile-efficient-base efficient-base-v2 none" \
            "profile-statement-dpo statement-dpo-efficient $exp/scratch-train/training/adapter"; do
  set -- $spec; name=$1; source="$exp/$2"; adapter=$3
  test -r "$source/bestof_summary.json" || { echo "missing $source" >&2; exit 1; }
  test ! -e "$exp/$name" || { echo "$exp/$name already exists" >&2; exit 1; }
  export SCALETEST_EXTRA="--per-problem 4"
  p=$(sub nyu_scaletest_cpu.sbatch profile "$val_out" "$source")
  unset SCALETEST_EXTRA
  T="--export=ALL,BESTOF_SPLIT=validation,BESTOF_ADAPTER=$adapter,BESTOF_SEEDS=$seeds"
  a=$(sub $T $k --dependency=afterok:$p nyu_refine_prepare.sbatch "$exp/$name" "$source" \
      --profile "$val_out/profile-$(basename "$source")")
  b=$(sub $T $k --dependency=afterok:$a --time=02:00:00 nyu_refine_generate.sbatch "$exp/$name")
  c=$(sub $T $k --dependency=afterok:$b --array=0-29 nyu_refine_score.sbatch "$exp/$name")
  d=$(sub $T $k --dependency=afterany:$c nyu_refine_summary.sbatch "$exp/$name")
  echo "$name: profile $p prepare $a generate $b score $c summary $d"
  summaries+=("$d"); new+=("$exp/$name")
done
dep=$(IFS=:; echo "${summaries[*]}")
r=$(sub $k --dependency=afterok:$dep --time=04:00:00 nyu_scaletest_cpu.sbatch rescore "$val_out" "${new[@]}")
echo "profile refine ($(id -un), $(date -Is)): rescore $r" | tee -a "$val_out/jobs.txt"
