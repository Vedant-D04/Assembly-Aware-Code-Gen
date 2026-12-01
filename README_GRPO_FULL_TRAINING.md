# Train on all 538 eligible problems

Prepared 2026-11-30; results recorded 2026-12-01. NYU job **48213 completed** in
7h06m52s with all 538 training problems covered and 2,152 candidates scored.
Final validation: base 10/100 passes, trained 9/100; mean count reduction 33.55%
and median 35.62% on eight matched passing problems only. See
[the results and limitations](GRPO_RESULTS.md). The instructions below document
the experiment and start a fresh run if submitted again; they are not a request
to rerun the completed job.

## Verified remote prerequisites

User-pasted output from NYU job **47449**, completed in 7m07s with exit 0:

- 738/747 human-reference original-example suites ready; 9 need review.
- All **538** eligible training problems can be used for human-relative rewards.
- Rechecking the old validation generations on all originals gives base 10/100
  and previously trained 9/100 passes. These replace neither the historical
  first-example records nor a future final evaluation.

The nine review cases are excluded by suite status; their complete identities
and reasons are in the remote manifest and have not been copied locally.

## Experiment

| Setting | Value |
|---|---|
| Model | Qwen/Qwen2.5-Coder-1.5B-Instruct, pinned existing revision |
| Initialization | Original base, fresh LoRA; old pilot weights not loaded |
| Training data | Every ready training entry, expected 538; shuffled seed 42 |
| Duration | One epoch, expected 538 optimizer updates |
| Rollouts | Four per problem, expected 2,152 completions |
| Correctness | Every audited original example must pass |
| Reward on any example failure | -1 |
| Reward on eligible pass | `1 + 0.5*tanh(log(I_human/I_candidate))` |
| Runtime condition | Dataset time limit per example, not a human-speedup gate |
| Instruction weights | Default 1, multiply 3, divide 10 |
| KL coefficient | 0.02, unchanged from pilots |
| Explicit length penalty | None; KL is not a token-count penalty |
| LoRA | Rank 8, alpha 16; unchanged target layers |
| Learning rate | 1e-5, unchanged |
| Checkpoints | Every 100 updates, retained through the end |
| Validation | Steps 200, 400 and final, each on all 100 validation problems |
| Final evaluation split | Not used |
| Hardware | One A100 40GB; 12-hour job limit, not a completion-time estimate |

These sampler settings are based on the pinned
[TRL 0.23.1 sampler implementation](https://github.com/huggingface/trl/blob/v0.23.1/trl/trainer/grpo_trainer.py#L597-L630).
The job verifies the actual dataloader length before training. Completion also
requires coverage of every selected problem, exactly 538 updates and 2,152
scored candidates for one epoch. Missing/repeated coverage cannot silently be
reported as a completed one-pass experiment.

The reward and learning settings are held fixed while broadening training and
correcting the test protocol. Improvement is not guaranteed. Four all-failing
rollouts still have no within-group reward signal; logs retain these failures.

## Upload, preflight, submit

Upload `grpo_full538_kit.zip` into
`/home/vad6929/projects/Assembly-Aware-Code-Gen`. In an ordinary NYU host terminal:

```bash
cd "$HOME/projects/Assembly-Aware-Code-Gen"
python3 -m zipfile -e grpo_full538_kit.zip .
mkdir -p logs
python3 grpo_tools/grpo_full_training.py preflight \
  --dataset-root grpo_inputs \
  --example-suite /scratch/vad6929/assembly-aware/grpo/original-examples-v2/manifest.json
```

Preflight verifies the current suite files and separate training/validation
membership. It needs neither a GPU nor a model download. If it succeeds:

```bash
env -u SBATCH_EXPORT -u SBATCH_GET_USER_ENV -u SLURM_GET_USER_ENV \
  SLURM_EXPORT_ENV=ALL sbatch --export=ALL nyu_grpo_full.sbatch
```

The job recompiles and checks all 538 human references on the host, then runs
GRPO through the existing read-only GRPO overlay with GPU access. This can take
several minutes before training begins. It prints reference progress every 25
problems. It does not install packages or alter either environment overlay.

After training exits, validation generates one fresh greedy base solution per
validation problem and one for each checkpoint. Base generations are reused
across checkpoint comparisons through links. Each GPU process exits before
the host compiles/checks its saved sources. This stage assesses correctness and
static instruction counts, not repeated runtime speedup.

## Paths and monitoring

```bash
squeue -j JOBID
tail -n 40 logs/grpo-full538-JOBID.out
sacct -j JOBID --format=JobID,State,Elapsed,ExitCode
```

Run root:
`/scratch/vad6929/assembly-aware/grpo/runs/full538-JOBID-r0/`

- `training/coverage.json`: how many distinct training problems were scored.
- `training/smoke_metadata.json`: legacy filename; records the actual full-run
  scope, selected IDs, optimizer state metrics and suite hash.
- `training/checkpoint-100/`, etc.: intermediate trainer checkpoints.
- `training/adapter/`: final LoRA adapter and tokenizer.
- `worker.log`, `ipc/`: per-candidate correctness, rewards and requests.
- `validation_checkpoints/checkpoint_summary.json`: checkpoint pass/fail
  counts, gained/lost passing problems, and instruction reduction on matched
  problems passing every example.

Checkpoints help preserve work if a walltime limit is reached, but automatic
optimizer-state resume is **not implemented or GPU-validated in this package**.
Do not resubmit and assume continuity: a new submission starts a fresh run.
If training completes but validation is interrupted, saved models remain;
recover validation from them rather than training again. The validation
orchestrator currently requires a new output folder and does not automatically
resume a partially generated checkpoint-comparison directory.

Select settings using validation pass rate alongside conditional instruction
reductions; a large reduction on a small surviving subset is not overall
improvement. Passing all examples remains weaker than hidden-test correctness.

## Verification limits

Local stdlib regression tests cover complete data selection, rejection of
missing/repeated coverage, split mismatches, second-example failures and paired
comparison denominators. Shell scripts are syntax checked. Real dataloader
length, epoch completion, GPU memory and checkpoint generation are checked by
the NYU job; they cannot be verified on this Mac without the training stack.
