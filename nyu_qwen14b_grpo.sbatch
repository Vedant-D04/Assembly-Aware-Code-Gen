#!/bin/bash
#SBATCH --job-name=qwen14b-grpo64
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=c12m85-a100-1
#SBATCH --gres=gpu:a100:1
#SBATCH --cpus-per-task=4
#SBATCH --mem=60G
#SBATCH --time=12:00:00
#SBATCH --output=logs/qwen14b-grpo64-%j.out
set -euo pipefail
cd "$SLURM_SUBMIT_DIR"
export SLURM_EXPORT_ENV=ALL
scratch="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
export TMPDIR="$scratch/grpo/tmp"
export SINGULARITY_TMPDIR="$TMPDIR"
export SINGULARITY_CACHEDIR="$scratch/grpo/cache/singularity"
tools="$PWD/qwen14b_grpo_tools"
suite="$scratch/grpo/original-examples-v2/manifest.json"
sft_run="$scratch/sft/runs/qwen14b-human538-51740-r0"
baseline="$sft_run/validation_checkpoints/base_generation/base"
run="$scratch/grpo/runs/qwen14b-fullreward64-$SLURM_JOB_ID-r${SLURM_RESTART_COUNT:-0}"
dataset=(--dataset-root "$PWD/grpo_inputs")
model=(--model Qwen/Qwen2.5-Coder-14B-Instruct --revision aedcc2d42b622764e023cf882b6652e646b95671)
mkdir -p "$run" "$TMPDIR" "$SINGULARITY_CACHEDIR"
echo "14B GRPO comparison: $run"
python3 -u "$tools/grpo_full_training.py" preflight "${dataset[@]}" --example-suite "$suite"
python3 - "$suite" "$sft_run" "$baseline" "${model[1]}" "${model[3]}" <<'PY'
import hashlib
import json
import sys
from pathlib import Path

suite, sft_run, baseline = map(Path, sys.argv[1:4])
meta = json.loads((baseline / 'run_meta.json').read_text())
if (meta['model'], meta['revision'], meta['method']) != (*sys.argv[4:], 'base'):
    raise SystemExit('Expected the untouched 14B baseline')
checked = json.loads((sft_run / 'validation_checkpoints/epoch1/all_original_examples/comparison_summary.json').read_text())
if checked['example_suite_sha256'] != hashlib.sha256(suite.read_bytes()).hexdigest():
    raise SystemExit('Saved base and this run use different example suites')
ids = meta['validation_ids']
if len(set(ids)) != 100 or any(not (baseline / pid / 'generation.json').exists() for pid in ids):
    raise SystemExit('Saved baseline is incomplete')
PY
nvidia-smi
read -r worker_cpu trainer_cpus < <(python3 -c 'import os; cpus=sorted(os.sched_getaffinity(0)); assert len(cpus)>=2; print(cpus[0], ",".join(map(str,cpus[1:])))')
worker_pid=
stop_worker() {
    if [[ -n "$worker_pid" ]]; then
        kill "$worker_pid" 2>/dev/null || true
        wait "$worker_pid" 2>/dev/null || true
        worker_pid=
        tail -n 12 "$run/$arm/worker.log"
    fi
}
trap stop_worker EXIT

completion_budget=1536
for arm in correctness full_reward; do
    alpha=0
    token_penalty=0
    if [[ "$arm" == full_reward ]]; then
        alpha=0.5
        token_penalty=0.1
    fi
    reward=(--assembly-alpha "$alpha" --token-penalty "$token_penalty")
    ipc="$run/$arm/ipc"
    mkdir -p "$ipc"
    echo "Starting $arm arm (alpha=$alpha, token penalty=$token_penalty)"
    taskset -c "$worker_cpu" python3 -u "$tools/grpo_reward_worker.py" "${dataset[@]}" \
        --example-suite "$suite" --ipc "$ipc" --count 64 "${reward[@]}" \
        --token-budget "$completion_budget" > "$run/$arm/worker.log" 2>&1 &
    worker_pid=$!
    for ((attempt=0; attempt<900; attempt++)); do
        [[ ! -f "$ipc/ready.json" ]] || break
        kill -0 "$worker_pid" 2>/dev/null || { echo 'Reward worker exited'; exit 1; }
        sleep 1
    done
    [[ -f "$ipc/ready.json" ]] || { echo 'Reward worker startup timed out'; exit 1; }
    taskset -c "$trainer_cpus" bash nyu_grpo_run.sh --gpu python -u "$tools/grpo_train_smoke.py" \
        "${dataset[@]}" "${model[@]}" --example-suite "$suite" --ipc "$ipc" --output "$run/$arm/training" \
        --training-count 64 --epochs 1 --save-steps 16 --shuffle \
        --max-completion-length "$completion_budget" "${reward[@]}"
    stop_worker
