#!/bin/bash
# Step 4 chain. Usage: bash submit_dpo.sh STEP3_FOLDER   (e.g. $SCRATCH/assembly-aware/sft/runs/rs-step3.AsybIm)
#  1. humans  (CPU array 0-19): verify lowest-count + difftest humans on the 538-problem training best-of-8 seeds
#  2. ceiling (CPU array 0-4 + summary): the same check on the step 3 validation run, compared with its wins
#  3. train   (1 A100): pairs + DPO from the step 3 adapter
#  4. validation best-of-8 with the new adapter: prepare, generate, score (array 0-9), summary
set -euo pipefail
umask 077
cd -- "$(dirname -- "${BASH_SOURCE[0]}")"
work="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
step3="${1:?Pass the step 3 folder}"
train_run="$step3/train-bestof"; val_step3="$step3/val-bestof"; parent="$step3/sft2/training/adapter"
test -s "$train_run/plan.json" && test -s "$val_step3/bestof_summary.json" && test -s "$parent/adapter_model.safetensors"
bash run_bestof.sh check /dev/null >/dev/null || { echo "bestof import check failed; nothing was submitted." >&2; exit 1; }
bash run_dpo.sh check || { echo "dpo import check failed; nothing was submitted." >&2; exit 1; }
mkdir -p logs
out=$(mktemp -d "$work/sft/runs/dpo-step4.XXXXXX")
unset SBATCH_EXPORT SBATCH_GET_USER_ENV SLURM_GET_USER_ENV SBATCH_HOLD SBATCH_DEPENDENCY
export SLURM_EXPORT_ENV=ALL
submit() { local id; id=$(sbatch --parsable "$@"); echo "${id%%;*}"; }
k="--kill-on-invalid-dep=yes"
V="--export=ALL,BESTOF_SPLIT=validation,BESTOF_ADAPTER=$out/training/adapter"
h1=$(submit --array=0-19 nyu_dpo_humans.sbatch "$train_run" "$out")
h2=$(submit --array=0-4 nyu_dpo_humans.sbatch "$val_step3" "$out/val-ceiling")
c2=$(submit $k --dependency=afterok:$h2 nyu_dpo_ceiling.sbatch "$val_step3" "$out/val-ceiling")
c1=$(submit $k --dependency=afterok:$h1 nyu_dpo_ceiling.sbatch "$train_run" "$out")
tr=$(submit $k --dependency=afterok:$h1 nyu_dpo_train.sbatch "$train_run" "$out" "$parent")
p=$(submit $V $k --dependency=afterok:$tr nyu_bestof_prepare.sbatch "$out/val-bestof")
g=$(submit $V $k --dependency=afterok:$p nyu_bestof_generate.sbatch "$out/val-bestof")
s=$(submit $V $k --dependency=afterok:$g nyu_bestof_score.sbatch "$out/val-bestof")
m=$(submit $V $k --dependency=afterok:$s nyu_bestof_summary.sbatch "$out/val-bestof")
{
  printf 'Step 4 folder: %s\n' "$out"
  printf 'Training humans %s (array 0-19), ceiling %s\n' "$h1" "$c1"
  printf 'Validation humans %s (array 0-4), ceiling %s\n' "$h2" "$c2"
  printf 'Pairs + DPO train: %s\n' "$tr"
  printf 'Validation best-of-8: prepare %s, generate %s, score %s (array 0-9), summary %s\n' "$p" "$g" "$s" "$m"
} | tee "$out/jobs.txt"
