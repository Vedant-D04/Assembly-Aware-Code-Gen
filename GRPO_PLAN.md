# First GRPO experiment plan

Historical initial plan. Updated 2026-11-25: diagnostic, environment setup,
one-step smoke and 16-/64-step pilots have completed. See
[GRPO_RESULTS.md](GRPO_RESULTS.md) and [GRPO_RUN_LOG.json](GRPO_RUN_LOG.json)
for current status and actual settings. The unresolved choices below describe
the initial planning stage; they are not instructions to redo completed work.
Actual pilots use the dataset time limit and KL beta 0.02, with no token penalty.

Goal: reduce weighted static assembly instruction count while preserving
original-sample correctness and acceptable runtime. Runtime improvement is
not required. Token use is recorded; the first experiment has no explicit
length penalty. KL regularisation controls policy drift, not token cost.

## Shared starting point

- Model: `Qwen/Qwen2.5-Coder-1.5B-Instruct` at
  `2e1fd397ee46e1388853d2af2c993145b0f1098a`, BF16.
- Use the handoff's 547/100/100 problem splits unchanged. Exclude training
  IDs `p02431`, `p02437`, `p02802` from human-relative rewards: 544 eligible
  training problems. Save exclusions separately; do not rewrite the split.
- Use the standard prompt recorded in the handoff as the policy prompt.
- Reference: audited, sample-passing human source for each problem. These
  minimise historical weighted cost among the selected references; they are
  not fastest-human runtime references.
- Flags: `-std=c++17 -O3 -fno-asynchronous-unwind-tables`.
- Weights: default 1, multiply 3, divide 10. Use the same scorer implementation.
- Original `input.txt` / `output.txt` only. The index still lists generated
  tests; the evaluator must explicitly ignore them.
- Training uses only training IDs. Validation selects settings/checkpoints;
  final evaluation remains reserved until settings are frozen. Current split
  disjointness does not establish absence of historical pilot exposure.

## 1 Check our HPC environment

The handoff records Red Hat GCC 11.5.0, target `x86_64-redhat-linux`, PyTorch
`2.11.0+cu128`, Transformers `4.57.6`, Accelerate `1.16.0`, and Hub `0.36.2`.
Our older overlay records Ubuntu GCC 11.4.0 and PyTorch `2.5.1+cu121`.
These are saved records, not a fresh HPC inspection.

Inspect our current environment and agree on a common compiler/runtime with
the other experiment stream. Prefer matching the handoff toolchain. If we
choose a different compiler, recompile and rescore human references and
comparison outputs, keeping the new measurements separate. Record Python,
all training dependency versions, GPU/driver, compiler, flags and hashes.
Choose a mutually compatible, pinned TRL/PEFT stack before installation;
do not upgrade the existing baseline overlay in place.

## 2 Calibrate the reward without updating weights

Proposed small diagnostic budget, not tuned settings:

- Deterministically select 16 of the 544 eligible training problems, seed 42.
- Generate 4 independently sampled candidates per problem, maximum 4096 new
  tokens each. Proposed sampling: temperature 0.8, top-p 0.95. These differ
  intentionally from greedy baseline evaluation and must be recorded.
- Retain all outputs, compiler diagnostics, sample outcomes, weighted counts,
  generated tokens, generation time and truncation flags.
- Benchmark passing candidates against the same problem's human reference
  using randomised paired order, CPU affinity, 3 warmups and 25 repeats.
  Use a separate small CPU evaluator process; do not fork timed programs
  directly from the loaded-model Python process. Run timings sequentially,
  not concurrently with compilation or other timed candidates. Record CPU
  sharing and candidate/reference timing variability.
- Inspect the resulting candidate/human time ratios and measurement noise.
  Propose and justify a runtime allowance, test reward sensitivity to it, then
  freeze it before the training pilot. Do not treat an overlapping confidence
  interval as proof of equivalent runtime or invent an automatic 10% margin.
  Do not derive the allowance from the held-out evaluation split.

## 3 First reward configuration

Experiment ID: `instruction_kl_v1`. This is a draft registration, not a
validated or launch-ready configuration.

```text
R = -1                                  if compilation/sample execution fails
R =  0                                  if sample passes but runtime is unacceptable
R =  1 + alpha * tanh(log(I_human / I_candidate))
                                         if sample passes and runtime is acceptable
```

Start with `alpha = 0.5` as an experimental choice: eligible passing rewards
are between 0.5 and 1.5. Equal instruction counts give 1; fewer instructions
increase reward. Runtime is a gate, not a speedup bonus. Invalid or zero
instruction scores must be diagnosed rather than used in a log ratio.

The runtime allowance and treatment of inconclusive timing are unresolved:
calibration must define both explicitly before launch. Missing reference data,
compiler/tool failures, scheduler interruptions and evaluator failures are
infrastructure errors, not model mistakes; skip/retry them rather than assigning
an incorrectness reward. A genuine candidate timeout is a model failure.

No explicit token penalty in this first configuration. Log input/output token
counts, total inference tokens and budget hits. A later explicit length penalty
can be compared while keeping other settings fixed.

Apply KL regularisation through the trainer loss against the frozen starting
policy; do not subtract a second KL term in this scalar reward. The coefficient
`beta` is deliberately not selected yet: record a justified pilot value and
the trainer's exact KL definition before training. Monitor KL and sample-pass
rate to decide whether it needs adjustment. Do not present defaults as tuned.

## 4 Pilot and validation

Before training, inspect rewards for the saved candidate groups. Verify that
failures rank below sample-passing outputs, instruction reductions improve
eligible rewards, and timing noise does not dominate rankings. Record the
fraction of groups with different rewards: all-equal groups provide no
relative reward advantage. If feedback is too sparse, discuss a correctness
warm-up or revised gate before scaling; do not silently change the objective.

Choose and register a small optimizer-step budget, LoRA/full-training choice,
learning rate, batch/accumulation settings, generation settings, KL coefficient
and checkpoint cadence after a one-step memory/gradient check on the A100.
The pilot should exercise training, validation, saving and resume before a
longer run. No GPU-hour estimate is established yet.

Evaluate checkpoints with the same greedy generation protocol and validation
IDs as the non-RL methods. Report sample-pass rate on all selected problems;
compare instruction counts/runtime on explicitly matched passing cohorts and
report their sizes. Track tokens and runtime uncertainty. Select a checkpoint
using validation only, then freeze settings for the final 100 evaluation IDs.

## Parallel experiment log

Use `grpo_experiments.json` as the configuration registry. Publish the entry
to GitHub before launching so both streams can see it. Each entry needs the
reward formula, runtime allowance, alpha, token penalty, KL beta, training
settings, seed, shared input hashes, code revision, status and result paths.
Keep large datasets, model weights, checkpoints and prompt files outside Git.
Avoid accidental duplicate settings; deliberate repeats should be labelled
with their seed and purpose. Compare runs on the same validation protocol.

## Immediate next action

Open a CPU OOD session, inspect the current compiler/environment and upload
the handoff if it is not already in our NYU account. Then prepare the diagnostic
candidate/evaluator runner. This document and the registry do not implement
GRPO or submit any HPC job.
