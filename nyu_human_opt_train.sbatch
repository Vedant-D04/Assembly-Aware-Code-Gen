#!/bin/bash
#SBATCH --job-name=qwen14b-human-opt
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=c12m85-a100-1
#SBATCH --gres=gpu:a100:1
#SBATCH --cpus-per-task=4
#SBATCH --mem=60G
#SBATCH --time=16:00:00
#SBATCH --no-requeue
#SBATCH --output=logs/qwen14b-human-opt-%j.out
set -euo pipefail
cd "$SLURM_SUBMIT_DIR"
scratch="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
export TMPDIR="$scratch/grpo/tmp"
mkdir -p "$TMPDIR"
tools="$PWD/human_opt_train_tools"
parent="$scratch/grpo/human-optimization-training"
seeds="$parent/seeds-${1:?Supply CPU seed-ranking job ID}"
run="$parent/run-$SLURM_JOB_ID"
common=(--dataset-root "$PWD/grpo_inputs" --example-suite "$scratch/grpo/original-examples-v2/manifest.json")
reward=(--competitive-runtime --assembly-alpha 0.5 --optimization-seeds "$seeds/training/manifest.json")
model=(--model Qwen/Qwen2.5-Coder-14B-Instruct --revision aedcc2d42b622764e023cf882b6652e646b95671)
[[ -s "$seeds/training/manifest.json" && -s "$seeds/validation/manifest.json" ]]
mkdir "$run"
mkdir "$run/ipc"
echo "Training and generation artifacts: $run"
read -r worker_cpu trainer_cpus < <(python3 -c 'import os; c=sorted(os.sched_getaffinity(0)); assert len(c)>=2; print(c[0], ",".join(map(str,c[1:])))')
worker_pid=
stop_worker() {
    if [[ -n "$worker_pid" ]]; then
        kill "$worker_pid" 2>/dev/null || true
        wait "$worker_pid" 2>/dev/null || true
        worker_pid=
        tail -n 12 "$run/worker.log"
    fi
}
trap stop_worker EXIT
taskset -c "$worker_cpu" python3 -u "$tools/grpo_reward_worker.py" "${common[@]}" "${reward[@]}" \
    --count 0 --ipc "$run/ipc" > "$run/worker.log" 2>&1 &
worker_pid=$!
for ((attempt=0; attempt<3600; attempt++)); do
    [[ ! -f "$run/ipc/ready.json" ]] || break
    kill -0 "$worker_pid" 2>/dev/null || { echo 'Reward worker exited'; exit 1; }
    sleep 1
done
[[ -f "$run/ipc/ready.json" ]] || { echo 'Reward worker startup timed out'; exit 1; }
taskset -c "$trainer_cpus" bash nyu_grpo_run.sh --gpu python -u "$tools/grpo_train_smoke.py" \
    "${common[@]}" "${model[@]}" "${reward[@]}" --ipc "$run/ipc" --output "$run/training" \
    --training-count 0 --epochs 1 --save-steps 100 --shuffle --max-completion-length 1536
stop_worker
bash nyu_grpo_run.sh --gpu python -u "$tools/human_optimization_training.py" generate \
    "${common[@]}" --seeds "$seeds" --run "$run" --adapter "$run/training/adapter"
echo "Complete: $run"
