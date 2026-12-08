#!/bin/bash
#SBATCH --job-name=rewrite-grpo182-train
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=c12m85-a100-1
#SBATCH --gres=gpu:a100:1
#SBATCH --nodes=1
#SBATCH --ntasks=1
#SBATCH --cpus-per-task=4
#SBATCH --mem=60G
#SBATCH --time=16:00:00
#SBATCH --no-requeue
#SBATCH --output=logs/rewrite-grpo182-train-%j.out
set -euo pipefail
umask 077
cd "$SLURM_SUBMIT_DIR"
work="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
run="${1:?Pass the GRPO run directory}"
tools="$PWD/rewrite_grpo182_tools"
parent="$work/sft/runs/rewrite-ordered167-62577/training/adapter"
manifest="$run/seeds/manifest.json"
test -s "$manifest"
mkdir "$run/ipc"
export PYTHONPATH="$PWD/human_rewrite_sft182_tools:$PWD"
export SINGULARITYENV_PYTHONPATH="$PYTHONPATH"
export SINGULARITYENV_PYTORCH_CUDA_ALLOC_CONF=expandable_segments:True
common=(--dataset-root "$PWD/grpo_inputs" --example-suite "$work/grpo/original-examples-v2/manifest.json"
        --ipc "$run/ipc" --optimization-seeds "$manifest" --competitive-runtime --calibrated-optimization)
read -r worker_cpu trainer_cpus < <(python3 -c 'import os; c=sorted(os.sched_getaffinity(0)); assert len(c)>=2; print(c[0], ",".join(map(str, c[1:])))')
taskset -c "$worker_cpu" python3 -u "$tools/grpo_reward_worker.py" "${common[@]}" --count 0 \
  > "$run/worker.log" 2>&1 &
worker=$!
stop_worker() {
  kill "$worker" 2>/dev/null || true
  wait "$worker" 2>/dev/null || true
  tail -n 12 "$run/worker.log" || true
}
trap stop_worker EXIT
for ((attempt=0; attempt<3600; attempt++)); do
  [[ ! -s "$run/ipc/ready.json" ]] || break
  kill -0 "$worker" 2>/dev/null || { echo 'Reward worker exited'; exit 1; }
  sleep 1
done
test -s "$run/ipc/ready.json"
echo "GRPO training artifacts: $run"
taskset -c "$trainer_cpus" bash nyu_grpo_run.sh --gpu python -u "$tools/grpo_train_smoke.py" \
  "${common[@]}" --output "$run/training" --training-count 0 --epochs 1 --save-steps 25 \
  --model Qwen/Qwen2.5-Coder-14B-Instruct --revision aedcc2d42b622764e023cf882b6652e646b95671 \
  --init-adapter "$parent" --learning-rate 1e-4 --warmup-ratio 0.05 --offload-generation-cache \
  --max-prompt-tokens 4096 --max-completion-length 1536
