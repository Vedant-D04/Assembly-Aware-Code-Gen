#!/bin/bash
#SBATCH --job-name=grpo-full538
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=c12m85-a100-1
#SBATCH --gres=gpu:a100:1
#SBATCH --cpus-per-task=4
#SBATCH --mem=32G
#SBATCH --time=12:00:00
#SBATCH --output=logs/grpo-full538-%j.out
set -euo pipefail
ROOT=/home/vad6929/projects/Assembly-Aware-Code-Gen
cd "$ROOT"
export SLURM_EXPORT_ENV=ALL
export TMPDIR=/scratch/vad6929/assembly-aware/grpo/tmp
export SINGULARITY_TMPDIR="$TMPDIR"
export SINGULARITY_CACHEDIR=/scratch/vad6929/assembly-aware/grpo/cache/singularity
suite=/scratch/vad6929/assembly-aware/grpo/original-examples-v2/manifest.json
run="/scratch/vad6929/assembly-aware/grpo/runs/full538-$SLURM_JOB_ID-r${SLURM_RESTART_COUNT:-0}"
mkdir -p "$run/ipc" "$TMPDIR" "$SINGULARITY_CACHEDIR"
echo "Job $SLURM_JOB_ID on $(hostname); output: $run"
python3 -u grpo_tools/grpo_full_training.py preflight --dataset-root grpo_inputs --example-suite "$suite"
cp grpo_full538_config.json "$run/configuration_record.json"
nvidia-smi
read -r worker_cpu trainer_cpus < <(python3 -c 'import os; c=sorted(os.sched_getaffinity(0)); assert len(c)>=2; print(c[0], ",".join(map(str,c[1:])))')
worker_pid=""
cleanup() {
    if [[ -n "$worker_pid" ]]; then
        touch "$run/ipc/STOP"
        kill "$worker_pid" 2>/dev/null || true
        wait "$worker_pid" 2>/dev/null || true
        worker_pid=""
        tail -n 60 "$run/worker.log"
    fi
}
trap cleanup EXIT
taskset -c "$worker_cpu" python3 -u grpo_tools/grpo_reward_worker.py \
    --dataset-root grpo_inputs --example-suite "$suite" --ipc "$run/ipc" --count 0 > "$run/worker.log" 2>&1 &
worker_pid=$!
# Recompiling 538 references is real work; wait while the worker makes progress.
for ((attempt=0; attempt<3600; attempt++)); do
    [[ -f "$run/ipc/ready.json" ]] && break
    kill -0 "$worker_pid" 2>/dev/null || { cat "$run/worker.log"; exit 1; }
    sleep 1
done
[[ -f "$run/ipc/ready.json" ]] || { echo 'Worker startup timed out'; exit 1; }
taskset -c "$trainer_cpus" bash nyu_grpo_run.sh --gpu python -u grpo_tools/grpo_train_smoke.py \
    --dataset-root "$ROOT/grpo_inputs" --example-suite "$suite" --ipc "$run/ipc" \
    --output "$run/training" --training-count 0 --epochs 1 --save-steps 100 --shuffle
cleanup
echo 'Training finished. Comparing steps 200, 400 and final against one fresh base validation run.'
taskset -c "$trainer_cpus" python3 -u grpo_tools/grpo_full_training.py validate \
    --dataset-root grpo_inputs --example-suite "$suite" --run "$run"
echo "Complete: $run/validation_checkpoints/checkpoint_summary.json"
