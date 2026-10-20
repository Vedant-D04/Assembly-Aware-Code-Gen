# Two-GPU Qwen2.5-Coder-32B-Instruct trial

Uses [Qwen/Qwen2.5-Coder-32B-Instruct](https://huggingface.co/Qwen/Qwen2.5-Coder-32B-Instruct)
in NF4 4-bit precision, with one greedy attempt per problem. It uses the same
correctness-only prompt, 4,096-new-token budget, tests, GCC flags, and weighted
assembly scorer as the Qwen14B trial. Both failures and successes are saved.
Only solutions passing all available tests receive an assembly score.

## Upload from your Mac

```bash
rsync -avz /Users/vedantdesai/Desktop/efficient_ai_project/{step2_qwen32b_baseline.py,step1c_weighted_asm.py,requirements_qwen14b_baseline.txt,README_QWEN32B_BASELINE.md} desabh@jackal.luddy.indiana.edu:~/Vedant-projects/efficient_ai_project/
```

## GPU selection and trial

Use the existing `effy` environment with the pinned Qwen14B dependencies and
bitsandbytes 0.45.5. The script requires exactly two visible CUDA GPUs. For the
previously observed setup, GPUs 3 and 4 are candidates after the 7B run exits;
check their current usage first. Do not use GPU 7 while the 14B run is on it.

```bash
cd ~/Vedant-projects/efficient_ai_project
nvidia-smi -i 3,4
CUDA_DEVICE_ORDER=PCI_BUS_ID CUDA_VISIBLE_DEVICES=3,4 \
python3 -u step2_qwen32b_baseline.py --sample 10 --seed 42 --resume
```

GPU 3 becomes logical cuda:0 and GPU 4 becomes cuda:1. GPU selection is explicit;
the script does not select or allocate other devices. Before loading it requires
at least 12 GiB free and at most 1 GiB occupied on each selected GPU, measured
through CUDA. This is a memory availability check, not a scheduler reservation
or proof that no other process uses the GPU. Review nvidia-smi processes too.
Do not override the occupied-memory guard to crowd another user's allocation.

The first half of the transformer layers and input embeddings go on cuda:0;
the remaining layers, final normalization, and output head go on cuda:1.
This explicit map prevents automatic placement onto other GPUs or CPU/disk.
4-bit mode is the default and the only supported precision for this A10 trial.
Generation/cache requirements grow with sequence length, so a successful memory
check is not a guarantee that every generation will fit. If memory is exhausted,
stop and choose a suitable GPU pair rather than letting the model spill to CPU.
Actual loading and generation must be verified on the server.

## Outputs and full run

`data/qwen32b_baseline/` contains `comparison.csv`, `summary.json`, per-problem
prompt/source/raw response/result files, pinned `run_meta.json`, and the actual
`gpu_placement.json`. Seed 42 selects the same initial ten problems when the
eligible cohort is unchanged. These results remain separate from the 14B run.

The report includes correct/unsuccessful counts and rates, failure categories,
and signed headroom among correct solutions: `100 * (Q - H) / Q`, with human
best H selected for that exact problem. Instruction weights are read from the
human audit metadata and scored using its original function. Compiler/version/
target/flags must match. Invalid fuzzed test inputs identified earlier can affect
pass rates and should be corrected before using the tests as RL rewards.

After reviewing the trial, run all eligible problems with:

```bash
CUDA_DEVICE_ORDER=PCI_BUS_ID CUDA_VISIBLE_DEVICES=3,4 \
nohup python3 -u step2_qwen32b_baseline.py --resume \
  > data/qwen32b_baseline_run.log 2>&1 < /dev/null &
tail -f data/qwen32b_baseline_run.log
```

Resume retains every completed attempt, including failures, and rejects changes
to model, input/test files, prompt, precision, generation budget, dependency
versions, or layer placement. Removing --sample resumes the full cohort; it
does not automatically launch after the trial.

## Attribution

The official model card lists Apache-2.0 licensing. Credit the Qwen team and
*Qwen2.5-Coder Technical Report*, Hui et al., 2024,
[arXiv:2409.12186](https://arxiv.org/abs/2409.12186), and the Project CodeNet
evaluation data. Preserve upstream license/NOTICE files and mark modifications
when redistributing upstream weights or material as required by their licenses.
The upload contains scripts and documentation, not model weights or data.
Retain the terms accompanying the dataset. Describe this experiment as a 4-bit
Qwen2.5-Coder-32B-Instruct baseline; it is not a CodeNet-specific adapter, and a
higher correctness rate than 14B is a hypothesis to test, not an established result.
