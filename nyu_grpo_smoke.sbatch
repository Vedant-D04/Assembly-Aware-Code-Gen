#!/bin/bash
#SBATCH --job-name=grpo-one-step
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=c12m85-a100-1
#SBATCH --gres=gpu:a100:1
#SBATCH --cpus-per-task=4
#SBATCH --mem=32G
#SBATCH --time=01:00:00
#SBATCH --output=logs/grpo-one-step-%j.out

set -euo pipefail
cd "$SLURM_SUBMIT_DIR"
scratch=${SCRATCH:-/scratch/$(id -un)}
run="$scratch/assembly-aware/grpo/runs/smoke-$SLURM_JOB_ID"
mkdir -p "$run/ipc"
echo "Job: $SLURM_JOB_ID; host: $(hostname); run: $run"
nvidia-smi

# The small host worker owns compilation and execution. It never imports Torch.
# Pin it separately from the GPU model process to reduce CPU contention.
read -r worker_cpu trainer_cpus < <(python3 -c 'import os; c=sorted(os.sched_getaffinity(0)); assert len(c)>=2; print(c[0], ",".join(map(str,c[1:])))')
taskset -c "$worker_cpu" python3 -u grpo_tools/grpo_reward_worker.py \
    --dataset-root "$PWD/grpo_inputs" --ipc "$run/ipc" > "$run/worker.log" 2>&1 &
worker_pid=$!
cleanup() {
    touch "$run/ipc/STOP"
    kill "$worker_pid" 2>/dev/null || true
    wait "$worker_pid" 2>/dev/null || true
}
trap cleanup EXIT
for ((attempt=0; attempt<600; attempt++)); do
    if [[ -f "$run/ipc/ready.json" ]]; then break; fi
    if ! kill -0 "$worker_pid" 2>/dev/null; then cat "$run/worker.log"; exit 1; fi
    sleep 1
done
[[ -f "$run/ipc/ready.json" ]] || { cat "$run/worker.log"; echo "Worker startup timed out"; exit 1; }
taskset -c "$trainer_cpus" bash nyu_grpo_run.sh --gpu python -u grpo_tools/grpo_train_smoke.py \
    --dataset-root "$PWD/grpo_inputs" --ipc "$run/ipc" --output "$run/training"
cat "$run/worker.log"
