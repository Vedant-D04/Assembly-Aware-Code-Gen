#!/bin/bash
# GPU Prompting Integration - HPC A100 Commands
# Location: /home/vp2852/Assembly-Aware-Code-Gen/
# Allocation: b-19-52 (NVIDIA A100-SXM4-40GB)
# Environment: assembly-rl
# Model: Qwen/Qwen2.5-Coder-1.5B-Instruct (revision 2e1fd397ee46e1388853d2af2c993145b0f1098a)

set -e

echo "=== Phase 0: Environment & Data Verification ==="

# Activate conda environment
source /home/vp2852/miniconda3/etc/profile.d/conda.sh
conda activate assembly-rl

# Verify GPU availability
python3 << 'EOF'
import torch
print(f"PyTorch version: {torch.__version__}")
print(f"CUDA available: {torch.cuda.is_available()}")
if torch.cuda.is_available():
    print(f"GPU device: {torch.cuda.get_device_name(0)}")
    print(f"GPU memory: {torch.cuda.get_device_properties(0).total_memory / 1e9:.1f} GB")
EOF

# Verify audit data exists
python3 << 'EOF'
from pathlib import Path

required = [
    'data/data_prep_index.jsonl',
    'data/weighted_asm_summary.csv',
    'data/dataset_audit_nyu/audit_metadata.json',
    'data/dataset_audit_nyu/split_manifest.json',
    'data/dataset_audit_nyu/original_sample_index.jsonl',
    'data/dataset_audit_nyu/human_references.csv',
]

print("Audit data verification:")
all_exist = True
for path_str in required:
    path = Path(path_str)
    if path.exists():
        print(f"  ✓ {path_str}")
    else:
        print(f"  ✗ {path_str} MISSING")
        all_exist = False

if all_exist:
    print("\n✓ All audit data present. Ready for GPU integration.")
else:
    print("\n✗ Missing audit data. Cannot proceed with GPU experiments.")
    exit(1)
EOF

echo ""
echo "=== Phase 1: Repair p03985 Reference (if needed) ==="
echo "Checking if p03985 reference exists..."

python3 << 'EOF'
import csv
from pathlib import Path

human_refs = Path('data/dataset_audit_nyu/human_references.csv')
if human_refs.exists():
    with open(human_refs) as f:
        reader = csv.DictReader(f)
        problems = {row['problem_id'] for row in reader}
    
    if 'p03985' in problems:
        print("✓ p03985 reference already recorded")
    else:
        print("✗ p03985 reference missing - will repair now")
        exit(2)  # Signal repair needed
else:
    print("✗ human_references.csv not found")
    exit(1)
EOF

P03985_STATUS=$?
if [ $P03985_STATUS -eq 2 ]; then
    echo ""
    echo "Running targeted p03985 repair..."
    python3 step1d_dataset_audit.py \
        --repair-p03985 \
        --output data/dataset_audit_nyu
    
    echo "✓ p03985 repair complete"
fi

echo ""
echo "=== Phase 2: Validation Smoke Test (5 problems, standard mode) ==="
echo "Running Qwen2.5-Coder-1.5B with standard prompting..."
echo "Split: validation, seed: 42, sample: 5"
echo ""

python3 -u step2_qwen15b_prompting.py \
    --mode standard \
    --split validation \
    --sample 5 \
    --seed 42 \
    --resume

echo ""
echo "✓ Standard smoke test complete"
echo "  Results: data/qwen15b_prompting/standard"

echo ""
echo "=== Phase 3: Validation Smoke Test (5 problems, assembly-aware mode) ==="
echo "Running Qwen2.5-Coder-1.5B with assembly-aware prompting..."
echo "Split: validation, seed: 42, sample: 5"
echo ""

python3 -u step2_qwen15b_prompting.py \
    --mode assembly_aware \
    --split validation \
    --sample 5 \
    --seed 42 \
    --resume

echo ""
echo "✓ Assembly-aware smoke test complete"
echo "  Results: data/qwen15b_prompting/assembly_aware"

echo ""
echo "=== Phase 4: Validation Smoke Test Analysis ==="
echo "Comparing smoke test results..."

python3 << 'EOF'
import json
import csv
from pathlib import Path

def analyze_mode(mode_dir):
    meta_file = Path(mode_dir) / 'run_meta.json'
    comparison_file = Path(mode_dir) / 'comparison.csv'
    
    if not meta_file.exists():
        return None
    
    meta = json.loads(meta_file.read_text())
    
    if comparison_file.exists():
        with open(comparison_file) as f:
            reader = csv.DictReader(f)
            problems = list(reader)
            correct = sum(1 for p in problems if p.get('status') == 'correct')
            return {
                'problems': len(problems),
                'correct': correct,
                'accuracy': correct / len(problems) if problems else 0,
                'model': meta.get('model'),
            }
    
    return None

standard = analyze_mode('data/qwen15b_prompting/standard')
assembly_aware = analyze_mode('data/qwen15b_prompting/assembly_aware')

print("Smoke Test Results (5 problems):")
print("=" * 50)

if standard:
    print(f"\nStandard Prompting:")
    print(f"  Correct: {standard['correct']}/5")
    print(f"  Accuracy: {standard['accuracy']:.0%}")

if assembly_aware:
    print(f"\nAssembly-Aware Prompting:")
    print(f"  Correct: {assembly_aware['correct']}/5")
    print(f"  Accuracy: {assembly_aware['accuracy']:.0%}")

if standard and assembly_aware:
    diff = assembly_aware['correct'] - standard['correct']
    if diff > 0:
        print(f"\n✓ Assembly-aware: +{diff} correct")
    elif diff < 0:
        print(f"✗ Assembly-aware: {diff} fewer correct")
    else:
        print(f"= Same accuracy")

print("\n" + "=" * 50)
print("✓ Smoke tests complete - ready for full 100-problem validation")
EOF

echo ""
echo "=== Commands for Next Phase ==="
echo ""
echo "To run full validation experiments (100 problems each):"
echo ""
echo "  # Standard prompting - full validation set"
echo "  python3 -u step2_qwen15b_prompting.py --mode standard --split validation --seed 42"
echo ""
echo "  # Assembly-aware prompting - full validation set"
echo "  python3 -u step2_qwen15b_prompting.py --mode assembly_aware --split validation --seed 42"
echo ""
echo "To generate comparison report:"
echo ""
echo "  python3 create_experiment_report.py \\"
echo "    --baseline data/qwen15b_prompting/standard \\"
echo "    --assembly-aware data/qwen15b_prompting/assembly_aware \\"
echo "    --output data/qwen15b_prompting_comparison.json"
echo ""
echo "=== GPU Integration Ready ==="
