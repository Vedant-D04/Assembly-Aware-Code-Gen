# Corrected correctness checks: all original examples

The earlier GRPO runs supplied the full statement to Qwen but rewarded passing
only its first original example. This was inadequate: p02258 passed that check
while failing the second provided example (expected -1, inferred output 0).
Historical results remain first-example results, not full correctness results.

The corrected pipeline supplies the same full statement, constraints and examples
without prompt truncation. Every candidate must pass **all extracted and audited
original examples for its problem** before receiving an instruction reward.
No generated tests are used. Passing examples still does not prove correctness
on unseen inputs; hidden judge tests are not available in this transfer.

## What is checked before training

`audit_original_examples.py` verifies the transferred source/sample hashes,
extracts the original examples from statements and compares the first pair
against the independently saved native pair. It compiles the human reference
using the audited NYU host GCC and reproduces its weighted score. The reference
must then pass every extracted example under the stated time/memory limits.

Ambiguous/truncated statements, reference failures, or output-checker mismatches
are flagged `needs_review`, never silently reduced to one example. Failures do
not establish that the problem, human or LLM is wrong without review. Splits
come from `split_manifest.json`, not the older index's train/eval field.

Local extraction-only inspection: 745/747 statements yielded 1,751 examples.
p03751 and p03929 end with an input lacking its output and require review.
**NYU certification completed in job 47449:** 738 reference suites ready,
9 needing review and 538 eligible training problems. Rechecked validation
passes: base 10/100, legacy trained 9/100. These figures are user-pasted remote
results; the complete remote manifest has not been downloaded locally.
The number of eligible training problems is determined by that audit, not
assumed to remain 544. Original split memberships stay unchanged.

## Upload and run the CPU audit first

Upload `grpo_all_originals_kit.zip` to the NYU repository directory, then use the
ordinary host terminal (outside Singularity):

```bash
cd "$HOME/projects/Assembly-Aware-Code-Gen"
python3 -m zipfile -e grpo_all_originals_kit.zip .
mkdir -p logs
env -u SBATCH_EXPORT -u SBATCH_GET_USER_ENV -u SLURM_GET_USER_ENV \
  SLURM_EXPORT_ENV=ALL sbatch --export=ALL nyu_grpo_originals_audit.sbatch
```

The CPU job extracts and certifies all reference suites, then rechecks the 200
already saved base/trained validation sources. It does not regenerate code,
update model weights, use a GPU, or overwrite historical results.

Outputs:

- `/scratch/vad6929/assembly-aware/grpo/original-examples-v2/manifest.json`
- `/scratch/vad6929/assembly-aware/grpo/validation/originals-recheck-JOBID/comparison_summary.json`

Output paths must be new. A rerun refuses to overwrite an existing suite.
Inspect all `needs_review` entries. Do not fabricate expected outputs for them.
The fixed exact-output comparator is the historical whitespace-normalized
comparator; tasks needing special judges or numeric tolerances need review.

## Superseded small pilot

Use [full training](README_GRPO_FULL_TRAINING.md) for the next experiment.
The following command remains available only to reproduce the small-pilot plan;
it is not the recommended next submission.

```bash
env -u SBATCH_EXPORT -u SBATCH_GET_USER_ENV -u SLURM_GET_USER_ENV \
  SLURM_EXPORT_ENV=ALL sbatch --export=ALL nyu_grpo_originals_train.sbatch
```

This starts from the pinned untrained 1.5B checkpoint, with fresh LoRA weights:
64 optimizer steps, 16 deterministically selected eligible training problems,
four completions per group, the existing KL coefficient and instruction reward.
It is a corrected pilot, not full-dataset final training. Both trainer and host
worker require the same completed suite hash and the same training-only IDs.
Missing suites cause an error; neither CLI falls back to first-example checks.
The former pilot job scripts therefore require updating before reuse.

Each candidate records its passed/total examples and the failing example.
A failure receives -1; passing all examples earns the existing instruction
reward, subject to the dataset runtime limit. There is no added token penalty
or new human-speedup gate. Keep reward parameters fixed while correcting this
test protocol so the changes can be interpreted separately.

Save new validation generations in a fresh directory using
`grpo_pilot_validation.py generate --validation-count 100` for base and trained,
then run `recheck_original_examples.py` against that directory and the same
suite. Do not use the legacy `evaluate` phase: it checks only the first example.
The recheck reports correctness/counts, not repeated runtime benchmarks.
Keep the final 100 evaluation problems out of reward tuning and model selection.

## Local verification

20 parser, reward, IPC and existing GRPO regression tests pass. The new regression
test confirms that passing example 1 and failing example 2 receives -1, and that
changed test files are rejected. Both new batch scripts pass shell syntax checks.
GPU training and complete human-reference execution require NYU and are not
claimed as local results.
