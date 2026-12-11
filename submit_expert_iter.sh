#!/bin/bash
# One expert-iteration round: sample, refine twice with compiler feedback, train on what was found, validate.
# Usage: bash submit_expert_iter.sh PARENT_ADAPTER SEEDS_FOLDER [JOB_TO_WAIT_FOR]
#   PARENT_ADAPTER  e.g. .../sft/runs/dpo-step4.H8iMaG/training/adapter, or "none" to start a fresh LoRA on the
#                   untrained model (the base model beat every trained adapter on validation, 2026-12-11)
#   SEEDS_FOLDER    holds training/ and validation/ seed manifests, e.g. .../seeds-typical
#   JOB_TO_WAIT_FOR e.g. the typical-seeds finalize job
#  1. training best-of-8 with the parent (prepare, generate 2xA100, score 0-29, summary); human checks (0-19)
#  2. refine round 1 on those answers, then round 2 on round 1's answers (2xA100 each)
#  3. DPO from the parent: chosen = cheapest real win among samples, refined answers and humans, all relabeled to
#     the single-shot prompt; rejected = raised, unchanged and incorrect answers
#  4. validation best-of-8 with the new adapter on these seeds and on the fastest-human seeds, plus the parent and
#     the untrained base model on these seeds (the before/after baselines)
set -euo pipefail
umask 077
cd -- "$(dirname -- "${BASH_SOURCE[0]}")"
work="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
parent="${1:?Pass the parent adapter folder}"; seeds="${2:?Pass the seeds folder}"; wait_for="${3:-}"
[[ "$parent" == none ]] || { test -s "$parent/adapter_model.safetensors" && test -s "$parent/../sft_metadata.json"; }
[[ -n "$wait_for" ]] || test -s "$seeds/training/manifest.json"
bash run_bestof.sh check /dev/null >/dev/null || { echo "bestof import check failed; nothing was submitted." >&2; exit 1; }
bash run_dpo.sh check >/dev/null || { echo "dpo import check failed; nothing was submitted." >&2; exit 1; }
grep -q -- "--refine-dirs" bestof_tools/dpo.py && test -s bestof_tools/refine.py
mkdir -p logs
out=$(mktemp -d "$work/sft/runs/expert-iter.XXXXXX")
unset SBATCH_EXPORT SBATCH_GET_USER_ENV SLURM_GET_USER_ENV SBATCH_HOLD SBATCH_DEPENDENCY
export SLURM_EXPORT_ENV=ALL
submit() { local id; id=$(sbatch --parsable "$@"); echo "${id%%;*}"; }
k="--kill-on-invalid-dep=yes"
dep=(); [[ -n "$wait_for" ]] && dep=($k --dependency=afterok:$wait_for)
T="--export=ALL,BESTOF_SPLIT=training,BESTOF_ADAPTER=$parent,BESTOF_SEEDS=$seeds"
p1=$(submit $T "${dep[@]}" --time=03:00:00 nyu_bestof_prepare.sbatch "$out/train-bestof")
g1=$(submit $T $k --dependency=afterok:$p1 --time=10:00:00 nyu_bestof_generate.sbatch "$out/train-bestof")
s1=$(submit $T $k --dependency=afterok:$g1 --array=0-29 nyu_bestof_score.sbatch "$out/train-bestof")
m1=$(submit $T $k --dependency=afterany:$s1 nyu_bestof_summary.sbatch "$out/train-bestof")
hu=$(submit $k --dependency=afterok:$m1 nyu_dpo_humans.sbatch "$out/train-bestof" "$out")
refine() {  # folder source after
  local a b c d
  a=$(submit $T $k --dependency=afterok:$3 nyu_refine_prepare.sbatch "$1" "$2")
  b=$(submit $T $k --dependency=afterok:$a nyu_refine_generate.sbatch "$1")
  c=$(submit $T $k --dependency=afterok:$b --array=0-29 nyu_refine_score.sbatch "$1")
  d=$(submit $T $k --dependency=afterany:$c nyu_refine_summary.sbatch "$1")
  echo "$a $b $c $d"
}
read -r r1p r1g r1s r1m < <(refine "$out/refine1" "$out/train-bestof" "$m1")
read -r r2p r2g r2s r2m < <(refine "$out/refine2" "$out/refine1" "$r1m")
tr=$(submit $k --dependency=afterok:$r2m:$hu nyu_dpo_train.sbatch "$out/train-bestof" "$out" "$parent" \
     --refine-dirs "$out/refine1" "$out/refine2" --unchanged-pairs 1 --epochs 1)
val() {  # folder adapter seeds after
  local V="--export=ALL,BESTOF_SPLIT=validation,BESTOF_ADAPTER=$2,BESTOF_SEEDS=$3" d=() a b c e
  [[ -n "$4" ]] && d=($k --dependency=afterok:$4)
  a=$(submit $V "${d[@]}" nyu_bestof_prepare.sbatch "$1")
  b=$(submit $V $k --dependency=afterok:$a nyu_bestof_generate.sbatch "$1")
  c=$(submit $V $k --dependency=afterok:$b nyu_bestof_score.sbatch "$1")
  e=$(submit $V $k --dependency=afterany:$c nyu_bestof_summary.sbatch "$1")
  echo "prepare $a, generate $b, score $c (array 0-9), summary $e"
}
fastest="$work/grpo/human-optimization-training/seeds-56067"
v1=$(val "$out/val-typical" "$out/training/adapter" "$seeds" "$tr")
v2=$(val "$out/val-fastest" "$out/training/adapter" "$fastest" "$tr")
v3="same as the base model"
[[ "$parent" == none ]] || v3=$(val "$out/val-typical-parent" "$parent" "$seeds" "$wait_for")
v4=$(val "$out/val-typical-base" none "$seeds" "$wait_for")
{
  printf 'Expert iteration folder: %s\nParent: %s\nSeeds: %s\n' "$out" "$parent" "$seeds"
  printf 'Training best-of-8: prepare %s, generate %s, score %s (array 0-29), summary %s\n' "$p1" "$g1" "$s1" "$m1"
  printf 'Human checks: %s (array 0-19)\n' "$hu"
  printf 'Refine 1: prepare %s, generate %s, score %s (array 0-29), summary %s\n' $r1p $r1g $r1s $r1m
  printf 'Refine 2: prepare %s, generate %s, score %s (array 0-29), summary %s\n' $r2p $r2g $r2s $r2m
  printf 'DPO: %s\n' "$tr"
  printf 'Validation, new adapter, typical seeds: %s\n' "$v1"
  printf 'Validation, new adapter, fastest seeds: %s\n' "$v2"
  printf 'Validation, parent, typical seeds: %s\n' "$v3"
  printf 'Validation, base model, typical seeds: %s\n' "$v4"
} | tee "$out/jobs.txt"
