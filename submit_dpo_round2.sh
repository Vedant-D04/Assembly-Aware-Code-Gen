#!/bin/bash
# Step 4b: on-policy DPO round 2. Usage: bash submit_dpo_round2.sh DPO_ROUND1_FOLDER  (e.g. .../sft/runs/dpo-step4.H8iMaG)
#  1. best-of-8 with the round 1 DPO adapter on the training problems (prepare, generate 2xA100, score 0-29, summary)
#  2. pairs from those samples (reusing round 1's human checks, same seeds), now also rejecting correct answers that
#     leave the count unchanged or copy the seed; continue the round 1 adapter for 1 epoch
#  3. validation best-of-8 with the round 2 adapter
set -euo pipefail
umask 077
cd -- "$(dirname -- "${BASH_SOURCE[0]}")"
work="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
round1="${1:?Pass the round 1 DPO folder}"
parent="$round1/training/adapter"; humans="$round1/humans"
test -s "$parent/adapter_model.safetensors" && test -s "$round1/training/sft_metadata.json" && test -d "$humans"
bash run_bestof.sh check /dev/null >/dev/null || { echo "bestof import check failed; nothing was submitted." >&2; exit 1; }
bash run_dpo.sh check || { echo "dpo import check failed; nothing was submitted." >&2; exit 1; }
grep -q -- "--unchanged-pairs" bestof_tools/dpo.py || { echo "bestof_tools/dpo.py is the round 1 version" >&2; exit 1; }
mkdir -p logs
out=$(mktemp -d "$work/sft/runs/dpo-round2.XXXXXX")
unset SBATCH_EXPORT SBATCH_GET_USER_ENV SLURM_GET_USER_ENV SBATCH_HOLD SBATCH_DEPENDENCY
export SLURM_EXPORT_ENV=ALL
submit() { local id; id=$(sbatch --parsable "$@"); echo "${id%%;*}"; }
k="--kill-on-invalid-dep=yes"
T="--export=ALL,BESTOF_SPLIT=training,BESTOF_ADAPTER=$parent"
V="--export=ALL,BESTOF_SPLIT=validation,BESTOF_ADAPTER=$out/training/adapter"
p1=$(submit $T --time=03:00:00 nyu_bestof_prepare.sbatch "$out/train-bestof")
g1=$(submit $T $k --dependency=afterok:$p1 --time=10:00:00 nyu_bestof_generate.sbatch "$out/train-bestof")
s1=$(submit $T $k --dependency=afterok:$g1 --array=0-29 nyu_bestof_score.sbatch "$out/train-bestof")
m1=$(submit $T $k --dependency=afterany:$s1 nyu_bestof_summary.sbatch "$out/train-bestof")
tr=$(submit $k --dependency=afterok:$m1 nyu_dpo_train.sbatch "$out/train-bestof" "$out" "$parent" \
     --humans-dir "$humans" --unchanged-pairs 1 --epochs 1)
p2=$(submit $V $k --dependency=afterok:$tr nyu_bestof_prepare.sbatch "$out/val-bestof")
g2=$(submit $V $k --dependency=afterok:$p2 nyu_bestof_generate.sbatch "$out/val-bestof")
s2=$(submit $V $k --dependency=afterok:$g2 nyu_bestof_score.sbatch "$out/val-bestof")
m2=$(submit $V $k --dependency=afterany:$s2 nyu_bestof_summary.sbatch "$out/val-bestof")
{
  printf 'Round 2 folder: %s\n' "$out"
  printf 'Training best-of-8 (round 1 adapter): prepare %s, generate %s, score %s (array 0-29), summary %s\n' "$p1" "$g1" "$s1" "$m1"
  printf 'Pairs + DPO round 2: %s\n' "$tr"
  printf 'Validation best-of-8: prepare %s, generate %s, score %s (array 0-9), summary %s\n' "$p2" "$g2" "$s2" "$m2"
} | tee "$out/jobs.txt"
