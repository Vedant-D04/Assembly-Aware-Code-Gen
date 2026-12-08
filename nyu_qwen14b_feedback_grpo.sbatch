#!/bin/bash
#SBATCH --job-name=qwen14b-feedback-grpo
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=c12m85-a100-1
#SBATCH --gres=gpu:a100:1
#SBATCH --cpus-per-task=4
#SBATCH --mem=60G
#SBATCH --time=12:00:00
#SBATCH --output=logs/qwen14b-feedback-grpo-%j.out
set -euo pipefail
cd "$SLURM_SUBMIT_DIR"
scratch="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
run="$scratch/grpo/feedback/qwen14b-$SLURM_JOB_ID"
tools="$PWD/qwen14b_feedback_tools"
common=(--dataset-root "$PWD/grpo_inputs" --example-suite "$scratch/grpo/original-examples-v2/manifest.json")
model=(--model Qwen/Qwen2.5-Coder-14B-Instruct --revision aedcc2d42b622764e023cf882b6652e646b95671)
reward=(--competitive-runtime --assembly-alpha 0.5 --token-penalty 0.1)
mkdir -p "$run/ipc"
echo "Feedback experiment: $run"
for split in training validation; do
    echo "Generating frozen first attempts: $split"
    bash nyu_grpo_run.sh --gpu python -u "$tools/grpo_compiler_feedback.py" first \
        "${common[@]}" --split "$split" --output "$run/first-$split"
    python3 -u "$tools/grpo_compiler_feedback.py" prepare "${common[@]}" --split "$split" \
        --first "$run/first-$split" --output "$run/$split-contexts.json"
done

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
    --count 64 --ipc "$run/ipc" --token-budget 3072 > "$run/worker.log" 2>&1 &
worker_pid=$!
for ((attempt=0; attempt<900; attempt++)); do
    [[ ! -f "$run/ipc/ready.json" ]] || break
    kill -0 "$worker_pid" 2>/dev/null || { echo 'Reward worker exited'; exit 1; }
    sleep 1
done
[[ -f "$run/ipc/ready.json" ]] || { echo 'Reward worker startup timed out'; exit 1; }
taskset -c "$trainer_cpus" bash nyu_grpo_run.sh --gpu python -u "$tools/grpo_train_smoke.py" \
    "${common[@]}" "${model[@]}" "${reward[@]}" --ipc "$run/ipc" --output "$run/training" \
    --training-count 64 --epochs 1 --save-steps 16 --shuffle --max-completion-length 1536 \
    --revision-contexts "$run/training-contexts.json"
stop_worker

revision=(--split validation --contexts "$run/validation-contexts.json")
bash nyu_grpo_run.sh --gpu python -u "$tools/grpo_compiler_feedback.py" retry \
    "${common[@]}" "${revision[@]}" --output "$run/retry"
bash nyu_grpo_run.sh --gpu python -u "$tools/grpo_compiler_feedback.py" feedback \
    "${common[@]}" "${revision[@]}" --output "$run/feedback"
bash nyu_grpo_run.sh --gpu python -u "$tools/grpo_compiler_feedback.py" feedback \
    "${common[@]}" "${revision[@]}" --output "$run/feedback-rl" --adapter "$run/training/adapter"
echo "Complete: $run"
