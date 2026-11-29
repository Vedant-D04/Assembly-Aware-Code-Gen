#!/bin/bash
# Reproduction equivalent of the pilot64 edits applied to the NYU pilot script.
#SBATCH --job-name=grpo-pilot64
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=c12m85-a100-1
#SBATCH --gres=gpu:a100:1
#SBATCH --cpus-per-task=4
#SBATCH --mem=32G
#SBATCH --time=02:00:00
#SBATCH --output=logs/grpo-pilot64-%j.out

set -euo pipefail
ROOT=/home/vad6929/projects/Assembly-Aware-Code-Gen
cd "$ROOT"
scratch=/scratch/vad6929
export SLURM_EXPORT_ENV=ALL
export TMPDIR="$scratch/assembly-aware/grpo/tmp"
export SINGULARITY_TMPDIR="$TMPDIR"
export SINGULARITY_CACHEDIR="$scratch/assembly-aware/grpo/cache/singularity"
run="$scratch/assembly-aware/grpo/runs/pilot64-$SLURM_JOB_ID-r${SLURM_RESTART_COUNT:-0}"
mkdir -p "$run/ipc" "$TMPDIR" "$SINGULARITY_CACHEDIR"
cp -- "$ROOT/grpo_pilot64_config.json" "$run/configuration_record.json"
echo "Job: $SLURM_JOB_ID; host: $(hostname); run: $run"
nvidia-smi
read -r worker_cpu trainer_cpus < <(python3 -c 'import os; c=sorted(os.sched_getaffinity(0)); assert len(c)>=2; print(c[0], ",".join(map(str,c[1:])))')
worker_pid=""
stop_worker() {
    if [[ -n "$worker_pid" ]]; then
        touch "$run/ipc/STOP"
        kill "$worker_pid" 2>/dev/null || true
        wait "$worker_pid" 2>/dev/null || true
        worker_pid=""
        cat "$run/worker.log"
    fi
}
trap stop_worker EXIT
echo "Phase 1/4: untrained Qwen, greedy generation on 20 validation problems"
taskset -c "$trainer_cpus" bash nyu_grpo_run.sh --gpu python -u grpo_tools/grpo_pilot_validation.py generate \
    --dataset-root "$ROOT/grpo_inputs" --output "$run/validation" --method base
echo "Phase 2/4: 64 GRPO steps on 16 training problems"
taskset -c "$worker_cpu" python3 -u grpo_tools/grpo_reward_worker.py \
    --dataset-root "$ROOT/grpo_inputs" --ipc "$run/ipc" > "$run/worker.log" 2>&1 &
worker_pid=$!
for ((attempt=0; attempt<600; attempt++)); do
    if [[ -f "$run/ipc/ready.json" ]]; then break; fi
    if ! kill -0 "$worker_pid" 2>/dev/null; then cat "$run/worker.log"; exit 1; fi
    sleep 1
done
[[ -f "$run/ipc/ready.json" ]] || { cat "$run/worker.log"; echo "Worker startup timed out"; exit 1; }
taskset -c "$trainer_cpus" bash nyu_grpo_run.sh --gpu python -u grpo_tools/grpo_train_smoke.py \
    --dataset-root "$ROOT/grpo_inputs" --ipc "$run/ipc" --output "$run/training" \
    --max-steps 64 --save-steps 16 --shuffle
stop_worker
echo "Phase 3/4: trained Qwen, greedy generation on the same 20 validation problems"
taskset -c "$trainer_cpus" bash nyu_grpo_run.sh --gpu python -u grpo_tools/grpo_pilot_validation.py generate \
    --dataset-root "$ROOT/grpo_inputs" --output "$run/validation" --method trained --adapter "$run/training/adapter"
echo "Phase 4/4: host compilation, sample checks and runtime measurements"
taskset -c "$worker_cpu" python3 -u grpo_tools/grpo_pilot_validation.py evaluate \
    --dataset-root "$ROOT/grpo_inputs" --output "$run/validation"
echo "Pilot complete: $run/validation/comparison_summary.json"
