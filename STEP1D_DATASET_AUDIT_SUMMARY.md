# Step 1d: Dataset Audit

## Overview

`step1d_dataset_audit.py` is a comprehensive dataset validation and audit tool that:

1. **Validates data integrity** - Checks problem IDs, splits, statements, and test file availability
2. **Recalculates human references** - Evaluates original CodeNet samples using best/baseline submissions
3. **Proposes dataset splits** - Deterministically partitions 747 problems into test/val/train sets
4. **Records audit results** - Generates structured reports with hashes and provenance

This script is **CPU-only** and does not require GPU or model loading.

## Usage

```bash
# Basic usage (defaults to data/dataset_audit_nyu/)
python3 step1d_dataset_audit.py

# Validate without evaluation (faster)
python3 step1d_dataset_audit.py --dry-run

# Process only first 50 problems
python3 step1d_dataset_audit.py --sample 50

# Use custom seed for splits
python3 step1d_dataset_audit.py --seed 42

# Resume from incomplete run
python3 step1d_dataset_audit.py --resume

# Custom output directory
python3 step1d_dataset_audit.py --output /path/to/output
```

### Command-Line Arguments

- `--root ROOT` - Project root directory (default: `.`)
- `--output OUTPUT` - Output directory (default: `data/dataset_audit_nyu/`)
- `--sample SAMPLE` - Process first N problems only
- `--seed SEED` - Random seed for splits (default: `42`)
- `--dry-run` - Validate without evaluation (no human references)
- `--resume` - Resume from checkpoint
- `--workers WORKERS` - Parallel workers (currently unused, default: `1`)

## Validation Checks

For each problem, the auditor validates:

✓ **Problem ID** - Non-empty, unique  
✓ **Problem Statement** - Extractable, non-empty, minimum length  
✓ **Public Tests** - At least one test present  
✓ **Original Sample** - Identified by `input.txt` and `output.txt` paths  
✓ **Split Designation** - `train`, `eval`, or `unknown`  

Issues are recorded explicitly (errors vs. warnings).

## Human Reference Recalculation

For each valid problem:

1. **Lookup best submission** using `best_submission_id` from `data/weighted_asm_summary.csv`
2. **Special case for p03985**: Falls back to `baseline_submission_id` (s435626516)
3. **Evaluate original sample only**:
   - Compiles with GCC flags: `-std=c++17 -O3 -fno-asynchronous-unwind-tables`
   - Runs only the original CodeNet test sample (input.txt/output.txt)
   - **Excludes** all generated public and private tests
4. **Score assembly**:
   - Counts static instructions (code-size proxy, NOT runtime)
   - Weights: `default=1, multiply=3, divide=10`
   - Records: instruction count, weighted count, opcodes, source hash

**Important**: These are recalculated references using the original sample only, not new global human optima. Historical weighted scores are not fabricated for missing data.

## Dataset Splits

The auditor proposes a deterministic split:

| Split | Count | Source |
|-------|-------|--------|
| **Evaluation (Test)** | 100 | Original eval set (preserved) |
| **Validation** | 100 | Random subset of 647 training problems (seed 42) |
| **Training** | 547 | Remaining training problems |

Splits are:
- **Deterministic** - Same seed always produces same validation set
- **Reproducible** - Seed recorded in manifest
- **Proposed** - Labeled as "proposed" until prior experiment overlap reviewed

## Output Files

All results are saved under `data/dataset_audit_nyu/`:

```
data/dataset_audit_nyu/
├── split_manifest.json              # Proposed splits with metadata
├── audit_per_problem.jsonl          # Per-problem validation results
├── audit_metadata.json              # Compiler flags, weights, hashes
├── original_sample_index.jsonl      # Original sample tracking
├── human_references.csv             # Recalculated human reference scores
├── AUDIT_SUMMARY.md                 # Human-readable summary
├── audit_progress.jsonl             # Incremental progress (if resumed)
└── audit_checkpoint.json            # Checkpoint for resume
```

### File Descriptions

**split_manifest.json**
```json
{
  "metadata": {
    "seed": 42,
    "original_eval": 100,
    "original_train": 647,
    "proposed_val": 100,
    "proposed_final_train": 547
  },
  "evaluation": {"count": 100, "problems": [...]},
  "validation": {"count": 100, "problems": [...], "source": "random_subset_of_training"},
  "training": {"count": 547, "problems": [...]}
}
```

**human_references.csv**
```
problem_id,submission_id,status,tests_passed,tests_total,instruction_count,weighted_instruction_count,source_hash,original_sample_only
p00001,s123456,correct,1,1,42,50,abc123def...,true
p00002,s789012,incorrect,0,1,,,xyz789...,true
...
```

