# Results summary (for the presentation and report)

Last updated 2026-12-12 by Vedant / Claude Code. This is a readable digest of the 14B best-of-8, DPO and expert-iteration results. Raw numbers, job IDs and the full history are in [PROJECT_HANDOFF.md](PROJECT_HANDOFF.md). Method details are in [README_BESTOF.md](README_BESTOF.md).

All numbers below are on the **validation split** (97 rewrite problems, 100 from-scratch problems). The reserved evaluation split has not been touched by these runs. A final check on it is planned once the recipe is frozen.

## Setup in one paragraph

- **Model and data.** Base model: Qwen2.5-Coder-14B-Instruct. Problems: Project CodeNet C++ (split into training, validation and evaluation).
- **Cost measure.** The program's weighted static assembly instruction count under GCC -O3, where multiplies and divides cost more.
- **Two tasks.**
  - **Rewrite:** the prompt holds the problem statement plus a *typical* correct human solution (just below the median instruction count for that problem), and the model must make it leaner.
  - **From scratch:** the prompt holds only the statement. The typical human solution is used only afterwards, as the bar to beat.
- **Sampling.** We take one greedy answer and 8 samples. "Best of 8" means the compiler and checker pick the best of the 8.

## What counts as a win (strict)

A program is a **strong win** only if all of these hold:

1. It passes the original examples.
2. It passes the strong human-agreement tests (generated inputs where its output must match accepted human solutions).
3. It has a lower weighted instruction count than the typical human seed.
4. It passes a paired runtime check: the upper end of the 95% interval of its runtime ratio vs the seed is at most 1.025. In other words, it is no slower.

Tables show `originals / strong-correct / strong wins`.

## Headline: training makes the model write leaner code by default (from scratch)

DPO adapter trained on rewrite pairs only (folder `expert-iter.UMQOh4/training/adapter`), then given only the problem statement. 100 validation problems.

| From scratch | Untrained, greedy | Trained, greedy | Untrained, best of 8 | Trained, best of 8 |
|---|---|---|---|---|
| Correct on originals | 39 | 42 | 59 | 51 |
| Correct on strong tests | 38 | 36 | 49 | 44 |
| **Strong wins** | **10** | **14** | **16** | **28** |
| Win rate on solved problems (wins / strong-correct) | 26% | 39% | 33% | 64% |
| Median cut per win | 15.6% | 16.0% | 9.4% | 18.7% |
| Average cut over all problems (non-win = 0) | 2.2% | 3.0% | 3.3% | 7.1% |
| Wins matching or beating the best human | 1 | 1 | 2 | 6 |
| Median share of the best-human reduction captured | 0.35 | 0.44 | 0.27 | 0.45 |

**Paired test** (status `verified_improvement`, problem by problem):
- Best of 8: 16 problems won by both, 6 by the untrained model only, 16 by the trained model only. Exact sign test p = 0.052.
- Greedy: 4 won by both, 6 by the untrained model only, 13 by the trained model only. p = 0.17.

**Style shift in greedy programs, untrained → trained:**

| Feature | Untrained | Trained |
|---|---|---|
| `bits/stdc++.h` | 3 | 97 |
| `sync_with_stdio` | 10 | 29 |
| `endl` | 83 | 55 |
| `vector` | 72 | 60 |
| `scanf`/`printf` | 0 | 3 |
| Median lines | 39 | 26 |

**How to read it.** Training trades a little correctness (49 → 44 strong-correct) for much leaner code. Wins go from 16 to 28, each win is about twice as deep, and the average saving per problem is 2.2 times larger. p = 0.052 is borderline, so present it as a strong trend, not a proven effect.

## The verifier finds skill the untrained model already has (rewrite)

Untrained model, rewriting typical human code, 97 validation problems (`val-typical-base`):

| Rewrite | Greedy | Best of 8 |
|---|---|---|
| originals / strong-correct / strong wins | 61 / 59 / 24 | 91 / 88 / **66** |

One attempt wins on about a quarter of problems. Letting the compiler pick among 8 samples wins on two thirds. This sampling-plus-verification loop is what builds the training data.

## Expert iteration builds a dataset of verified wins

Training split, 530 problems. Each round samples, verifies and keeps the wins (including compiler-feedback refinement rounds). Problems with at least one verified win: **393 → 416 → 422**. The median instruction reduction in the latest refinement round was 21.5%.

