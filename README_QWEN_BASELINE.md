# CodeNet-finetuned Qwen vs. best human weighted assembly

This evaluates one greedy C++17 generation per problem using the LoRA adapter
`felixwangg/Qwen2.5-Coder-7B-func-stage1-4k` on the base
`Qwen/Qwen2.5-Coder-7B-Instruct`. The adapter is actually loaded with PEFT;
the script never substitutes the base-only model if loading fails.

The current experiment uses a correctness-only prompt. Previous assembly-aware
results in `data/qwen_baseline/` are preserved; new results default to
`data/qwen_baseline_correctness/`. The same sample seed and eligible problems
select the same ten problems as the original trial, permitting a direct prompt
comparison. The model, compiler, scoring weights, tests, and generation budget
are unchanged. A simpler prompt may improve correctness; it does not guarantee
every generated solution will pass.

The adapter model card identifies CodeNet C/C++ supervised fine-tuning, using
the train split of `felixwangg/codenet-c-cpp-stage1-4k` (3,420 examples).
This is a third-party supervised adapter, not your future assembly-aware RL model.

## Upload from your Mac

```bash
rsync -avz /Users/vedantdesai/Desktop/efficient_ai_project/{step2_qwen_baseline.py,step1c_weighted_asm.py,requirements_qwen_baseline.txt,README_QWEN_BASELINE.md} desabh@jackal.luddy.indiana.edu:~/Vedant-projects/efficient_ai_project/
```

## Server setup

Run on a CUDA GPU allocated to your job, using the existing `effy` environment.
The first run needs Hugging Face access to download the base, adapter, and small
training dataset. Local data and the original GCC installation must be present:

- `data/data_prep_index.jsonl` and every referenced input/output test file.
- `data/weighted_asm_summary.csv`.
- `data/weighted_asm_audit.meta.json` from the human audit.

```bash
cd ~/Vedant-projects/efficient_ai_project
python3 -m pip install torch==2.5.1 --index-url https://download.pytorch.org/whl/cu121
python3 -m pip install -r requirements_qwen_baseline.txt
python3 -c 'import torch, transformers, peft, numpy, pyarrow; from datasets import load_dataset; from transformers import BloomPreTrainedModel; print(torch.__version__, transformers.__version__, peft.__version__); print("NumPy/PyArrow:", numpy.__version__, pyarrow.__version__); print("CUDA available:", torch.cuda.is_available())'
```

The requirements preserve the CUDA 12.1 PyTorch 2.5.1 installation and pin the
model libraries rather than upgrading to a new PyTorch/CUDA generation.
PyArrow is pinned to 21.0.0 to match NumPy 1.26.4 and datasets 4.5.0. Existing
torchvision/torchaudio, if installed, must match this PyTorch version (0.20.1 and
2.5.1 respectively); neither is needed by this text-only evaluation. Use Python
3.11, as on the existing server environment. If a previous installation failed
before model generation, no committed Qwen results need to be discarded.

Default inference uses bf16 without weight quantization. Allow GPU memory for
the 7B model, adapter, and generation cache. On GPUs without bf16 support use
`--precision fp16`. For less GPU memory, install `bitsandbytes` and use
`--precision 4bit` on BOTH the trial and full run. Quantization changes the
baseline and is recorded; do not switch precision within one output directory.
PyTorch must be built for the CUDA installation on your server.

## Try ten random problems first

```bash
python3 -u step2_qwen_baseline.py --sample 10 --seed 42 --resume
```

This selects ten problems randomly from those with both tests and a human
weighted baseline. The same seed selects the same problems. It makes exactly
one attempt per selected problem and logs its correctness. It does not retry
incorrect generations or select the best of multiple candidates.

Inspect `data/qwen_baseline_correctness/comparison.csv` and `summary.json`, plus the saved
source and individual test results under `data/qwen_baseline_correctness/problems/pXXXXX/`.
Ten problems are a smoke test, not a reliable estimate of full-cohort quality.

## Continue the full run after reviewing the trial

```bash
nohup python3 -u step2_qwen_baseline.py --resume > data/qwen_baseline_correctness_run.log 2>&1 < /dev/null &
tail -f data/qwen_baseline_correctness_run.log
```

The script does not automatically launch the full run. Removing `--sample`
selects all eligible problems. The completed trial attempts, including failures,
are retained and skipped, so there remains exactly one attempt per problem.
Only an interrupted problem without a committed result may be generated again.
The output directory is locked against concurrent writers. Keep the same model,
precision, generation budget, dependencies, tests, and compiler on resume;
metadata rejects changes. Hub revisions are pinned to commit IDs at first run.
Use a different `--output` directory for a different experiment.

To rebuild reports without loading the model:

```bash
python3 step2_qwen_baseline.py --summary-only
```

## What is measured

A fixed correctness-only prompt is used for all problems, with no assembly,
compiler, or instruction-weight advice. The problem statement
is extracted from the prepared index, without its previous prompt instructions
or C++ starter includes. No human solution or score is given to the model.
Greedy generation uses a 4,096-new-token budget by default. Overlong input is
reported as `context_limit`, not silently truncated. The model card documents
4,096-token training sequences; inference uses the base model's configured
context limit and records token-budget exhaustion for interpretation.

