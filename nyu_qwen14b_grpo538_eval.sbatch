#!/bin/bash
#SBATCH --job-name=qwen14b-grpo538-eval
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=n2c48m24
#SBATCH --cpus-per-task=1
#SBATCH --mem=8G
#SBATCH --time=04:00:00
#SBATCH --output=logs/qwen14b-grpo538-eval-%j.out
set -euo pipefail
cd "$SLURM_SUBMIT_DIR"
scratch="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"
tools="$PWD/qwen14b_grpo538_tools"
control="$scratch/grpo/runs/qwen14b-grpo538-control-${1:?Supply control job ID}"
assembly="$scratch/grpo/runs/qwen14b-grpo538-assembly-${2:?Supply assembly job ID}"
baseline="$scratch/sft/runs/qwen14b-human538-51740-r0/validation_checkpoints/base_generation/base"
run="$scratch/grpo/reviews/qwen14b-grpo538-$SLURM_JOB_ID"
split=validation
control_outputs="$control/validation/trained"
assembly_outputs="$assembly/validation/trained"
if [[ -n "${3:-}" ]]; then
    split=evaluation
    tools="$PWD/qwen14b_heldout_tools"
    generations="$scratch/grpo/heldout/qwen14b-$3"
    baseline="$generations/base/base"
    control_outputs="$generations/control/trained"
    assembly_outputs="$generations/assembly/trained"
    run="$generations/results"
fi
common=(--dataset-root "$PWD/grpo_inputs" --example-suite "$scratch/grpo/original-examples-v2/manifest.json" --split "$split")
mkdir "$run"
echo "Comparative evaluation: $run"
python3 - "$control" "$assembly" <<'PY'
import json
import sys
from collections import Counter
from pathlib import Path

for path, alpha in zip(sys.argv[1:], (0, 0.5)):
    arm = Path(path)
    meta = json.loads((arm / 'training/smoke_metadata.json').read_text())
    assert meta['status'] == 'completed' and meta['optimizer_steps'] == 538
    assert meta['host_worker']['alpha'] == alpha and not meta['missing_training_ids']
    replies = [json.loads(p.read_text()) for p in (arm / 'ipc').glob('*.reply.json')]
    assert len(replies) == 538 and all(r['status'] == 'ok' for r in replies)
    rows = [row for reply in replies for row in reply['results']]
    print(arm.name, 'status', dict(Counter(r['status'] for r in rows)),
          'runtime gate', dict(Counter(r.get('runtime_gate', 'not_timed') for r in rows)),
          'assembly score basis', dict(Counter(r.get('assembly_reward_basis', 'none') for r in rows)))
PY
compare() {
    local name=$1 left=$2 right=$3
    local pair="$run/comparisons/$name"
    mkdir -p "$pair"
    ln -s "$left" "$pair/base"
    ln -s "$right" "$pair/trained"
    python3 -u "$tools/recheck_original_examples.py" "${common[@]}" --endl-cleanup \
        --validation-root "$pair" --output "$pair/evaluation"
}
compare base-vs-correctness "$baseline" "$control_outputs"
compare base-vs-full-reward "$baseline" "$assembly_outputs"
compare correctness-vs-full-reward "$control_outputs" "$assembly_outputs"
python3 -u "$tools/benchmark_grpo_runtime.py" "${common[@]}" --run "$run" --output "$run/runtime"
python3 - "$run" <<'PY'
import json
import statistics
import sys
from pathlib import Path

run = Path(sys.argv[1])
summary = {}
for pair in sorted((run / 'comparisons').iterdir()):
    row = json.loads((pair / 'evaluation/comparison_summary.json').read_text())
    summary[pair.name] = {key: row[key] for key in (
        'per_method', 'common_passing_count', 'new_passing_ids', 'lost_passing_ids',
        'mean_paired_instruction_reduction_percent', 'median_paired_instruction_reduction_percent',
        'endl_cleanup')}
    summary[pair.name]['validation_generated_tokens'] = {
        method: sum(r.get('generated_tokens', 0) for r in row['results'] if r['method'] == method)
        for method in ('base', 'trained')}
    print(pair.name, row['per_method'], 'shared passes', row['common_passing_count'],
          'raw mean reduction (%)', row['mean_paired_instruction_reduction_percent'],
          'cleaned mean reduction (%)', row['endl_cleanup']['mean_reduction_percent'])
runtime = json.loads((run / 'runtime/summary.json').read_text())
control = summary['base-vs-correctness']['endl_cleanup']['paired_counts']
assembly = summary['base-vs-full-reward']['endl_cleanup']['paired_counts']
common = sorted(control.keys() & assembly.keys())
shared = {'problem_ids': common, 'count': len(common)}
for label, left, right in [
    ('base_vs_control', [control[p]['base'] for p in common], [control[p]['trained'] for p in common]),
    ('base_vs_assembly', [assembly[p]['base'] for p in common], [assembly[p]['trained'] for p in common]),
    ('control_vs_assembly', [control[p]['trained'] for p in common], [assembly[p]['trained'] for p in common]),
]:
    reductions = [100 * (a - b) / a for a, b in zip(left, right)]
    shared[label] = {'mean_reduction_percent': statistics.mean(reductions) if reductions else None,
                     'median_reduction_percent': statistics.median(reductions) if reductions else None,
                     'lower': sum(x > 0 for x in reductions), 'same': sum(x == 0 for x in reductions),
                     'higher': sum(x < 0 for x in reductions)}
summary['three_way_cleanup_comparison'] = shared
print('Three-way cleanup comparison:', {k: v for k, v in shared.items() if k != 'problem_ids'})
summary['runtime_comparisons'] = runtime['comparisons']
summary['same_binary_control'] = runtime['same_binary_control']
(run / 'summary.json').write_text(json.dumps(summary, indent=2) + '\n')
PY
echo "Complete: $run/summary.json"
