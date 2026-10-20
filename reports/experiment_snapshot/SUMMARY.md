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
These comparisons assess whether human solutions provide evidence of optimisation headroom for the generated code.

- Passed available tests: **313 (41.96%)**.
- Test failures: **373**; compilation failures: **60**.
- Minimum-count human lower than Qwen: **309 / 313**.
- Median weighted count reduction to the minimum-count human: **72.60%**; mean: **69.40%**.
  Human code demonstrates substantial room to reduce Qwen's weighted instruction count, although choosing humans by count alone does not show that they run faster.

## Runtime Search: 182 Completed Problems
- Human candidates evaluated: **356,279**.
- Paired direction: **{'human_faster': 166, 'unclear': 16}**.
- Fastest human reliably faster and lower-count: **150 / 182 (82.42%)**.
- Within those 150 problems, median weighted count reduction versus Qwen: **56.49%**.
  In these cases, lower instruction count accompanies a confirmed runtime advantage: human solutions show that code can be both faster and substantially lower-count than Qwen's output on the tested input.
- Fastest-human count reduction median across all 182 problems: **51.86%** (different denominator).
  The count advantage remains substantial across the full completed subset, rather than only when considering the cases where humans win on both measures.

## Near-Fastest Alternatives
- Alternatives available: **170 problems**.
- Median slowdown versus fastest human: **0.62%**.
  Lower-count human alternatives often stay very close to the fastest measured runtime, though these small timing differences have not been separately confirmed.
- Median count reduction versus fastest human: **14.39%**.
  The fastest human code is not always the lowest-count choice; alternatives offer additional instruction savings beyond simply selecting the fastest solution.
- Median count reduction versus Qwen: **60.07%**.
  These alternatives provide substantially lower-count human targets than Qwen overall, supporting a search for solutions that combine low instruction count with near-fastest runtime rather than optimising count alone.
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

Each bar counts problems in one savings range; for example, 70-80% means the human uses 70% to less than 80% fewer weighted instructions than Qwen. Ranges include their lower boundary; the final range includes 100%. The first bar counts problems where Qwen uses fewer instructions. The 72.60% median gap indicates substantial count headroom, not a guaranteed speedup: these humans were selected for lowest count, not runtime.

## Timing confirmation
![Timing confirmation](figures/03_timing_confirmation.png)

Each bar counts problems in one timing outcome, using 25 paired measurements of the fastest screened human versus Qwen. Unclear means there is not enough timing evidence to choose a winner, not that the times are exactly equal. Results reflect within-run uncertainty, not a search-adjusted significance claim.

## Runtime and instruction count
![Runtime and instruction count](figures/04_runtime_count_tradeoff.png)

Each dot is one problem. Both panels compare actual values: Qwen horizontally and the fastest human vertically. Below the dashed line means the human has a lower value; above means Qwen has a lower value. Left: measured milliseconds. Right: weighted static instruction count. Times are from initial screening; marker styles show the separate paired timing result, which can differ from the screening order.

## Near-fastest alternatives
![Near-fastest alternatives](figures/05_near_fastest_alternatives.png)

Each dot is one human alternative. Left-to-right shows extra measured milliseconds beyond the fastest human; higher means more weighted instructions saved. The left panel measures savings versus the fastest human, the right versus Qwen. Negative savings mean the alternative uses more instructions than Qwen. Near the upper-left is desirable: more savings with little extra time. Alternatives are the first lower-count record-breakers, not maximum-savings choices, and have not received paired confirmation.

## Output tokens and compiled cost
![Output tokens and compiled cost](figures/06_tokens_and_static_cost.png)

Each dot is one passing Qwen solution. Farther right means a longer response; higher means more compiled weighted instructions. Both axes use ordinary, evenly spaced numbers, not logarithms. Tokens are model text units, not words or lines. This association does not establish compilation time or inference latency.
