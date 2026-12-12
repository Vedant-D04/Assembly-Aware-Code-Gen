#!/bin/bash
#SBATCH --job-name=pair-train
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=c24m170-a100-2
#SBATCH --gres=gpu:a100:2
#SBATCH --nodes=1
#SBATCH --ntasks=1
#SBATCH --cpus-per-task=8
#SBATCH --mem=120G
#SBATCH --time=05:00:00
#SBATCH --output=logs/pair-train-%j.out
# Expert-iteration training on one 2-GPU node: DPO on GPU 0 and one GRPO-style RL update on GPU 1, both from the
# same parent and the same harvest. Usage: sbatch nyu_pair_train.sbatch EXPERT_DIR PARENT_ADAPTER(or none)
set -euo pipefail
umask 077
cd "$SLURM_SUBMIT_DIR"
out="${1:?Pass the expert-iteration folder}"; parent="${2:?Pass the parent adapter or none}"
nvidia-smi --query-gpu=index,name,memory.total --format=csv
IFS=, read -r g0 g1 <<< "${CUDA_VISIBLE_DEVICES:?Slurm did not set GPU visibility}"
[[ -n "$g0" && -n "$g1" ]] || { echo "Need two GPUs, got $CUDA_VISIBLE_DEVICES" >&2; exit 1; }
refine=()
for r in "$out"/refine*/; do [[ -s "$r/refine_summary.json" ]] && refine+=("${r%/}"); done
echo "DPO on GPU $g0 (refine rounds: ${refine[*]:-none}); GRPO on GPU $g1"
CUDA_VISIBLE_DEVICES=$g0 SLURM_CPUS_PER_TASK=4 bash run_dpo.sh train --bestof-run "$out/train-bestof" --out "$out" \
  --parent-adapter "$parent" ${refine[@]+--refine-dirs "${refine[@]}"} --unchanged-pairs 1 --epochs 1 \
  --learning-rate 1e-5 > "logs/pair-train-$SLURM_JOB_ID-dpo.out" 2>&1 &
dpo=$!
(
  export SINGULARITYENV_PYTHONPATH="$PWD/human_rewrite_sft182_tools:$PWD/bestof_tools/vendor:$PWD"
  export SINGULARITYENV_HF_HUB_OFFLINE=1
  CUDA_VISIBLE_DEVICES=$g1 SLURM_CPUS_PER_TASK=4 bash nyu_grpo_run.sh --gpu python -u "$PWD/bestof_tools/grpo_step.py" \
    --bestof-run "$out/train-bestof" --humans-dir "$out/humans" --parent-adapter "$parent" --out "$out/grpo" \
    --learning-rate 1e-5
) > "logs/pair-train-$SLURM_JOB_ID-grpo.out" 2>&1 &
rl=$!
status=0
wait $dpo || { echo "DPO failed; see logs/pair-train-$SLURM_JOB_ID-dpo.out" >&2; status=1; }
wait $rl || { echo "GRPO failed; see logs/pair-train-$SLURM_JOB_ID-grpo.out" >&2; status=1; }
tail -5 "logs/pair-train-$SLURM_JOB_ID-dpo.out" "logs/pair-train-$SLURM_JOB_ID-grpo.out"
exit $status
