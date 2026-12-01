# Supervised correctness warm-up on human solutions

NYU job 50544 stopped at tokenization on p02413, before loading model weights
or training. The retry package uses character offsets from a single encoding
of the full conversation to assign loss labels. An offset that crosses into
only leading solution whitespace is masked. A coverage check requires every
non-whitespace character in the solution to remain supervised.

## Results from NYU job 50570

The tokenizer check passed all 538 references and masked boundary whitespace
on two. Training completed 405 optimizer updates in 10m30s, with all 538
references covered in each of three epochs. All four generation arms were
evaluated on the same 100 validation problems using every original example.

| Model | Passed all original examples | Shared passes with base | Mean weighted-count reduction on shared passes |
|---|---:|---:|---:|
| Base | 10/100 | — | — |
| Epoch 1 | 10/100 | 6 | 61.27% |
| Epoch 2 | 9/100 | 6 | 59.55% |
| Epoch 3 | 10/100 | 7 | 52.92% |

Epoch 3 reduced compile errors from 32 to 22. Compiled solutions that failed
the examples rose from 58 to 68, leaving the all-example pass count at 10.
Each epoch's instruction figures use its own small group of shared passes.
The SFT outputs still need the cleanup comparison before attributing savings
beyond output handling. Checkpoint selection for GRPO is open.

The sampling pilot compares base 1.5B and epoch 3 on the same 20 validation
problems selected with seed 42. Each model gets four attempts per problem with
temperature 0.8 and top-p 0.95. The pilot reports how many problems produce at
least one pass and how many produce a mix of passes and failures. All generated
solutions are checked against the audited original examples.

Job 50667 completed the pilot. The base passed 14/80 attempts, covered 5/20
problems with at least one pass, and had 3/20 mixed pass/fail groups. Epoch 3
passed 6/80 attempts, covered 2/20 problems, and had 2/20 mixed groups. Both
covered p02256 and p03631. Only the base covered p00836, p00946, and p03501.
Each model had 31 compile errors. On this sample, epoch 3 supplied fewer
passing candidates for GRPO. The base had four groups with different weighted
assembly counts among passing programs, compared with two for epoch 3. These
counts were measured before newline-preserving output cleanup. Rechecking these
six groups left three base gaps and two SFT gaps. The base spreads were
13 weighted instructions on p02256, 1 on p03501, and 32 on p03631. The p00946
counts tied after cleanup. These are residual static count differences among
example-passing programs. Source inspection would be needed to identify the
cause of each gap.

Upload `nyu_sft_sampling_pilot.zip` to the NYU repository folder and run:

```bash
cd "$HOME/projects/Assembly-Aware-Code-Gen" &&
python3 -m zipfile -e nyu_sft_sampling_pilot.zip . &&
mkdir -p logs &&
env -u SBATCH_EXPORT -u SBATCH_GET_USER_ENV -u SLURM_GET_USER_ENV \
  SLURM_EXPORT_ENV=ALL sbatch --export=ALL nyu_sft_sampling_pilot.sbatch
```

The job saves `summary.json` under
`/scratch/vad6929/assembly-aware/sft/pilots/sample20-JOBID-r0/`.

## What this experiment does

Start from the pinned original `Qwen/Qwen2.5-Coder-1.5B-Instruct`, with fresh
LoRA weights. Each of the 538 eligible training problems is paired with its
existing audited accepted human reference, one solution per problem. These are
the transferred reference solutions, not all CodeNet submissions. References
must still match their audited hashes and ready original-example suites.

The model sees the full statement, constraints and original examples. During
supervised learning, the correct human program is the target answer. Loss is
computed only on the assistant solution and its closing tokens: the problem
statement stays visible through attention, but its tokens and padding do not
contribute to the loss. Real answer-end tokens remain supervised even if their
token ID is also used for padding.

Nothing is packed across problems, silently truncated or silently dropped.
The full prompt plus full solution must fit the model context. The run stops
and identifies the problem if a sequence is too long or the chat boundary
cannot be safely masked.

There is **no GRPO, reward function, KL penalty or efficiency bonus** in this
warm-up. No generated tests or held-out human solutions become training targets.
The 100 validation problems are used only for model evaluation/checkpoint
selection. The final 100 evaluation problems remain untouched by model training
and generation; verifying dataset integrity is not evaluation on them.

## Configuration and checkpoint comparison

- Three epochs over all 538 training references, with a checkpoint after each.
- LoRA rank 8, alpha 16, no dropout; same target layers as the earlier GRPO.
- BF16, batch size 1, gradient accumulation 4, non-reentrant checkpointing.
- Initial learning rate 2e-5, cosine schedule, 5% warm-up, seed 42.
- Expected 135 optimizer updates per epoch, 405 total; actual counts recorded.
- All 538 references should appear once in each epoch: 1,614 collated examples.
- First-update finite/nonzero gradient check and final adapter-change check.
- One A100 40GB; eight-hour walltime ceiling, not an estimated duration.

