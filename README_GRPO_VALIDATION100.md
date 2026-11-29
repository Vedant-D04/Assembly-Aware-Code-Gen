# Full validation of the saved 64 step adapter

This is inference and evaluation only. It does not train a model, update
weights or use the final evaluation split. The checkpoint is fixed before
the run: the final adapter from pilot job 43513.

```bash
cd "$HOME/projects/Assembly-Aware-Code-Gen"
python3 -m zipfile -e grpo_validation100_kit.zip .
bash submit_grpo_validation100.sh
```

The wrapper uses the successful explicit Slurm environment settings. The job
requests one A100 with a two-hour wall-time cap, not a duration estimate.
It uses the existing read-only GRPO overlay and requires no installations.

## What runs

1. Preflight validates the transferred data, human source/sample hashes, split
   membership and saved adapter files without importing the model libraries.
2. Generate 100 fresh greedy answers with untrained Qwen1.5B.
3. Generate 100 answers using the same base model plus the saved adapter.
4. After both GPU processes exit, host GCC 11.5 compiles and evaluates the
   answers, including repeated human-relative runtime measurements for passes.

Both arms use the same pinned model revision, standard prompt, BF16, SDPA,
4096-token cap, libraries and original sample inputs. Old pilot results remain
untouched; the 20 old validation generations are not copied or relabelled.
Fresh generation makes the full comparison independently reproducible under
one consistent protocol.

The CPU phases remain inside the same allocation and briefly hold the GPU
idle. Compiler evaluation runs in the host, not the Ubuntu container, and is
not forked from a loaded GPU-model process.

## Paths

Adapter:
`/scratch/vad6929/assembly-aware/grpo/runs/pilot64-43513-r0/training/adapter`

New output:
`/scratch/vad6929/assembly-aware/grpo/validation/val100-pilot64-43513-v1/`

Log: `logs/grpo-val100-JOBID.out`.

The output includes base/trained generations, prompts, extracted sources,
per-problem evaluation records, raw runtime measurements, metadata and
`comparison_summary.json`. That summary reports each arm's sample-pass count
out of 100, generated tokens and instruction reductions on matched passes.
Null instruction reductions mean no shared passing cohort, not zero change.

Only original samples are used. Sample passing is not general correctness.
Runtime is descriptive and includes process startup/I/O; separately measured
human-relative runs are not a paired statistical before/after speedup test.
This is validation evidence used for model/settings decisions, not final
held-out evaluation. The model was still trained on 16 problems only.

## Recovery

Generation skips committed attempts, including failures. If interrupted,
resubmit the same script after checking that the previous job is inactive.
The configuration/source hashes must remain unchanged for generation resume.
A lock prevents simultaneous generation/evaluation writers to this output.
CPU evaluation may rerun and replace partial measurements within this new
validation folder; it never changes the old pilot runs. Do not resubmit a
completed evaluation blindly. No training checkpoint resume is involved.
