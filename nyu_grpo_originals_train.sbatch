#!/bin/bash
#SBATCH --job-name=grpo-originals64
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=c12m85-a100-1
#SBATCH --gres=gpu:a100:1
#SBATCH --cpus-per-task=4
#SBATCH --mem=32G
#SBATCH --time=02:00:00
#SBATCH --output=logs/grpo-originals64-%j.out
set -euo pipefail
ROOT=/home/vad6929/projects/Assembly-Aware-Code-Gen
cd "$ROOT"
export SLURM_EXPORT_ENV=ALL
suite=/scratch/vad6929/assembly-aware/grpo/original-examples-v2/manifest.json
run="/scratch/vad6929/assembly-aware/grpo/runs/originals64-$SLURM_JOB_ID-r${SLURM_RESTART_COUNT:-0}"
[[ -f "$suite" ]] || { echo 'Complete the original-example CPU audit first'; exit 1; }
mkdir -p "$run/ipc"
read -r worker_cpu trainer_cpus < <(python3 -c 'import os; c=sorted(os.sched_getaffinity(0)); assert len(c)>=2; print(c[0], ",".join(map(str,c[1:])))')
worker_pid=""
cleanup() {
    if [[ -n "$worker_pid" ]]; then
        touch "$run/ipc/STOP"
        kill "$worker_pid" 2>/dev/null || true
        wait "$worker_pid" 2>/dev/null || true
        cat "$run/worker.log"
    fi
}
trap cleanup EXIT
taskset -c "$worker_cpu" python3 -u grpo_tools/grpo_reward_worker.py \
    --dataset-root grpo_inputs --example-suite "$suite" --ipc "$run/ipc" --count 16 > "$run/worker.log" 2>&1 &
worker_pid=$!
for ((attempt=0; attempt<600; attempt++)); do
    [[ -f "$run/ipc/ready.json" ]] && break
    kill -0 "$worker_pid" 2>/dev/null || { cat "$run/worker.log"; exit 1; }
    sleep 1
done
[[ -f "$run/ipc/ready.json" ]] || { echo 'Worker startup timed out'; exit 1; }
taskset -c "$trainer_cpus" bash nyu_grpo_run.sh --gpu python -u grpo_tools/grpo_train_smoke.py \
    --dataset-root "$ROOT/grpo_inputs" --example-suite "$suite" --ipc "$run/ipc" \
    --output "$run/training" --max-steps 64 --save-steps 16 --shuffle
echo "Fresh-base training complete: $run/training/adapter"
echo 'Evaluate with all-original-example checks; do not use the legacy first-example evaluator.'
