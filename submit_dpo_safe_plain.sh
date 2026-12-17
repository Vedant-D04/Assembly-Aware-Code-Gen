#!/bin/bash
# Control for dpo-safe-efficient: the retrained correctness-DPO adapter (83119, under vad6929) with the plain
# statement prompt, so the efficient-prompt effect is measured on the same adapter.
# Same validation problems, seeds, engine and scoring as dpo-safe-scratch. Usage (as vad6929): bash submit_dpo_safe_plain.sh
set -euo pipefail
cd -- "$(dirname -- "${BASH_SOURCE[0]}")"
unset SBATCH_EXPORT SBATCH_GET_USER_ENV SLURM_GET_USER_ENV SBATCH_HOLD SBATCH_DEPENDENCY
export SLURM_EXPORT_ENV=ALL
work="${SCRATCH:?}/assembly-aware"
out="$work/sft/runs/expert-iter.UMQOh4"
seeds="$work/grpo/human-optimization-training/seeds-typical"
adapter="$out/dpo-safe/training/adapter"
name=dpo-safe-scratch-v2
test -d "$seeds" && test -w "$out" && test -r "$adapter/adapter_model.safetensors"
test ! -e "$out/$name" || { echo "$out/$name already exists; not resubmitting" >&2; exit 1; }
mkdir -p logs
k=--kill-on-invalid-dep=yes
sub() { local id; id=$(sbatch --parsable "$@"); [[ -n "$id" ]] || exit 1; echo "${id%%;*}"; }
V="--export=ALL,BESTOF_SPLIT=validation,BESTOF_ADAPTER=$adapter,BESTOF_SEEDS=$seeds,BESTOF_PROMPT=scratch"
p=$(sub $V nyu_bestof_prepare.sbatch "$out/$name")
g=$(sub $V $k --dependency=afterok:$p --time=02:00:00 nyu_bestof_generate.sbatch "$out/$name")
s=$(sub $V $k --dependency=afterok:$g --time=01:30:00 nyu_bestof_score.sbatch "$out/$name")
m=$(sub $V $k --dependency=afterany:$s nyu_bestof_summary.sbatch "$out/$name")
echo "$name ($(id -un), $(date -Is)): prepare $p, generate $g, score $s, summary $m" | tee -a "$out/jobs.txt"
