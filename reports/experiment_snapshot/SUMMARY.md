# Assembly-Aware Code Generation: Experiment Snapshot

## Scope
Model: Qwen/Qwen2.5-Coder-14B-Instruct, 4-bit NF4 inference. One generated solution per problem.
Weights: default 1, multiply 3, divide 10; static heuristics, not measured CPU cycles.
This report uses the locally available runtime snapshot: **182 of 313 problems**.
Only the supplied snapshot is included; no unfinished server results are inferred.

## Model Selection and Planned Training
We selected Qwen2.5-Coder-14B-Instruct for this baseline study to obtain a substantial number of solutions that pass the available tests, providing enough cases to assess optimisation headroom against human solutions. The 14B model is an evaluation baseline, not the planned RL training model.
Earlier trials included the CodeNet-tuned Qwen7B adapter, official Qwen2.5-Coder-32B-Instruct and NVIDIA OpenCodeReasoning-Nemotron-14B, plus assembly-aware and correctness-only prompting. The 7B trials showed limited passing coverage; 14B was retained for the full study. The other trials were small or incomplete, so this is not a controlled claim that 14B outperforms every alternative. See [the model-selection record](../../MODEL_SELECTION.md) for all trials and evidence provenance.
We plan to train a **Qwen2.5-Coder-1.5B model** using GRPO-based reinforcement learning. The 14B results motivate the optimisation study but do not establish the 1.5B model's correctness or headroom; its own baseline before RL must be evaluated separately before measuring RL improvements.

## Baseline: All 746 Problems
Median means the middle value after sorting the per-problem percentages, not a percentage calculated from pooled instruction totals.

- Passed available tests: **313 (41.96%)**.
- Test failures: **373**; compilation failures: **60**.
- Minimum-count human lower than Qwen: **309 / 313**.
- Median weighted count reduction to the minimum-count human: **72.60%**; mean: **69.40%**.
  Across the 313 passing problems, the middle reduction corresponds to a minimum-count human using about 27.40 weighted instructions for every 100 used by Qwen.

## Runtime Search: 182 Completed Problems
- Human candidates evaluated: **356,279**.
- Paired direction: **{'human_faster': 166, 'unclear': 16}**.
- Fastest human reliably faster and lower-count: **150 / 182 (82.42%)**.
- Within those 150 problems, median weighted count reduction versus Qwen: **56.49%**.
  Among these 150 confirmed faster-and-lower-count cases, the middle reduction corresponds to the fastest human using about 43.51 weighted instructions per 100 Qwen instructions.
- Fastest-human count reduction median across all 182 problems: **51.86%** (different denominator).
  Across all 182 completed problems, including cases where humans do not win on both measures, the middle reduction corresponds to about 48.14 human weighted instructions per 100 Qwen instructions.

## Near-Fastest Alternatives
- Alternatives available: **170 problems**.
- Median slowdown versus fastest human: **0.62%**.
  Across the 170 problems with an alternative, the middle slowdown corresponds to the alternative taking about 100.62 ms for every 100 ms taken by the fastest human.
- Median count reduction versus fastest human: **14.39%**.
  Across those 170 problems, the middle reduction corresponds to the alternative using about 85.61 weighted instructions per 100 used by the fastest human.
- Median count reduction versus Qwen: **60.07%**.
  Across those same 170 problems, the middle reduction corresponds to the alternative using about 39.93 weighted instructions per 100 used by Qwen.
- Fastest human or its first lower-count alternative measured better on both axes: **171 / 182**. This is a screening observation, not paired confirmation of alternatives.
- These are separate medians, not a single representative solution achieving all three values.

## Interpretation and Limitations
The snapshot provides evidence of weighted-static-instruction headroom relative to observed human solutions, often alongside lower measured runtime. It does not establish achievable RL gains.
Runtime results use only each problem's original native input. Small inputs can be dominated by process startup, harness overhead, I/O and scheduling; results do not establish speed across all valid inputs.
Humans are the fastest observed among eligible candidates, not a global optimum. Selecting among many noisy timings can favor measurement outliers. Paired checks address within-run uncertainty only.
The earlier correctness suites contain generated tests with known validity concerns on some problems. Treat pass rates as observed suite outcomes, not definitive model correctness or clean RL rewards.
No GRPO training or token-penalty experiment has been completed in this report. The 7B local pilot has only 10 cases and is not a controlled full-dataset model comparison; repair proposals are not evaluated improvements.
Static instruction count is not dynamic executed instructions, binary size, energy, or runtime. Compilation time has not been measured here.
This runtime snapshot is a partial processing-order subset, not a random estimate of all 313 passing problems.

## Reproduction
Run `python3 create_experiment_report.py --runtime-summary PATH --output OUTPUT_DIR` after installing matplotlib.
No model downloads or GPU are needed. Input snapshots and SHA-256 hashes are preserved alongside the figures.

## Baseline correctness
![Baseline correctness](figures/01_correctness.png)

All 746 attempted problems. Passing the available suite is not proof of correctness on every valid input.

## Minimum-count human comparison
![Minimum-count human comparison](figures/02_minimum_count_headroom.png)

Reduction = 100 x (Qwen count - human count) / Qwen count. The median 72.60% is the middle per-problem reduction across 313 passing problems: roughly half have smaller reductions and half larger. Negative values mean Qwen has fewer instructions. Humans here are selected by count, not runtime.

## Timing confirmation
![Timing confirmation](figures/03_timing_confirmation.png)

Fastest screened human versus Qwen, using 25 paired measurements. Direction reflects within-run bootstrap uncertainty, not a search-adjusted significance claim.

## Runtime and instruction count
![Runtime and instruction count](figures/04_runtime_count_tradeoff.png)

Upper right: human lower in both screening runtime and count. Coordinates use screening times; marker styles show separate paired timing confirmation. Each point is one problem.

## Near-fastest alternatives
![Near-fastest alternatives](figures/05_near_fastest_alternatives.png)

First lower-count record-breaker after the fastest human, not the maximum possible count reduction. No arbitrary closeness cutoff was applied. Alternatives have not received paired confirmation.

## Output tokens and compiled cost
![Output tokens and compiled cost](figures/06_tokens_and_static_cost.png)

Passing Qwen solutions only. Descriptive association, not evidence that token count determines instruction count, compilation time, or inference latency.
