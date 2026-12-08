# Model Trials and Baseline Selection

## Why Retain 14B?

The purpose of baseline evaluation was to obtain enough test-passing generated
solutions to compare their runtime and assembly cost with human solutions.
We retained **Qwen/Qwen2.5-Coder-14B-Instruct** for the full evaluation after
earlier model trials. Its completed evaluation yielded **313 passing solutions
out of 746 problems**, providing a substantial cohort for optimisation-headroom
testing. The decision was pragmatic, not a claim of model-size superiority.

All full-baseline figures refer to 4-bit NF4 inference, one greedy generation
per problem, and the correctness-only prompt. Test passing describes the
available suite; known malformed generated tests limit interpretation.

## Models Actually Tried

| Model / configuration | Evidence available | Outcome |
|---|---|---|
| `felixwangg/Qwen2.5-Coder-7B-func-stage1-4k`, a CodeNet C/C++ LoRA adapter on `Qwen/Qwen2.5-Coder-7B-Instruct` | The local saved pilot has 3/10 passing, 6 test failures and 1 compilation failure. Other ten-problem trials reported in the research discussion also gave about 30% passing; an interrupted larger run was reported at 30 passing / 75 unsuccessful. | Tried first because it was CodeNet-tuned; not retained for the full headroom study because the observed passing cohort was limited. |
| `Qwen/Qwen2.5-Coder-14B-Instruct` (official, no CodeNet adapter) | Complete local results: 313/746 passing, 373 test failures and 60 compilation failures. | Retained as the full evaluation baseline to provide enough passing problems for runtime/count comparisons. |
| `Qwen/Qwen2.5-Coder-32B-Instruct` (official, 4-bit, two-GPU trial) | The research discussion reports 6/10 passing in the small trial; the local directory has the trial script and documentation, not the complete trial output. | Tried as a larger alternative. The small trial does not establish superiority or inferiority; 14B was retained for the full study. |
| `nvidia/OpenCodeReasoning-Nemotron-14B` (4-bit trial) | Trial script and documentation are present. The trial was discussed and not pursued; no complete numerical result artifact is available locally. | Tried but not retained. No quantitative performance claim is made without its saved results. |

The assembly-aware prompt and the correctness-only prompt were both tried
during the earlier 7B exploration. Two ten-problem runs reported about 30%
passing under correctness-only prompting; those small observations do not
establish that prompting has no effect in general. The retained official 14B
baseline used correctness-only prompting.

Some early trials were stopped and their output directories removed during
cleanup. Entries explicitly labelled as discussion-reported are historical
observations, not independently reproducible measurements from this checkout.
Do not plot them as a controlled model leaderboard or pool their counts with
the full 14B evaluation.

## Planned Training Model

The planned GRPO training target is **Qwen2.5-Coder-1.5B**. For the new NYU
baseline pipeline, we selected **Qwen/Qwen2.5-Coder-1.5B-Instruct** as the starting
checkpoint for controlled prompt comparisons and planned later RL. Its exact
revision is pinned in the run metadata at execution; training settings still
need to be fixed. See `README_QWEN15B_BASELINE.md`.
No 1.5B training run or correctness evaluation is included in the current
results. Its own pre-RL baseline must be measured; the 14B headroom is
motivation for the study, not evidence of what 1.5B will achieve.

## Relevant Saved Evidence

- `data/qwen_baseline/summary.json`: saved 7B adapter ten-problem pilot.
- `data/qwen14b_baseline/summary.json`: full official 14B baseline.
- `data/qwen14b_baseline/run_meta.json`: precise inference configuration.
- `data/native_tradeoff_all_summary.json`: stopped runtime search, 182 completed.
- `reports/experiment_snapshot/`: derived charts, summary and input hashes.
