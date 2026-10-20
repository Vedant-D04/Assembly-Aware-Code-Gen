# Qwen2.5-Coder-14B-Instruct baseline

Model: [Qwen/Qwen2.5-Coder-14B-Instruct](https://huggingface.co/Qwen/Qwen2.5-Coder-14B-Instruct).
This is the official instruction-tuned coding model, without the third-party
CodeNet adapter. It is already trained; this script evaluates it without further
training. A larger model may improve correctness on your cohort, but that is a
hypothesis to measure, not a guarantee.

The separate script keeps your existing 7B run intact. It gives one greedy
attempt per problem with the same correctness-only prompt, 4,096-new-token
budget, sample selection, tests, compiler flags, and weighted assembly scorer.
Default results: `data/qwen14b_baseline/`.

## Upload from your Mac

```bash
rsync -avz /Users/vedantdesai/Desktop/efficient_ai_project/{step2_qwen14b_baseline.py,step1c_weighted_asm.py,requirements_qwen14b_baseline.txt,README_QWEN14B_BASELINE.md} desabh@jackal.luddy.indiana.edu:~/Vedant-projects/efficient_ai_project/
```

## Server setup and GPU

```bash
cd ~/Vedant-projects/efficient_ai_project
python3 -m pip install -r requirements_qwen14b_baseline.txt
nvidia-smi
```

CUDA is required. All model weights load on the first visible GPU (`cuda:0`),
with no CPU or disk offloading. `CUDA_VISIBLE_DEVICES` selects the GPU if needed.
The C++ compiler and correctness tests run on the CPU. Use a free allocated GPU;
avoid running this alongside the 7B model on the same GPU unless memory permits.

Default precision is bf16. The model's approximately 14.7 billion parameters
need about 29 GB just for two-byte weights, plus cache and runtime memory. A
40-48 GB or larger GPU is a practical starting point for unquantized inference;
actual memory depends on sequence length. On GPUs without bf16, use fp16.

For a smaller GPU such as 24 GB, try 4-bit inference:

```bash
python3 -m pip install bitsandbytes==0.45.5
python3 -u step2_qwen14b_baseline.py --sample 10 --seed 42 --precision 4bit --resume
```

Quantization changes the evaluated model representation. Keep the same
precision for trial and full runs and disclose it in your report. Available
memory still depends on input and generated sequence lengths.

## Ten-problem trial (bf16)

```bash
python3 -u step2_qwen14b_baseline.py --sample 10 --seed 42 --resume
```

With the same eligible problem set, seed 42 chooses the original ten problems
for direct comparison. Use seed 123 for the second trial cohort, with a separate
output directory if you want an independent trial file.

## Full run after reviewing the trial

```bash
nohup python3 -u step2_qwen14b_baseline.py --resume > data/qwen14b_baseline_run.log 2>&1 < /dev/null &
tail -f data/qwen14b_baseline_run.log
```

For a 4-bit trial, include `--precision 4bit` in the full-run command too.
Removing `--sample` evaluates all eligible problems. Completed trial attempts,
including failures, are skipped and retained. An interrupted, uncommitted
problem can be retried. An output lock prevents concurrent writers. Exact model
commit, dependency versions, inputs/tests, prompt, precision, and scoring hashes
are recorded. Resume rejects changes to the experiment configuration.

## Outputs and interpretation

- `comparison.csv`: every attempted problem, pass/fail status, and test counts.
  Scores and headroom are populated only for solutions passing every test.
- `summary.json`: correct/unsuccessful counts and percentages, failure
  categories, pending count, and efficiency statistics among correct solutions.
- `problems/pXXXXX/`: prompt, raw generated response, extracted C++ source,
  and a committed result with per-test statuses or compiler errors.
- `run_meta.json`: model identity, revision, GPU placement, and experiment settings.

H is the best observed human weighted score for the same problem, Q is the
model score, and headroom is `100 * (Q - H) / Q`. The weights come directly from
`data/weighted_asm_audit.meta.json`; scoring imports the identical function from
`step1c_weighted_asm.py`. Compiler/version/target/flags are checked against the
human audit. Both generated successes and failures remain available for review.

GPU model generation and Linux compilation must be checked on the server;
local validation cannot establish the model's actual correctness rate.
Correctness means passing the available suite. Previously identified malformed
fuzzed inputs can affect that rate; do not treat this suite as proof of correctness
on all valid inputs or use invalid tests for subsequent RL rewards.

The previous adapter-overlap CSV columns are retained as blank/unknown for
compatibility. No CodeNet adapter is loaded, and the script makes no claim about
whether particular problems occurred in the official model's training data.

## Attribution

The official [model card](https://huggingface.co/Qwen/Qwen2.5-Coder-14B-Instruct)
lists Apache-2.0 licensing. Keep upstream license/NOTICE files when redistributing
weights, preserve relevant notices, and identify modifications as required by
the [model license](https://huggingface.co/Qwen/Qwen2.5-Coder-14B-Instruct/blob/main/LICENSE).
This upload contains evaluation scripts and documentation, not model weights.

Credit the Qwen team and cite *Qwen2.5-Coder Technical Report*, Hui et al., 2024,
[arXiv:2409.12186](https://arxiv.org/abs/2409.12186). Credit IBM Project CodeNet
for the evaluation data and *Project CodeNet*, Puri et al., 2021,
[arXiv:2105.12655](https://arxiv.org/abs/2105.12655). Retain the terms and notices
accompanying your downloaded dataset and its third-party content. Report the
exact model commit, prompt, precision, test suite, compiler, and instruction
weights used for your experiment.