## Rewrite DPO: fewer wins, but much deeper ones

Same adapter, rewrite task (`dpo-typical` vs `val-typical-base`), 97 problems:

| Rewrite | Untrained, greedy | DPO, greedy | Untrained, best of 8 | DPO, best of 8 |
|---|---|---|---|---|
| originals / strong-correct / strong wins | 61 / 59 / 24 | 24 / 21 / 19 | 91 / 88 / 66 | 44 / 39 / 34 |
| Median cut per win | 8.1% | 41.9% | 13.8% | 45.1% |
| Average cut over all problems | 3.0% | 9.2% | 14.4% | 17.5% |
| Wins matching or beating the best human | 0 | 11 | 4 | 19 |
| Median share of the best-human reduction captured | 0.15 | 1.02 | 0.29 | 1.03 |

Greedy status counts, untrained vs DPO:

| Status | Untrained | DPO |
|---|---|---|
| Example fail | 29 | 58 |
| Compile error | 7 | 12 |
| Heavier | 22 | 3 |
| Unchanged | 14 | 0 |
| Improvement | 24 | 21 |

**How to read it.**
- The untrained model makes many small, safe edits. DPO attempts big rewrites: they break more often (correctness collapsed), but when they work they reach the best human's level.
- Overall, DPO removes more instructions per problem (17.5% vs 14.4%).
- Training logs show over-optimisation (preference accuracy 0.875–1.0, margin about 45). That motivates the safer DPO run below.

## Runtime (the static-count vs speed question)

Each problem's best win, paired runtime interval vs the seed:

| Run, arm | Wins | Upper bound ≤ 1.0 (measurably faster) | Median ratio (interval midpoint) |
|---|---|---|---|
| From scratch, untrained, best of 8 | 16 | 1 | 1.000 |
| From scratch, trained, best of 8 | 28 | 3 | 0.999 |
| Rewrite, untrained, best of 8 | 66 | 7 | 0.998 |
| Rewrite, DPO, best of 8 | 34 | 13 | 0.991 |

- No win is slower: the ≤ 1.025 gate is part of the win definition.
- Most wins are runtime-neutral. The deep DPO rewrites give the most real speedups.
- We do not treat instruction count as a proxy for speed, which is why runtime is gated separately.

## Headroom and earlier baselines

- **Headroom.** The lowest-count accepted human is a median 61% leaner than the typical human (static count): 61.4% on the from-scratch problems and 60.6% on the rewrite problems.
- **Earlier fastest-human seeds** (rewrite, untrained): greedy 56/54/14, best of 8 93/91/49. DPO round 1 greedy 61/59/12. DPO round 2 greedy 30/28/13.
- **Teammate results** (see her report on branch `qwen-1.5b-experiments`):
  - 1.5B prompting: pass rates 10% / 8% / 11% for standard / assembly-aware / iterative refinement, with refinement costing 5.8 times the tokens.
  - Assembly GRPO on 14B: pass rate 35% → 39%, 12.86% fewer instructions after cleanup. But the correctness-only control already gets 9.15%, so the assembly reward adds only about 1%.

## Pending runs (queued for the teammate's account)

| Folder | What it tests |
|---|---|
| `efficient-base` | Untrained model with an explicit "write efficient code, fast I/O, no endl" prompt, from scratch. This is the key baseline: does prompting alone match training? |
| `generic-base` | Untrained model with the generic assembly-aware prompt, from scratch. |
| `scratch-scratchdpo` | DPO trained on statement-only prompts, tested from scratch. |
| `dpo-safe` | Safer DPO (more correctness pairs, beta 0.5, lr 5e-6), tested on rewrite and from scratch. |
| `grpo-1gpu` | GRPO rerun on one GPU, tested on rewrite and from scratch. |

Submit with `bash submit_tests.sh new` from a copy of the code on the cluster (see PROJECT_HANDOFF.md).

## Reproducing the tables

On NYU, from `~/projects/Assembly-Aware-Code-Gen`:

```
python bestof_tools/bestof.py summary --run $w/sft/runs/expert-iter.UMQOh4/<run>
python bestof_tools/reduction_report.py --humans dpo_humans/manifest.json $w/sft/runs/expert-iter.UMQOh4/{scratch-base,dpo-scratch,val-typical-base,dpo-typical}
```

`reduction_report.py` reads existing score files only. It does no compiling and needs no GPU.
