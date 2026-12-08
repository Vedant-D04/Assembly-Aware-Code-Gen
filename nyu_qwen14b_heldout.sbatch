#!/bin/bash
#SBATCH --job-name=qwen14b-heldout-gen
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=c12m85-a100-1
#SBATCH --gres=gpu:a100:1
#SBATCH --cpus-per-task=4
#SBATCH --mem=60G
#SBATCH --time=06:00:00
#SBATCH --output=logs/qwen14b-heldout-%j.out
set -euo pipefail
cd "$SLURM_SUBMIT_DIR"
scratch="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
run="$scratch/grpo/heldout/qwen14b-$SLURM_JOB_ID"
control="$scratch/grpo/runs/qwen14b-grpo538-control-53452"
assembly="$scratch/grpo/runs/qwen14b-grpo538-assembly-53453"
tool="$PWD/qwen14b_heldout_tools/grpo_pilot_validation.py"
common=(--dataset-root "$PWD/grpo_inputs" --split evaluation --validation-count 100
        --model Qwen/Qwen2.5-Coder-14B-Instruct --revision aedcc2d42b622764e023cf882b6652e646b95671)
python3 -u "$tool" preflight "${common[@]}" --output "$run"
python3 - "$control" "$assembly" <<'PY'
import hashlib
import json
import sys
from pathlib import Path

for arg in sys.argv[1:]:
    arm = Path(arg)
    training = json.loads((arm / 'training/smoke_metadata.json').read_text())
    if training['status'] != 'completed' or training['optimizer_steps'] != 538 or not training['adapter_parameters_changed']:
        raise SystemExit(f'Expected a completed 538-step checkpoint: {arm}')
    val = json.loads((arm / 'validation/trained/run_meta.json').read_text())
    for name, field in [('adapter_config.json', 'adapter_config_sha256'), ('adapter_model.safetensors', 'adapter_weights_sha256')]:
        path = arm / 'training/adapter' / name
        if hashlib.sha256(path.read_bytes()).hexdigest() != val[field]:
            raise SystemExit(f'Frozen checkpoint differs from validation: {path}')
PY
for arm in base control assembly; do
    options=(--method base)
    case "$arm" in
        control) options=(--method trained --adapter "$control/training/adapter") ;;
        assembly) options=(--method trained --adapter "$assembly/training/adapter") ;;
    esac
    echo "Generating held-out answers: $arm"
    bash nyu_grpo_run.sh --gpu python -u "$tool" generate "${common[@]}" \
        --output "$run/$arm" "${options[@]}"
done
echo "Complete: $run"
