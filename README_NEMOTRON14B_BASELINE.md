# Nemotron 14B correctness and efficiency trial

Model: [nvidia/OpenCodeReasoning-Nemotron-14B](https://huggingface.co/nvidia/OpenCodeReasoning-Nemotron-14B).
NVIDIA documents it as a Qwen2.5-14B-Instruct derivative fine-tuned for coding
reasoning on OpenCodeReasoning competitive-programming data. It is a full
checkpoint, not a CodeNet C++ LoRA adapter. The model card's inference example
uses Python; this experiment requests C++17 and measures its ability to follow
that request. C++ performance on your cohort is not established beforehand.

## Upload from your Mac

```bash
rsync -avz /Users/vedantdesai/Desktop/efficient_ai_project/{step2_nemotron14b_baseline.py,step1c_weighted_asm.py,requirements_qwen14b_baseline.txt,README_NEMOTRON14B_BASELINE.md} desabh@jackal.luddy.indiana.edu:~/Vedant-projects/efficient_ai_project/
```

## Server trial

Use the current `effy` environment with the pinned Qwen14B dependencies and
bitsandbytes 0.45.5 already installed. CUDA is required. The model uses only the
first visible GPU, with no CPU/disk offload. Compilation and tests use the CPU.
On the A10 use 4-bit mode. Once the Qwen14B trial process has exited, check that
GPU 7 still has enough free memory, then run:

```bash
cd ~/Vedant-projects/efficient_ai_project
nvidia-smi
CUDA_DEVICE_ORDER=PCI_BUS_ID CUDA_VISIBLE_DEVICES=7 \
python3 -u step2_nemotron14b_baseline.py \
  --sample 10 --seed 42 --precision 4bit --resume
```

Do not place both 14B models on GPU 7 simultaneously. Your 7B run may continue
on its existing devices if GPU 7 has enough free memory. Model generation cache
memory varies with sequence length; loading successfully does not guarantee
every long generation will fit. If memory runs out, retry once GPU space is
available with the same configuration, or choose a new output for a lower budget.

## Prompt and reasoning budget

There is no assembly-optimization advice. The prompt asks for correctness,
step-by-step reasoning, and one final complete C++17 program in a closed cpp
code block. Raw reasoning is retained. The parser discards text before a closing
`</think>` tag when present, and selects the last complete C++ program code block
instead of compiling reasoning or intermediate examples. Missing final code is
an invalid output; budget exhaustion without a final program is recorded as
`generation_truncated`.

The default generation budget is 8,192 new tokens, versus 4,096 for the current
Qwen trials. This deliberate difference gives the reasoning model more room,
but must be disclosed when comparing results. NVIDIA's published example allows
32,768 tokens; this shorter budget may limit the model. It uses greedy generation
for one attempt per problem, not NVIDIA's published evaluation protocol. Token
limit hits and generated-token counts are recorded in each result.

## Outputs and full run

Results are separate in `data/nemotron14b_baseline/`. The seed-42 trial selects
the same original ten problems when eligibility is unchanged. Every available
test is checked. Generated correct and incorrect code and per-test statuses are
saved. Only solutions passing all tests receive weighted instruction scores.
The human audit weights, scoring function, and compiler checks are identical
to the Qwen scripts. Headroom is `100 * (Q - H) / Q` for the same problem.

`comparison.csv` contains every attempted problem. `summary.json` contains
correct/unsuccessful counts and rates, failure categories, and signed headroom
statistics among correct solutions. `run_meta.json` pins the exact model commit,
prompt, budget, precision, dependencies, inputs, tests, and scoring hashes.
Model loading/inference failures stop the run rather than marking subsequent
problems incorrect. Completed attempts are reused on resume.

After reviewing the trial, the full run uses:

```bash
CUDA_DEVICE_ORDER=PCI_BUS_ID CUDA_VISIBLE_DEVICES=7 \
nohup python3 -u step2_nemotron14b_baseline.py --precision 4bit --resume \
  > data/nemotron14b_baseline_run.log 2>&1 < /dev/null &
tail -f data/nemotron14b_baseline_run.log
```

This does not automatically launch the full run. Previous malformed fuzzed
inputs may affect correctness rates; a suite pass does not prove correctness
for all valid inputs. GPU inference and Linux compilation must be verified on
the server. Process resource limits are not security isolation.

## Attribution

NVIDIA's model card lists Apache-2.0 licensing. Identify NVIDIA, the exact
model ID/revision, and *OpenCodeReasoning: Advancing Data Distillation for
Competitive Coding*, Ahmad et al., 2025,
[arXiv:2504.01943](https://arxiv.org/abs/2504.01943). Also credit the Qwen base
and Project CodeNet evaluation data. Preserve applicable license texts,
copyright/NOTICE files, and modification notices if redistributing upstream
weights or derived material. This upload includes evaluation scripts and
documentation, not weights or dataset content. Retain the original dataset's
terms and notices. Training overlap with the official model is unknown;
adapter-overlap CSV columns remain blank for compatibility.
