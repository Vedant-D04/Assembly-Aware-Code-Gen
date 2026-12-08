#!/bin/bash
#SBATCH --job-name=qwen14b-grpo538
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=c12m85-a100-1
#SBATCH --gres=gpu:a100:1
#SBATCH --cpus-per-task=4
#SBATCH --mem=60G
#SBATCH --time=16:00:00
#SBATCH --no-requeue
#SBATCH --output=logs/qwen14b-grpo538-%j.out
set -euo pipefail
cd "$SLURM_SUBMIT_DIR"
export SLURM_EXPORT_ENV=ALL
arm=${1:?Supply control or assembly}
case "$arm" in
    control) alpha=0 ;;
    assembly) alpha=0.5 ;;
    *) echo "Unknown arm: $arm" >&2; exit 2 ;;
esac
scratch="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
export TMPDIR="$scratch/grpo/tmp"
export SINGULARITY_TMPDIR="$TMPDIR"
export SINGULARITY_CACHEDIR="$scratch/grpo/cache/singularity"
tools="$PWD/qwen14b_grpo538_tools"
run="$scratch/grpo/runs/qwen14b-grpo538-$arm-$SLURM_JOB_ID"
ipc="$run/ipc"
dataset=(--dataset-root "$PWD/grpo_inputs")
suite=(--example-suite "$scratch/grpo/original-examples-v2/manifest.json")
model=(--model Qwen/Qwen2.5-Coder-14B-Instruct --revision aedcc2d42b622764e023cf882b6652e646b95671)
reward=(--competitive-runtime --assembly-alpha "$alpha" --token-penalty 0.1)
mkdir -p "$TMPDIR" "$SINGULARITY_CACHEDIR"
mkdir "$run"
mkdir "$ipc"
echo "Full GRPO $arm arm (alpha=$alpha): $run"
python3 -u "$tools/grpo_full_training.py" preflight "${dataset[@]}" "${suite[@]}"
nvidia-smi
read -r worker_cpu trainer_cpus < <(python3 -c 'import os; cpus=sorted(os.sched_getaffinity(0)); assert len(cpus)>=2; print(cpus[0], ",".join(map(str,cpus[1:])))')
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
taskset -c "$worker_cpu" python3 -u "$tools/grpo_reward_worker.py" "${dataset[@]}" "${suite[@]}" \
    --ipc "$ipc" --count 0 --token-budget 1536 "${reward[@]}" > "$run/worker.log" 2>&1 &
worker_pid=$!
for ((attempt=0; attempt<3600; attempt++)); do
    [[ ! -f "$ipc/ready.json" ]] || break
    kill -0 "$worker_pid" 2>/dev/null || { echo 'Reward worker exited'; exit 1; }
    sleep 1
done
[[ -f "$ipc/ready.json" ]] || { echo 'Reward worker startup timed out'; exit 1; }
taskset -c "$trainer_cpus" bash nyu_grpo_run.sh --gpu python -u "$tools/grpo_train_smoke.py" \
    "${dataset[@]}" "${suite[@]}" "${model[@]}" "${reward[@]}" --ipc "$ipc" --output "$run/training" \
    --training-count 0 --epochs 1 --save-steps 100 --shuffle --max-completion-length 1536
stop_worker
echo 'Training finished. Generating 100 validation solutions.'
bash nyu_grpo_run.sh --gpu python -u "$tools/grpo_pilot_validation.py" generate "${dataset[@]}" "${model[@]}" \
    --output "$run/validation" --method trained --validation-count 100 --adapter "$run/training/adapter"
echo "Complete: $run"
