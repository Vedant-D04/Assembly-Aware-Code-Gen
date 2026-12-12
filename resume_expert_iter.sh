#!/bin/bash
# Re-queue an expert-iteration run from refine round 2 onward (after a held job that NYU will not let us release),
# plus the from-scratch tests and the from-scratch DPO training.
# Usage: bash resume_expert_iter.sh EXPERT_DIR SEEDS OLD_JOB_IDS(comma list, cancelled first)
set -euo pipefail
umask 077
cd -- "$(dirname -- "${BASH_SOURCE[0]}")"
work="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
out="${1:?}"; seeds="${2:?}"; old="${3:-}"
test -s "$out/refine1/refine_summary.json" || { echo "refine round 1 has no summary yet" >&2; exit 1; }
test ! -e "$out/refine2" && test ! -e "$out/training" && test ! -e "$out/grpo" || { echo "later stages already exist" >&2; exit 1; }
grep -q -- "--prompt-mode" bestof_tools/dpo.py && grep -q BESTOF_PROMPT bestof_tools/bestof.py
[[ -z "$old" ]] || scancel ${old//,/ }
unset SBATCH_EXPORT SBATCH_GET_USER_ENV SLURM_GET_USER_ENV SBATCH_HOLD SBATCH_DEPENDENCY
export SLURM_EXPORT_ENV=ALL
submit() { local id; id=$(sbatch --parsable "$@"); [[ -n "$id" ]] || exit 1; echo "${id%%;*}"; }
k="--kill-on-invalid-dep=yes"
T="--export=ALL,BESTOF_SPLIT=training,BESTOF_ADAPTER=none,BESTOF_SEEDS=$seeds"
a=$(submit $T nyu_refine_prepare.sbatch "$out/refine2" "$out/refine1")
b=$(submit $T $k --dependency=afterok:$a nyu_refine_generate.sbatch "$out/refine2")
c=$(submit $T $k --dependency=afterok:$b --array=0-29 nyu_refine_score.sbatch "$out/refine2")
d=$(submit $T $k --dependency=afterany:$c nyu_refine_summary.sbatch "$out/refine2")
pt=$(submit $k --dependency=afterok:$d nyu_pair_train.sbatch "$out" none)
mkdir -p "$out/scratch-train"
st=$(submit $k --dependency=afterok:$d nyu_dpo_train.sbatch "$out/train-bestof" "$out/scratch-train" none \
     --humans-dir "$out/humans" --refine-dirs "$out/refine1" "$out/refine2" --unchanged-pairs 1 --epochs 1 \
     --learning-rate 1e-5 --prompt-mode scratch)
val() {  # folder adapter seeds after prompt
  local V="--export=ALL,BESTOF_SPLIT=validation,BESTOF_ADAPTER=$2,BESTOF_SEEDS=$3,BESTOF_PROMPT=$5" dd=() p g s m
  [[ -n "$4" ]] && dd=($k --dependency=afterok:$4)
  p=$(submit $V "${dd[@]}" nyu_bestof_prepare.sbatch "$1")
  g=$(submit $V $k --dependency=afterok:$p nyu_bestof_generate.sbatch "$1")
  s=$(submit $V $k --dependency=afterok:$g nyu_bestof_score.sbatch "$1")
  m=$(submit $V $k --dependency=afterany:$s nyu_bestof_summary.sbatch "$1")
  echo "prepare $p, generate $g, score $s (array 0-9), summary $m"
}
fastest="$work/grpo/human-optimization-training/seeds-56067"
{
  printf 'Refine 2: prepare %s, generate %s, score %s (array 0-29), summary %s\n' "$a" "$b" "$c" "$d"
  printf 'Pair training (DPO + GRPO, 2xA100): %s\n' "$pt"
  printf 'From-scratch DPO training (1xA100): %s\n' "$st"
  printf 'Rewrite test, DPO, typical: %s\n' "$(val "$out/val-typical" "$out/training/adapter" "$seeds" "$pt" rewrite)"
  printf 'Rewrite test, DPO, fastest: %s\n' "$(val "$out/val-fastest" "$out/training/adapter" "$fastest" "$pt" rewrite)"
  printf 'Rewrite test, GRPO, typical: %s\n' "$(val "$out/val-typical-grpo" "$out/grpo/adapter" "$seeds" "$pt" rewrite)"
  printf 'Rewrite test, GRPO, fastest: %s\n' "$(val "$out/val-fastest-grpo" "$out/grpo/adapter" "$fastest" "$pt" rewrite)"
  printf 'From-scratch test, base: %s\n' "$(val "$out/scratch-base" none "$seeds" "" scratch)"
  printf 'From-scratch test, DPO: %s\n' "$(val "$out/scratch-dpo" "$out/training/adapter" "$seeds" "$pt" scratch)"
  printf 'From-scratch test, GRPO: %s\n' "$(val "$out/scratch-grpo" "$out/grpo/adapter" "$seeds" "$pt" scratch)"
  printf 'From-scratch test, from-scratch DPO: %s\n' "$(val "$out/scratch-scratchdpo" "$out/scratch-train/training/adapter" "$seeds" "$st" scratch)"
} | tee -a "$out/jobs.txt"
