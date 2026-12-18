#!/bin/bash
# Add three runs to scale test v1 (generators and large tests already built; build is not rerun):
#   efficient-base-v2   : base model + EFFICIENT_PROMPT, rerun under this account (the original is in the teammate's scratch)
#   dpo-safe-efficient  : retrained correctness DPO + EFFICIENT_PROMPT (already scored)
#   dpo-safe-scratch-v2 : retrained correctness DPO + plain prompt (already scored)
# Then rescore those runs on the large tests and rewrite the summary over all runs.
# Usage (as vad6929): bash submit_scaletest_more.sh   (or EFF_JOB=<summary id> bash submit_scaletest_more.sh)
# Rescore uses the sbatch defaults (16 CPUs, 16G): n2c48m24 rejected 24G.
set -euo pipefail
cd -- "$(dirname -- "${BASH_SOURCE[0]}")"
unset SBATCH_EXPORT SBATCH_GET_USER_ENV SLURM_GET_USER_ENV SBATCH_HOLD SBATCH_DEPENDENCY
export SLURM_EXPORT_ENV=ALL
work="${SCRATCH:?}/assembly-aware"
exp="$work/sft/runs/expert-iter.UMQOh4"
seeds="$work/grpo/human-optimization-training/seeds-typical"
out="$work/scaletest/v1"
test -r "$out/build_summary.json" && test -d "$seeds"
for r in dpo-safe-efficient dpo-safe-scratch-v2; do test -d "$exp/$r/scores" || { echo "missing scores for $r" >&2; exit 1; }; done
# EFF_JOB=<summary job id> reuses an efficient-base-v2 chain that is already queued (skips resubmitting it).
[[ -n "${EFF_JOB:-}" ]] || test ! -e "$exp/efficient-base-v2" || { echo "$exp/efficient-base-v2 already exists" >&2; exit 1; }
mkdir -p logs
k=--kill-on-invalid-dep=yes
sub() { local id; id=$(sbatch --parsable "$@"); [[ -n "$id" ]] || exit 1; echo "${id%%;*}"; }
V="--export=ALL,BESTOF_SPLIT=validation,BESTOF_ADAPTER=none,BESTOF_SEEDS=$seeds,BESTOF_PROMPT=efficient"
if [[ -n "${EFF_JOB:-}" ]]; then p=-; g=-; s=-; m=$EFF_JOB; else
p=$(sub $V nyu_bestof_prepare.sbatch "$exp/efficient-base-v2")
g=$(sub $V $k --dependency=afterok:$p --time=02:00:00 nyu_bestof_generate.sbatch "$exp/efficient-base-v2")
s=$(sub $V $k --dependency=afterok:$g --time=01:30:00 nyu_bestof_score.sbatch "$exp/efficient-base-v2")
m=$(sub $V $k --dependency=afterany:$s nyu_bestof_summary.sbatch "$exp/efficient-base-v2")
echo "efficient-base-v2: prepare $p generate $g score $s summary $m" | tee -a "$out/jobs.txt"; fi
new=("$exp/dpo-safe-efficient" "$exp/dpo-safe-scratch-v2" "$exp/efficient-base-v2")
all=()
for r in scratch-base dpo-scratch val-typical-base dpo-typical statement-dpo-efficient; do all+=("$exp/$r"); done
all+=("${new[@]}")
export PYTHONPATH="$PWD/difftest_tools:$PWD"
r=$(sub $k --dependency=afterok:$m --time=04:00:00 nyu_scaletest_cpu.sbatch rescore "$out" "${new[@]}")
z=$(sub $k --dependency=afterany:$r --cpus-per-task=1 --time=00:20:00 nyu_scaletest_cpu.sbatch summary "$out" "${all[@]}")
echo "scaletest-more ($(id -un), $(date -Is)): efficient-base-v2 prepare $p generate $g score $s summary $m; rescore $r; summary $z" \
  | tee -a "$out/jobs.txt"