done

for arm in correctness full_reward; do
    echo "Generating validation outputs for $arm"
    bash nyu_grpo_run.sh --gpu python -u "$tools/grpo_pilot_validation.py" generate "${dataset[@]}" "${model[@]}" \
        --output "$run/$arm/validation" --method trained --validation-count 100 --adapter "$run/$arm/training/adapter"
done

compare() {
    local left=$1 right=$2 name=$3
    local pair="$run/comparisons/$name"
    mkdir -p "$pair"
    ln -s "$left" "$pair/base"
    ln -s "$right" "$pair/trained"
    python3 -u "$tools/recheck_original_examples.py" "${dataset[@]}" --example-suite "$suite" \
        --validation-root "$pair" --output "$pair/evaluation" --endl-cleanup
}
compare "$baseline" "$run/correctness/validation/trained" base-vs-correctness
compare "$baseline" "$run/full_reward/validation/trained" base-vs-full-reward
compare "$run/correctness/validation/trained" "$run/full_reward/validation/trained" correctness-vs-full-reward

python3 - "$run" <<'PY'
import json
import sys
from collections import Counter
from pathlib import Path

run = Path(sys.argv[1])
summary = {'training': {}, 'comparisons': {}}
for arm in ('correctness', 'full_reward'):
    batches = [json.loads(path.read_text())['results'] for path in (run / arm / 'ipc').glob('*.reply.json')]
    metadata = json.loads((run / arm / 'training/smoke_metadata.json').read_text())
    summary['training'][arm] = {
        'alpha': metadata['host_worker']['alpha'],
        'token_penalty': metadata['explicit_token_penalty'],
        'token_budget': metadata['config']['max_completion_length'],
        'kl_beta': metadata['config']['beta'],
        'optimizer_steps': metadata['optimizer_steps'],
        'adapter_parameters_changed': metadata['adapter_parameters_changed'],
        'candidate_statuses': dict(Counter(row['status'] for batch in batches for row in batch)),
        'groups': len(batches),
        'groups_with_distinct_rewards': sum(len({row['reward'] for row in batch}) > 1 for batch in batches),
        'groups_with_multiple_passing_counts': sum(len({
            row['weighted_instruction_count'] for row in batch if row['status'] == 'sample_pass'
        }) > 1 for batch in batches),
        'completions_at_length_limit': sum(bool(row['hit_token_limit']) for batch in batches for row in batch),
        'max_gpu_memory_allocated_gib': metadata['max_gpu_memory_allocated_gib'],
    }
for pair in sorted((run / 'comparisons').iterdir()):
    metrics = json.loads((pair / 'evaluation/comparison_summary.json').read_text())
    summary['comparisons'][pair.name] = {key: value for key, value in metrics.items() if key != 'results'}
    summary['comparisons'][pair.name]['validation_generated_tokens'] = {
        method: sum(row.get('generated_tokens', 0) for row in metrics['results'] if row['method'] == method)
        for method in ('base', 'trained')
    }
(run / 'summary.json').write_text(json.dumps(summary, indent=2) + '\n')
for arm, metrics in summary['training'].items():
    print(arm, metrics)
for pair, metrics in summary['comparisons'].items():
    print(pair, metrics['per_method'], 'matched passes', metrics['common_passing_count'],
          'raw mean reduction (%)', metrics['mean_paired_instruction_reduction_percent'],
          'cleanup matched passes', metrics['endl_cleanup']['matched_passes'],
          'cleanup mean reduction (%)', metrics['endl_cleanup']['mean_reduction_percent'],
          'validation generated tokens', metrics['validation_generated_tokens'])
PY
echo "Complete: $run/summary.json"
