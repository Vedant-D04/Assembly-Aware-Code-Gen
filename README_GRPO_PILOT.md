# Sixteen step GRPO pilot

Completed results for this run and its 64-step follow-up are recorded in
[GRPO_RESULTS.md](GRPO_RESULTS.md) and [GRPO_RUN_LOG.json](GRPO_RUN_LOG.json).
For the 64-step equivalent, use `submit_grpo_pilot64.sh`,
`nyu_grpo_pilot64.sbatch` and `grpo_pilot64_config.json`. It retains the same
16 training and 20 validation IDs and saves checkpoints every 16 steps.
These commands create new runs; they do not resume the completed pilots.

Experiment: `instruction_kl_pilot16_v1`. This is a small pilot, not the full
544-problem training run. It starts from the original pinned Qwen checkpoint,
not the one-step smoke adapter. Training uses the same 16 deterministic
training problems; validation uses a fixed seed-42 sample of 20 of the 100
validation IDs. No final evaluation problems are used.

## Run

Upload `grpo_pilot_kit.zip` into `/home/vad6929/projects/Assembly-Aware-Code-Gen`:

```bash
cd "$HOME/projects/Assembly-Aware-Code-Gen"
python3 -m zipfile -e grpo_pilot_kit.zip .
bash submit_grpo_pilot.sh
```

The submission wrapper clears the inherited environment-retrieval settings as
in the successful LIBERO submission and exports the current environment. It
does not access the LIBERO container, overlay, datasets or code. Existing held
or running GRPO jobs are not cancelled by the wrapper; submit once.

The job requests one A100 and a two-hour wall-time cap (not a duration estimate).
It performs four sequential phases:

1. Generate one greedy solution for each of the 20 validation problems using
   the untrained base model.
2. Run 16 GRPO optimizer steps on the 16 training problems. Four sampled
   candidates per prompt; shuffled training order, seed 42.
3. Generate one solution on the same validation problems with the trained LoRA
   adapter. Same prompt, model revision, inference environment and token budget.
4. After the GPU model processes exit, compile and evaluate both sets using
   host GCC 11.5 and time passing programs against the human reference.

The brief CPU phases remain within the same allocation so one submission is
enough; this does hold the GPU idle during compilation and timing. The evaluator
does not fork from a loaded-model process.

## Frozen provisional settings

- Model: Qwen2.5-Coder-1.5B-Instruct,
  `2e1fd397ee46e1388853d2af2c993145b0f1098a`, BF16.
- LoRA rank 8, alpha 16, attention and MLP projections, zero dropout.
- Learning rate 1e-5, constant scheduler, batch 1/accumulation 4.
- Training generation: temperature 0.8/top-p 0.95, maximum 4096 new tokens.
- GRPOTrainer with DAPO loss reduction, group-scaled rewards, one iteration.
- Correctness failure, crash, timeout or invalid output: -1. Passing within
  the dataset's stated time limit: `1 + 0.5*tanh(log(I_human/I_candidate))`.
  Passing but measured beyond the limit: 0. Compiler timeout/worker failures
  abort instead of injecting invented rewards.
- KL beta 0.02; no explicit token penalty. Runtime is the dataset limit,
  not a human-relative nonregression constraint. Reward saturation is retained
  so this pilot tests the same objective as the working one-step check.
- Sample correctness only; generated tests are ignored.

These are explicit starting settings, not tuned optima. The 16-step and
20-validation-problem budgets are practical pilot choices. Neither dataset
is large enough to establish a final improvement. No full-dataset training
or final held-out evaluation is claimed.

## Outputs

Slurm log: `logs/grpo-pilot16-JOBID.out`.

Run root:
`/scratch/vad6929/assembly-aware/grpo/runs/pilot16-JOBID-r0/`
(restart suffix increases for automatic Slurm restarts).

- `training/checkpoint-4`, `checkpoint-8`, `checkpoint-12`, `checkpoint-16`:
  training checkpoints and optimizer state.
- `training/adapter/`: final LoRA adapter/tokenizer.
- `training/smoke_metadata.json`: training metadata and completion state; the
  filename is retained from the smoke runner, but its scope identifies a pilot.
- `ipc/` and `worker.log`: sampled completions, tokens, compiler outcomes and rewards.
- `validation/pilot_selection.json`: frozen training and validation IDs.
- `validation/base/`, `validation/trained/`: raw generations, extracted code,
  statuses, scores and measurements.
- `validation/comparison_summary.json`: sample-pass counts for all 20 per
  method, generated tokens and instruction changes on the explicitly matched
  passing cohort. Reports null efficiency metrics when the cohort is empty.
- `validation/evaluation_meta.json`: compiler, flags, weights and timing protocol.

Validation uses the original sample and the historical evaluator's doubled,
bounded timeout for sample checks, whereas training reward execution uses the
dataset's stated limit. Runtime results are descriptive human-relative runs,
not a paired statistical before/after speedup test. Note this scope difference
when interpreting outcomes. The main comparison is correctness and weighted
count; no required speedup is inferred from small native samples.

Existing smoke outputs and baseline results remain untouched. Artifacts go
outside the 15 GB overlay; it stays read-only. If the wall-time expires,
completed generations/checkpoints remain, but this all-phases launcher does
not automatically resume optimizer state. Inspect the checkpoint before
resubmission; do not blindly submit another pilot and call it a resume.

After completion, review sample-pass changes, matched instruction reductions,
reward variance, KL, gradient norms and token growth. Choose whether to expand
the training cohort or alter the reward using validation only. Keep the final
100-problem evaluation set reserved until settings are frozen.
