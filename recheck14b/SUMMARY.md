# NYU: saved Qwen14B versus human references

On 154/182 (84.6%) of the passing comparisons, the human reference had both lower measured runtime and lower weighted instruction count than the saved Qwen14B solution. This demonstrates observed headroom on these inputs; it does not yet show that a trained 1.5B model can achieve the same improvement.

| Result | Value |
|---|---:|
| Human measured faster | 173/182 (95.1%) |
| Human used fewer weighted instructions | 157/182 (86.3%) |
| Human had both advantages | 154/182 (84.6%) |
| Median weighted instruction reduction | 51.86% |
| Median measured runtime reduction | 13.39% |

## What the medians mean

The median instruction reduction was 51.86%. This describes the middle problem after sorting all passing comparisons by instruction reduction, including cases where the human used more. The median runtime reduction was 13.39%: the middle result after sorting by measured time reduction. The two medians are calculated separately and may describe different problems. These are per-problem reductions relative to Qwen, not reductions in the combined totals.

## How to read the charts

Every bar shows a number of problems. These are not cumulative charts. Longer bars mean more problems in that category.

![01_outcomes](figures/01_outcomes.svg)

Each passing pair belongs to one category. 'Only' includes equality on the other measure. Neither does not necessarily mean Qwen won both.

![02_instruction_reductions](figures/02_instruction_reductions.svg)

Compare human and Qwen on each problem. Positive reductions mean fewer weighted instructions for the human. The first bar means Qwen used fewer.

![03_time_reductions](figures/03_time_reductions.svg)

Compare median execution times on the same original input. Positive reductions mean less measured time for the human. Small differences can be timing noise.

## Scope and limits

- This report covers 182 of 182 selected pairs; 0 remain. Both passed the original sample in 182 pairs. Other attempted outcomes: 0.
- The cohort consists of saved, historically passing Qwen14B solutions, not all 746 attempted model solutions. It cannot establish an overall model correctness rate.
- Use the recorded reference scope below: Jackal-selected fastest references were recompiled and timed on NYU; they were not selected by a new fastest-human search on NYU.
- Exactly one original sample per problem was used. Extra generated tests were excluded. Passing that sample does not prove correctness for all valid inputs.
- Both programs were compiled afresh with the same flags and weights. Weighted static instruction count uses default=1, multiply=3, divide=10; these weights are heuristic costs, not CPU cycles or counts of instructions actually executed.
- Runtime is end-to-end wall time on the original input, including process startup and benchmark overhead. Small inputs can make these costs prominent. Faster means a lower measured median; no statistical speedup confirmation was performed by this runner.
- Do not compare these runtime numbers directly with Jackal times. The 14B model is the stronger reference for the headroom study; the intended model for training is Qwen2.5-Coder-1.5B-Instruct. No RL improvement is claimed here.

Recorded reference scope: `fastest_observed_on_jackal_remeasured_on_nyu_not_fastest_on_nyu`.

Source SHA256: `a99b5f8ebb5bbedb14d94c52040d9e0d37f481e3c2adb3995211808e79a41db7`.
