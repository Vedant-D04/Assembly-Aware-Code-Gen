# One step GRPO smoke run

This is the first check on the real Qwen1.5B policy using the separate GRPO
overlay. It requests one A100 and performs one optimizer step, saving a LoRA
adapter and diagnostics separately from all baseline models and results.
The CPU environment smoke test does not replace this GPU check.

Upload/extract `grpo_one_step_kit.zip` into the project root, then submit from
the normal OOD terminal:

```bash
cd "$HOME/projects/Assembly-Aware-Code-Gen"
python3 -m zipfile -e grpo_one_step_kit.zip .
mkdir -p logs
sbatch --export=ALL nyu_grpo_smoke.sbatch
```

Prerequisites: the successful `overlay-grpo.ext3` setup and `nyu_grpo_run.sh`,
the extracted `grpo_inputs/` dataset, and the course account/A100 allocation.
Use no concurrent writable mounts of the GRPO overlay. It is mounted read-only
by this run. The original baseline overlay is not modified.

## Exact smoke configuration

- Starting model: Qwen2.5-Coder-1.5B-Instruct at
  `2e1fd397ee46e1388853d2af2c993145b0f1098a`; BF16, SDPA.
- Same 16 deterministic training IDs, excluding the three failed references.
  The training data is not shuffled in this one-step plumbing test: it starts
  with the first selected problem. This is not representative evaluation.
- TRL 0.23.1 GRPOTrainer; 4 sampled completions per prompt, temperature 0.8,
  top-p 0.95, maximum 4096 new tokens, no prompt truncation.
- Batch size 1, gradient accumulation 4, one optimizer step, learning rate
  1e-5, constant scheduler. Gradient checkpointing enabled.
- LoRA rank 8, alpha 16, zero dropout, attention and MLP projection modules.
- KL beta 0.02 against the frozen starting policy via PEFT adapter disabling.
  It is a provisional smoke-test setting, not a validated optimum.
- Group-normalised advantages; TRL's DAPO loss reduction (its default), a
  GRPO variant. There is no explicit output-length penalty; record this loss
  choice so later comparisons do not silently change it.

These choices test the pipeline; do not describe one step as a completed
research training run or the best hyperparameters.

## Reward and host worker

A separate, small host Python process uses the audited Red Hat GCC 11.5;
generated programs are never launched directly from the loaded-model process.
Worker and trainer are pinned to disjoint allowed CPU sets on the same node.
The container exchanges requests/replies through a unique per-job scratch
directory. The worker validates data and recomputes all 16 human reference
scores before reporting ready. Each request must contain selected training IDs.

Compilation failure, wrong sample output, crash or candidate timeout: -1.
For sample-passing candidates within the dataset's stated time limit:

`R = 1 + 0.5 * tanh(log(I_human / I_candidate))`.

A sample-passing run observed above that limit receives 0. A program killed
at the deadline cannot be established correct, so receives -1. Compilation
timeouts and worker/metadata/infrastructure faults abort training rather than
injecting invented rewards. This generous runtime safety constraint is not
human-runtime nonregression and does not require speedup. No token penalty
is added. KL is handled in the trainer loss, not subtracted twice.

Only the original sample is used; sample passing does not prove general
correctness. The reward's tanh saturation is retained for this API check;
its effect should be assessed before choosing final reward settings.

## Records and interpretation

Slurm log: `logs/grpo-one-step-JOBID.out`.

Run root: `/scratch/vad6929/assembly-aware/grpo/runs/smoke-JOBID/`.

- `worker.log`: host worker diagnostics and scored reward batches.
- `ipc/`: immutable rollout request/reply pairs with raw completions, input/
  output token counts, candidate status, scores and single-run timing.
- `training/smoke_metadata.json`: model/data/compiler provenance, configuration,
  versions, trainable parameter count, peak GPU memory, completion status and
  whether adapter parameters actually changed.
- `training/checkpoint-1/`: trainer checkpoint including optimizer state.
- `training/adapter/`: final adapter and tokenizer, not a merged base checkpoint.

An all-failing reward group can produce zero task advantage; therefore even
a successful optimizer step may leave adapters unchanged. The script reports
that explicitly. A completed smoke job establishes the training pipeline's
operation, not improved correctness or efficiency. Next is a longer pilot with
validation, checkpoint/resume checks and agreed, logged reward settings.