**audit_per_problem.jsonl** (one JSON record per line)
```json
{
  "problem_id": "p00001",
  "valid": true,
  "split": "train",
  "statement_hash": "abc123...",
  "test_counts": {"public": 1, "private": 15},
  "original_sample": {"input_path": "...", "output_path": "..."},
  "original_input_hash": "...",
  "original_output_hash": "...",
  "errors": [],
  "warnings": []
}
```

**audit_metadata.json**
```json
{
  "total_problems": 747,
  "valid_problems": 745,
  "compiler_flags": ["-std=c++17", "-O3", "-fno-asynchronous-unwind-tables"],
  "weights": {"default": 1, "multiply": 3, "divide": 10},
  "seed": 42,
  "file_hashes": {
    "index": "...",
    "weighted_summary": "..."
  },
  "issues": {
    "missing_references": ["p00123"],
    "malformed_index": []
  }
}
```

## Implementation Details

### Core Functions (Reused)

- `statement_from_row()` - Extract problem statement from indexed row
- `evaluate()` - Compile, run tests, score assembly
- `score_assembly()` - Weighted instruction counting (from step1c_weighted_asm.py)

### New Classes

**DatasetAuditor**
- `load_index()` - Load problems from JSONL
- `load_weighted_summary()` - Load historical reference scores
- `validate_problem()` - Check data integrity
- `recalculate_human_reference()` - Evaluate original sample with best submission
- `propose_splits()` - Generate deterministic train/val/test splits
- `audit()` - Main audit loop with resume support
- `save_outputs()` - Write all results

### Compiler Configuration

```python
FLAGS = ["-std=c++17", "-O3", "-fno-asynchronous-unwind-tables"]
```

Same toolchain as steps 1b and 1c (GCC, x86-64, Linux recommended).

### Scoring Weights

```python
weights = {
    "default": 1,      # mov, add, sub, etc.
    "multiply": 3,     # mul, imul, vmul*, etc.
    "divide": 10       # div, idiv, etc.
}
```

## Resume Capability

Progress is saved to `audit_checkpoint.json` every 200 problems:

```json
{
  "completed_problems": ["p00001", "p00002", ...],
  "total": 123,
  "timestamp": "{}"
}
```

Resume with `--resume` flag continues from last checkpoint.

## Testing

Comprehensive unit tests in `test_step1d_dataset_audit.py`:

```bash
python3 -m pytest test_step1d_dataset_audit.py -v
```

**Test Coverage**:
- ✓ Source/file hashing (determinism)
- ✓ Assembly scoring (instruction counts, weights)
- ✓ Statement extraction (multiple strategies)
- ✓ Problem validation (completeness checks)
- ✓ Original sample detection (input.txt/output.txt)
- ✓ Deterministic splits (seed consistency)
- ✓ Duplicate detection (ID uniqueness)
- ✓ Failed evaluation handling (compilation errors, timeouts)
- ✓ Resume integrity (checkpoint load/save)
- ✓ Human reference calculation (best vs. baseline submission)
- ✓ Output generation (all file types)
- ✓ Compiler metadata (flags, weights)

**All 37 tests pass** ✓

## Important Notes

### Original Sample Only

The auditor evaluates only the **original CodeNet sample** (input.txt/output.txt) with no generated tests:

```python
eval_row = {
    "problem_id": problem_id,
    "public_tests": [original_sample],  # Only original
    "private_tests": []                 # Empty
}
```

This is explicitly marked `original_sample_only: true` in human references.

### Historical Provenance

Human references are **NOT** described as newly established global optima. They are:
- Recalculated from indexed best submissions
- Using original sample only (not fuzzy test suite)
- Recorded with submission ID and source hash
- Fallback for p03985 when best is missing

### No Silent Drops

Problems with missing or failed human references are:
- Explicitly recorded in `issues.missing_references`
- Included in audit results (even if reference failed)
- Visible in human-readable summary

## Example Workflow

```bash
# 1. Validate without evaluation (fast)
python3 step1d_dataset_audit.py --dry-run --sample 100

# 2. If satisfied, run full audit with specific seed
python3 step1d_dataset_audit.py --seed 42

# 3. Check results
ls -lh data/dataset_audit_nyu/
cat data/dataset_audit_nyu/AUDIT_SUMMARY.md
head -20 data/dataset_audit_nyu/split_manifest.json

# 4. If interrupted, resume
python3 step1d_dataset_audit.py --resume
```

## Limitations

- **CPU-only** - No GPU required
- **No parallelization** - `--workers` parameter unused (sequential processing)
- **GCC only** - Rejects Apple Clang or other compilers (like step1b)
- **Linux/x86-64 recommended** - Assembly output may vary on other platforms

## References

- `step1_data_prep.py` - Original data preparation with fuzzy tests
- `step1b_asm_audit.py` - Assembly compilation and testing baseline
- `step1c_weighted_asm.py` - Assembly scoring functions
- `step2_qwen15b_baseline.py` - `evaluate()` and `statement_from_row()` reused
