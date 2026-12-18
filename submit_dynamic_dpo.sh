#!/bin/bash
# DPO labelled by executed work (instructions on large inputs), end to end:
#   1 prepare (here)  large-input generator prompts for the training problems of train-bestof
#   2 generate (GPU)  GPT-OSS-120B writes the generators
#   3 build (CPU)     keep inputs on which >=3 accepted humans agree
#   4 pool (CPU)      measure every strong-correct program in the DPO pool (best-of, refine rounds, humans)
#                     against the seed on those inputs (valgrind instruction counts)
#   5 train (GPU x2)  dyn-safe      : correctness-DPO recipe (beta 0.5, lr 5e-6, 1 epoch; direction 1, correctness 2)
#                     dyn-statement : statement-DPO recipe (scratch prompt, unchanged 1, lr 1e-5, 1 epoch)
#                     both with --dynamic-pool (chosen = >=2% fewer executed instructions than the seed) and
#                     --static-only-pairs 1 (reject a static win that does as much work as the seed)
#   6 test            each adapter on the 100 validation problems with the efficient and the plain prompt
#   7 rescore         those four runs on the validation large tests (scaletest/v1), then a summary
# Validation only; the evaluation split is not touched. Usage (as vad6929): bash submit_dynamic_dpo.sh
set -euo pipefail
cd -- "$(dirname -- "${BASH_SOURCE[0]}")"
unset SBATCH_EXPORT SBATCH_GET_USER_ENV SLURM_GET_USER_ENV SBATCH_HOLD SBATCH_DEPENDENCY
export SLURM_EXPORT_ENV=ALL
work="${SCRATCH:?}/assembly-aware"
exp="$work/sft/runs/expert-iter.UMQOh4"
seeds="$work/grpo/human-optimization-training/seeds-typical"
train_out="$work/scaletest/train-v1"
val_out="$work/scaletest/v1"
for x in "$exp/train-bestof/scores" "$exp/humans" "$exp/refine1" "$exp/refine2" dpo_humans difftest_humans grpo_inputs \
         "$val_out/build_summary.json" "$seeds"; do
  test -e "$x" || { echo "missing $x" >&2; exit 1; }
done
grep -q -- "--dynamic-pool" bestof_tools/dpo.py && grep -q '"pool"' scaletest_tools/scaletest.py
for d in dyn-safe dyn-statement; do test ! -e "$exp/$d" || { echo "$exp/$d already exists" >&2; exit 1; }; done
mkdir -p logs "$train_out"
k=--kill-on-invalid-dep=yes
sub() { local id; id=$(sbatch --parsable "$@"); [[ -n "$id" ]] || exit 1; echo "${id%%;*}"; }
export PYTHONPATH="$PWD/difftest_tools:$PWD"
[[ -n "${GEN_JOB:-}" ]] || python3 scaletest_tools/scaletest.py prepare --out "$train_out" --dataset-root "$PWD/grpo_inputs" \
  --runs "$exp/train-bestof"
g=${GEN_JOB:-$(sub nyu_scaletest_generate.sbatch "$train_out")}
b=$(sub $k --dependency=afterok:$g nyu_scaletest_cpu.sbatch build "$train_out")
extra="--refine-dirs $exp/refine1 $exp/refine2 --humans-dir $exp/humans --min-humans $PWD/dpo_humans --diff-humans $PWD/difftest_humans"
export SCALETEST_EXTRA="$extra"   # carried to the pool job by SLURM_EXPORT_ENV=ALL
p=$(sub $k --dependency=afterok:$b --time=08:00:00 nyu_scaletest_cpu.sbatch pool "$train_out" "$exp/train-bestof")
unset SCALETEST_EXTRA
common=(--humans-dir "$exp/humans" --refine-dirs "$exp/refine1" "$exp/refine2" --dynamic-pool "$train_out"
        --static-only-pairs 1 --epochs 1)
mkdir -p "$exp/dyn-safe" "$exp/dyn-statement"
t1=$(sub $k --dependency=afterok:$p nyu_dpo_train.sbatch "$exp/train-bestof" "$exp/dyn-safe" none \
     "${common[@]}" --direction-pairs 1 --correctness-pairs 2 --unchanged-pairs 0 --beta 0.5 --learning-rate 5e-6)
t2=$(sub $k --dependency=afterok:$p nyu_dpo_train.sbatch "$exp/train-bestof" "$exp/dyn-statement" none \
     "${common[@]}" --prompt-mode scratch --unchanged-pairs 1 --learning-rate 1e-5)
summaries=()
chain() {  # folder adapter prompt after_job
  local V="--export=ALL,BESTOF_SPLIT=validation,BESTOF_ADAPTER=$2,BESTOF_SEEDS=$seeds,BESTOF_PROMPT=$3" a b c d
  a=$(sub $V $k --dependency=afterok:$4 nyu_bestof_prepare.sbatch "$exp/$1")
  b=$(sub $V $k --dependency=afterok:$a --time=02:00:00 nyu_bestof_generate.sbatch "$exp/$1")
  c=$(sub $V $k --dependency=afterok:$b --time=01:30:00 nyu_bestof_score.sbatch "$exp/$1")
  d=$(sub $V $k --dependency=afterany:$c nyu_bestof_summary.sbatch "$exp/$1")
  echo "  test $1: prepare $a generate $b score $c summary $d" >&2
  summaries+=("$d")
}
chain dyn-safe-efficient "$exp/dyn-safe/training/adapter" efficient "$t1"
chain dyn-safe-scratch "$exp/dyn-safe/training/adapter" scratch "$t1"
chain dyn-statement-efficient "$exp/dyn-statement/training/adapter" efficient "$t2"
chain dyn-statement-scratch "$exp/dyn-statement/training/adapter" scratch "$t2"
dep=$(IFS=:; echo "${summaries[*]}")
new=("$exp/dyn-safe-efficient" "$exp/dyn-safe-scratch" "$exp/dyn-statement-efficient" "$exp/dyn-statement-scratch")
all=()
for r in scratch-base dpo-scratch val-typical-base dpo-typical statement-dpo-efficient dpo-safe-efficient \
         dpo-safe-scratch-v2 efficient-base-v2; do all+=("$exp/$r"); done
r=$(sub $k --dependency=afterok:$dep --time=04:00:00 nyu_scaletest_cpu.sbatch rescore "$val_out" "${new[@]}")
z=$(sub $k --dependency=afterany:$r --cpus-per-task=1 --time=00:20:00 nyu_scaletest_cpu.sbatch summary "$val_out" \
    "${all[@]}" "${new[@]}")
echo "dynamic DPO ($(id -un), $(date -Is)): generate $g build $b pool $p; train dyn-safe $t1 dyn-statement $t2; rescore $r summary $z" \
  | tee -a "$train_out/jobs.txt"
