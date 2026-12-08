# Qwen1.5B Baseline on NYU

This is the first new-model experiment after the NYU reproduction check.
Starting checkpoint: **Qwen/Qwen2.5-Coder-1.5B-Instruct**, the official
instruction-tuned checkpoint, not the plain base model or CodeNet LoRA adapter.
Use this same pinned checkpoint as the starting policy for subsequent prompt,
iterative-optimisation and RL comparisons unless the experiment is explicitly
redesigned. No RL training is implemented by these files.

## Scope

- One greedy generation per selected problem; bf16 by default, not quantised.
- `--prompt-mode standard` uses correctness-only instructions.
- `--prompt-mode assembly-aware` adds compiler/count objectives and weights.
- Exactly **one original dataset sample** per problem. The first public test
  must point to `input.txt` and `output.txt`; extra public and all private
  generated tests are excluded before evaluation.
- A separate native-only index is saved in each run. The historical index and
  generated test files are not altered or removed.
- Eligibility is the intersection of the prepared index and human weighted
  summary: currently 746 problems. It is **not** filtered to the 313 old Qwen14B
  successes. Existing train/eval assignments are preserved; `--split` can limit
  the cohort, without inventing new splits.
- Sources are compiled with the shared C++17/GCC `-O3` flags. Weighted counts
  use the same scorer and 1/3/10 scheme as earlier experiments. Counts are
  calculated only after the original sample passes.
- Human references are selected from the minimum-count Jackal audit and are
  recompiled, sample-checked and rescored under the current toolchain. They are
  not claimed to be the fastest or minimum-count humans on NYU.
- Generation seconds and output tokens are recorded. Compiled-program runtime
  must be measured separately in a CPU-only process without the loaded GPU
  model, not inferred from generation time or static count.
- Status `sample_pass` means sample passing, not full functional correctness.
  Do not compare its rate directly with the old 14B rate based on 20 tests as
  evidence of model strength; those are different evaluation protocols.

## Files to Upload

Put these in your NYU project checkout:

```text
step2_qwen15b_baseline.py
nyu_run.sh
nyu_qwen15b.sbatch
README_QWEN15B_BASELINE.md
```

The existing `step2_qwen14b_baseline.py` and `step1c_weighted_asm.py` must also
be present; they provide the tested extraction/evaluation helpers and scorer.
The launch kit includes copies to avoid missing dependencies.

The overlay and Python libraries were already installed. Do not recreate the
overlay, install another environment or modify its contents for this run.

## CPU Preflight

Run from the normal Code Server terminal, outside an existing Singularity shell:

```bash
cd "$HOME/projects/Assembly-Aware-Code-Gen"
bash nyu_run.sh python step2_qwen15b_baseline.py --sample 10 --seed 42 --preflight
```

This checks statements, original tests, selected human sources and the compiler,
without importing PyTorch or downloading a model. No GPU required. It also
prints the trial cohort. No original tests are executed by preflight itself.

## Check Partition Limits

```bash
sinfo -p c12m85-a100-1 -o "%P %l %a"
```

The supplied batch file requests **one A100, 4 CPUs, 24 GB host RAM and one hour**.
It uses `--gres=gpu:a100:1`, the request form accepted by the course cluster's
submission validation; the earlier `--gpus=1` form was rejected. The observed
test-only response selected 12 processors, so the site may expand the CPU
allocation beyond the requested four.
Confirm those requests fit the course's partition/account policy. A queued job
has not yet started; once running it consumes the allocated GPU time, including
time spent downloading or compiling.

## Submit the Ten-Problem Trial

```bash
mkdir -p logs
sbatch nyu_qwen15b.sbatch
```

The log directory must exist before submission because Slurm opens it before
the job script runs. No need to launch a separate GPU Jupyter session. Submit
once; do not repeatedly submit duplicate jobs against the same output folder.

```bash
squeue -u "$USER"
tail -f logs/qwen15b-JOBID.out
```

Replace `JOBID` with the number returned by `sbatch`. Ctrl+C stops log watching,
not the submitted job. Closing Code Server does not cancel the independent job.
`scancel JOBID` explicitly cancels it. The first job downloads the model to
`/scratch/<NetID>/assembly-aware/cache/huggingface`, outside the 15 GB overlay.
Model weights are not part of the transferred dataset and are not committed.
Scratch quota/retention still needs to be confirmed with course staff.

## Resume and Expand

Committed problem results are atomic and skipped with `--resume`, including
failures. If the job expires during generation/evaluation of one problem, only
that uncommitted problem needs retrying; this is not a model checkpoint resume.

After reviewing the trial, submit the full cohort with the **same configuration**:

```bash
sbatch nyu_qwen15b.sbatch --seed 42 --prompt-mode standard --resume
```

Omitting `--sample` selects all eligible problems and reuses the ten completed
attempts. Outputs default to `data/qwen15b_standard/`. Extend wall time only
after confirming the partition limit; otherwise resubmit with resume. For
example, `sbatch --time=02:00:00 ...` overrides the script's limit if permitted.

For the second prompt arm, first take the revision from the standard run:

```bash
python3 -c 'import json; print(json.load(open("data/qwen15b_standard/run_meta.json"))["base_sha"])'
```

Then use that exact revision and the same seed/budget/precision:

```bash
sbatch nyu_qwen15b.sbatch --sample 10 --seed 42 \
  --prompt-mode assembly-aware --revision EXACT_SHA --resume
```

Replace `EXACT_SHA` with the printed value. The second arm writes separately to
`data/qwen15b_assembly_aware/`. A cached model does not guarantee `main` still
points to the same revision, so pin it explicitly for a controlled comparison.

## Outputs and Safeguards

`run_meta.json` freezes model SHA, software/helper versions, native-test/human
source hashes, flags, weights, split filter and generation settings. Resume
rejects changes. The sample size may expand without changing the experiment;
`latest_selection.json` records the current selected IDs and execution host/GPU.

Each `problems/pXXXXX/` saves the prompt, raw response, extracted source,
human-reference evaluation and final result. Incorrect generations and compiler
errors remain for analysis. Context-limit and out-of-memory attempts are
recorded rather than silently regenerated. A directory lock prevents concurrent
writers; standard and assembly-aware arms have separate output folders.

`summary.json` and `comparison.csv` update after each result, preserving
per-split statistics and the number of pending problems. `native_index.jsonl`
contains original problem content and is excluded from Git. Historical results
are never relabelled as a 1.5B result. Native-sample passing can be overfit and
is a weak reward; disclose that limitation in all training/evaluation claims.

## Attribution

The official model card identifies Apache-2.0 licensing:
https://huggingface.co/Qwen/Qwen2.5-Coder-1.5B-Instruct
and links to its LICENSE. Cite the Qwen2.5-Coder Technical Report and Project
CodeNet; see `THIRD_PARTY_NOTICES.md` and `references.bib`. No model weights or
original dataset material are bundled in this launch kit.