Each program is compiled to assembly using the original audit flags:
`-std=c++17 -O3 -fno-asynchronous-unwind-tables`, then linked from that assembly.
Every available public and private test is run, including tests after a failure.
Output comparison strips trailing whitespace per line, as in the human audit.
Programs run with CPU, memory, output-file, and wall-time limits. These limits
are not a security isolation boundary; use your normal isolated evaluation
account/container for generated code. Compile/test failures retain their source,
raw response, and result record. Outputs without a complete program retain the
raw response. Infrastructure or model-loading failures stop the run.

**Only after every test passes** is assembly scored by the identical
`score_assembly` function in `step1c_weighted_asm.py`. Weights are read from the
human audit metadata (currently multiply 3, divide 10, default 1), not recreated
or hardcoded for Qwen. Failed solutions have no weighted count or headroom.
Passing available tests means test-verified correctness, not a mathematical
guarantee for all valid inputs.

For each correct Qwen solution, H is the minimum weighted human score for that
same problem from `weighted_asm_summary.csv`, Q is the Qwen score, and:

```text
gap      = Q - H
headroom = 100 * (Q - H) / Q
```

Positive means human best has lower cost. Negative means Qwen has lower cost;
negative values are preserved. Human best means best observed test-verified
human solution under this static scoring scheme, not a proven global optimum.
Weighted static cost is not a measured runtime speedup; loops, library bodies,
and dynamically executed instruction frequencies are not captured.

## Reports and evaluating whether to pursue RL

- `comparison.csv`: one row per attempted problem, including failures. Contains
  status, passed/total tests, H, Q, signed gap, and signed headroom where valid.
- `summary.json`: attempted and correct counts, correctness rate, failure
  counts, percentage of correct solutions worse than human best, median and
  mean headroom, P25/P75, ties, and Qwen wins. Problems have equal weight.
  Also includes unsuccessful count/rate and correct-to-unsuccessful counts.
  Unsuccessful includes wrong-answer/test failures, compilation failures,
  invalid outputs, and context-limit outcomes. Pending problems are excluded
  from rates until attempted. These are pass rates under the available tests.
- `problems/pXXXXX/`: prompt, raw response, generated source when extractable,
  and `result.json` with individual test outcomes; both correct and incorrect
  solutions are saved.
- `run_meta.json`: exact model revisions, prompt, packages, compiler, weights,
  precision, generation settings, and input/test/scoring hashes.

The default run includes all eligible problems. The script downloads the
adapter's documented train/validation dataset metadata and flags problem-level
overlap. Reports include a separate group absent from BOTH adapter train and
validation, plus your project's split groups. Your local test split alone does
not establish that the adapter never saw those problems. If the overlap lookup
is unavailable, fix access or explicitly use `--skip-overlap-check` from the
start; those records are marked unknown and excluded from unseen-problem claims.
This check does not establish absence from the base model's pretraining data.

Substantial positive median headroom and a majority of correct solutions worse
than human best support an RL experiment. Report correctness alongside efficiency
to avoid presenting only successful generations. There is no universal numerical
threshold for deciding that RL is justified.

## Attribution and licensing

Sources inspected on 2026-10-14:

- [Third-party adapter model card](https://huggingface.co/felixwangg/Qwen2.5-Coder-7B-func-stage1-4k):
  identifies the adapter, base, training dataset, and an `apache-2.0` license tag.
- [Adapter configuration](https://huggingface.co/felixwangg/Qwen2.5-Coder-7B-func-stage1-4k/blob/main/adapter_config.json):
  confirms LoRA with the stated Qwen base.
- [Qwen base model card](https://huggingface.co/Qwen/Qwen2.5-Coder-7B-Instruct)
  and [license](https://huggingface.co/Qwen/Qwen2.5-Coder-7B-Instruct/blob/main/LICENSE):
  Apache-2.0. Cite *Qwen2.5-Coder Technical Report*, Hui et al., 2024,
  [arXiv:2409.12186](https://arxiv.org/abs/2409.12186).
- [Adapter training dataset card](https://huggingface.co/datasets/felixwangg/codenet-c-cpp-stage1-4k):
  lists 3,420 train and 380 validation examples and problem/submission IDs. The
  inspected card contains no explicit dataset license declaration. Do not infer
  a dataset license from the adapter's license tag.
- [IBM Project CodeNet](https://github.com/IBM/Project_CodeNet) and its
  [repository license](https://github.com/IBM/Project_CodeNet/blob/main/LICENSE).
  Cite *Project CodeNet: A Large-Scale AI for Code Dataset for Learning a Diversity
  of Coding Tasks*, Puri et al., 2021,
  [arXiv:2105.12655](https://arxiv.org/abs/2105.12655). Keep the terms and notices
  accompanying your downloaded dataset; the repository license does not by
  itself resolve all rights in third-party problem statements and submissions.

For a report, identify the third-party adapter author (`felixwangg`), exact
adapter and base IDs/revisions, CodeNet, and this evaluation protocol. Citation
is distinct from license compliance. If redistributing Apache-licensed weights
or modified upstream material, include the applicable license text, preserve
upstream notices (including NOTICE if provided), and mark modifications as
required by those licenses. This upload contains evaluation scripts and this
README; it does not redistribute model weights or dataset content.