These are initial experimental settings, not literature-proven optimal values.
Three epochs allow a small duration comparison instead of assuming that more
training is better. The pinned Trainer's handling of the last accumulated batch
is documented in its [source](https://github.com/huggingface/transformers/blob/v4.57.6/src/transformers/trainer.py#L5183).
Coverage is checked with collated problem IDs and completion of the requested
epochs; it does not establish that the model learned every reference.

After training, generate a fresh greedy base solution on each of the 100
validation problems, then generate with each of the three SFT checkpoints.
Use the same prompt, model revision, generation settings and certified original
examples for every comparison. All generation processes exit before their
host-side compilation and example checking. Repeated runtime benchmarking is
not performed; static counts and generated tokens are diagnostic here.

Choose checkpoints by validation correctness first, examining gained/lost
problems. The script reports all three and does not automatically declare the
latest epoch best. Small validation differences are uncertain. If SFT does not
improve the starting policy, do not automatically proceed to more GRPO.

## Upload and submit

Upload `nyu_sft_warmup_kit_v2.zip` into the NYU repository folder. From an ordinary
host terminal, outside Singularity:

```bash
cd "$HOME/projects/Assembly-Aware-Code-Gen"
python3 -m zipfile -e nyu_sft_warmup_kit_v2.zip .
mkdir -p logs

check_dir=$(mktemp -d /scratch/vad6929/assembly-aware/sft-tokenize.XXXXXX) &&
bash nyu_grpo_run.sh python -u grpo_tools/sft_warmup.py tokenize-check \
  --dataset-root "$PWD/grpo_inputs" \
  --example-suite /scratch/vad6929/assembly-aware/grpo/original-examples-v2/manifest.json \
  --output "$check_dir/audit" &&
env -u SBATCH_EXPORT -u SBATCH_GET_USER_ENV -u SLURM_GET_USER_ENV \
  SLURM_EXPORT_ENV=ALL sbatch --export=ALL nyu_sft_warmup.sbatch
```

The CPU check verifies source and sample hashes, split membership, and loss
labels for all 538 references with the pinned tokenizer and model config.
The shell submits the GPU job only after the check succeeds. The job still
verifies the host compiler and repeats tokenization before loading model weights.

The batch job uses the existing `nyu_grpo_run.sh` and read-only GRPO overlay.
No pip/Conda installation, environment upgrade or model-family change is needed.
It verifies the known Torch/Transformers/Accelerate/PEFT/Datasets versions.

## Files and outputs

| File | Purpose |
|---|---|
| `sft_data.py` | Training-only reference selection, chat masking, padding and coverage checks |
| `sft_warmup.py` | Preflight, actual LoRA supervised training, greedy generation and checkpoint validation |
| `sft_human538_config.json` | Initial experiment registration, including explicit exclusions and settings |
| `nyu_sft_warmup.sbatch` | One-GPU job using the existing container/overlay |
| `test_sft_data.py` | Regression checks for masking, end tokens, coverage and split isolation |

Shared helper scripts are included in the kit so upload does not require a new
dependency installation. The existing GRPO reward design is not changed.

```bash
squeue -j JOBID
tail -n 40 logs/sft-human538-JOBID.out
sacct -j JOBID --format=JobID,State,Elapsed,ExitCode
```

Run root:
`/scratch/vad6929/assembly-aware/sft/runs/human538-JOBID-r0/`

- `training/tokenization_audit.json`: all 538 IDs, reference hashes, full lengths,
  supervised/prompt lengths and original-example counts.
- `training/coverage.json`: cumulative per-problem collated counts by epoch.
- `training/sft_metadata.json`: config, environment, completion status, final
  coverage, adapter-change check and actual step/epoch totals.
- `training/checkpoint-*/`: epoch checkpoints; expected steps 135, 270 and 405.
- `training/adapter/`: final SFT adapter; checkpoint selection may favor an earlier epoch.
- `validation_checkpoints/sft_comparison_summary.json`: all three before/after
  comparisons, with `trained` denoting SFT rather than GRPO.

Old GRPO outputs remain at their original paths. A new submission creates a
new SFT run. Automatic optimizer-state resume is not implemented or validated;
do not resubmit and assume continuity. Epoch checkpoints preserve completed
weights. If validation is interrupted, retain the trained checkpoints rather
than retraining; the orchestrator currently requires a fresh validation folder.
Data-bearing outputs and checkpoints stay outside Git.

## Verification and limitations

The local tests check that statements are not loss targets, full answers and
end tokens are supervised, padding is ignored, context/boundary mismatches stop
the run, only eligible training references are selected, and every problem is
accounted for in each requested epoch. Shell and Python syntax checks are run.
GPU memory, real tokenizer boundaries, Trainer execution and generation must
be verified by the actual NYU job; local stdlib tests are not GPU training.

Passing all original examples remains weaker than correctness on unseen inputs.
Only 538 target programs are available here, so memorization and overfitting are
real possibilities. SFT is a tested experimental direction, not a promised
correctness improvement. Keep it as a separate baseline before later reward
comparisons, as discussed in the literature review.
