#!/bin/bash
# Step 3 chain: best-of-8 on the 538 training problems with 62577 -> score -> select real wins within 1%
# runtime and train a fresh LoRA (62577 recipe) on them plus the 167 -> greedy vs best-of-8 on validation.
set -euo pipefail
umask 077
cd -- "$(dirname -- "${BASH_SOURCE[0]}")"
work="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
test -s "$work/sft/runs/rewrite-ordered167-62577/snapshot.json"
test -s "$work/grpo/human-optimization-training/seeds-56067/training/manifest.json"
test -d human_rewrite_sft182_tools || { echo "human_rewrite_sft182_tools is missing from this folder" >&2; exit 1; }
bash run_bestof.sh check /dev/null || { echo "Import check failed; nothing was submitted." >&2; exit 1; }
mkdir -p logs "$work/sft/runs"
parent=$(mktemp -d "$work/sft/runs/rs-step3.XXXXXX")
train_run="$parent/train-bestof"; sft="$parent/sft"; val_run="$parent/val-bestof"
unset SBATCH_EXPORT SBATCH_GET_USER_ENV SLURM_GET_USER_ENV SBATCH_HOLD SBATCH_DEPENDENCY
export SLURM_EXPORT_ENV=ALL
submit() { local id; id=$(sbatch --parsable "$@"); echo "${id%%;*}"; }
T="--export=ALL,BESTOF_SPLIT=training"
V="--export=ALL,BESTOF_SPLIT=validation,BESTOF_ADAPTER=$sft/training/adapter"
k="--kill-on-invalid-dep=yes"
p1=$(submit $T --time=03:00:00 nyu_bestof_prepare.sbatch "$train_run")
g1=$(submit $T $k --dependency=afterok:$p1 --time=10:00:00 nyu_bestof_generate.sbatch "$train_run")
s1=$(submit $T $k --dependency=afterok:$g1 --array=0-29 nyu_bestof_score.sbatch "$train_run")
m1=$(submit $T $k --dependency=afterok:$s1 nyu_bestof_summary.sbatch "$train_run")
tr=$(submit $k --dependency=afterok:$m1 nyu_rs_train.sbatch "$train_run" "$sft")
p2=$(submit $V $k --dependency=afterok:$tr nyu_bestof_prepare.sbatch "$val_run")
g2=$(submit $V $k --dependency=afterok:$p2 nyu_bestof_generate.sbatch "$val_run")
s2=$(submit $V $k --dependency=afterok:$g2 nyu_bestof_score.sbatch "$val_run")
m2=$(submit $V $k --dependency=afterok:$s2 nyu_bestof_summary.sbatch "$val_run")
{
  printf 'Step 3 folder: %s\n' "$parent"
  printf 'Training best-of-8: prepare %s, generate %s, score %s (array 0-29), summary %s\n' "$p1" "$g1" "$s1" "$m1"
  printf 'Select + train: %s\n' "$tr"
  printf 'Validation best-of-8: prepare %s, generate %s, score %s (array 0-9), summary %s\n' "$p2" "$g2" "$s2" "$m2"
} | tee "$parent/jobs.txt"
