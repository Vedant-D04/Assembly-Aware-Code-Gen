# Must-show results for the presentation (16 Dec) and report (20 Dec)

From Vedant, 2026-12-12. These are our strongest results, and **every table below must appear in the slides and the report**.

How to use this file:
- Each section is one slide.
- The table is the slide content, ready to paste. The last column says why that line matters; use it as speaker notes or report text, not on the slide.
- Full tables are in [RESULTS_SUMMARY.md](RESULTS_SUMMARY.md). Raw history and job IDs are in [PROJECT_HANDOFF.md](PROJECT_HANDOFF.md).

## Read first: four rules for quoting any number

| Rule | What to say | Why |
|---|---|---|
| Win definition | A **win** must pass the original examples and the strong human-agreement tests, use fewer weighted assembly instructions than a typical human solution, and be no slower (paired runtime test, 95% upper bound ≤ 1.025). | This is what makes every number credible. Put it on its own slide before the results. |
| Split | All numbers are on the **validation** split: 100 problems from scratch, 97 for rewrite. The evaluation split is held out for the final check. | Calling these "test" results would be wrong, and a grader may ask. |
| Baseline | "Typical human" means a correct submission just below the median instruction count for that problem. The best human is shown separately as the ceiling. | Typical code is what people normally write, which is the fair bar. The best human is an upper bound. |
| Correctness | Quote correctness on the strong tests, not "passes the examples". | Examples are a weak bar and easy to attack. |

---

## Slide A. Headline: training makes the model write leaner code from scratch

The model sees only the problem statement, never any human code. 100 validation problems, best of 8 samples.

| Metric | Untrained | Trained (DPO) | Why show this line |
|---|---|---|---|
| Problems won | 16 | **28** (+75%) | The main claim: after training, the model beats typical human code on 12 more problems, without being shown any code to fix. |
| Median instruction cut per win | 9.4% | **18.7%** | Wins are about twice as deep, not just more frequent. This blocks the objection "the wins are trivial". |
| Average cut over all 100 problems (no win counts as 0) | 3.3% | **7.1%** (2.2×) | One number that combines how often and how much. Best single summary of overall benefit. |
| Wins matching or beating the best human | 2 | **6** | The trained model sometimes reaches the best code anyone wrote for that problem. |
| Share of the best-human reduction captured (median) | 27% | **45%** | Says how far toward the ceiling the model gets. The ceiling is a 61% median cut, so 45% of it is substantial. |

**Key message:** the model was trained only on rewrite pairs, yet it writes leaner code from a bare statement. Lead the results section with this slide.

## Slide B. When it solves a problem, the trained model's code is usually leaner

Same runs as slide A.

| Metric | Untrained | Trained | Why show this line |
|---|---|---|---|
| Problems solved (pass strong tests), best of 8 | 49 | 44 | Shows the correctness cost honestly: only 5 problems. Pre-empts "you traded correctness for wins". |
| Win rate on solved problems, best of 8 | 16/49 = **33%** | 28/44 = **64%** | Separates "can it solve it" from "is the code lean". Correctness barely moves while this doubles, which is the clearest sign the model's default style changed. |
| Win rate on solved problems, one attempt | 10/38 = 26% | 14/36 = 39% | The same effect without best-of-8 selection, so it isn't an artifact of sampling. |

**Note:** the two models solved slightly different problem sets, so call this a descriptive ratio. Slide C provides the significance.

## Slide C. The gain holds problem by problem

Wins compared on the same problems, untrained vs trained, from scratch.

| Setting | Both won | Untrained only | Trained only | Sign test p | Why show this line |
|---|---|---|---|---|---|
| Best of 8 | 16 | 6 | **16** | **0.052** | Answers "is 16 → 28 just noise?" The trained model wins on 16 problems the untrained one doesn't, against 6 the other way. |
| One attempt | 4 | 6 | **13** | 0.17 | Same direction with a single attempt: consistent, though not significant alone. |

**Say it as:** "a strong trend, p = 0.052". Showing the p-value openly earns more credibility than hiding it.

## Slide D. The code itself changed

Single-attempt programs from scratch, 100 problems, counted over all programs.

| Feature in the program | Untrained | Trained | Why show this line |
|---|---|---|---|
| Fast I/O (`ios::sync_with_stdio(false)`) | 10 | **29** | The model adopted a well-known performance habit without being asked. |
| `endl` (forces a slow flush) | 83 | **55** | It dropped a classic inefficiency. Any programmer in the room recognises this. |
| `vector` | 72 | 60 | It uses fewer unnecessary containers. |
| `scanf`/`printf` | 0 | 3 | Small, but new behaviour that never appeared before training. |
| Median program length (lines) | 39 | **26** | Programs are a third shorter: leaner code is visible even without compiling. |

**Add one before/after code snippet** for the same problem next to this table. It will be the most memorable slide.

## Slide E. The verifier unlocks skill the model already has

Untrained model, rewriting typical human code, 97 problems.

| Setting | Wins | Why show this line |
|---|---|---|
| One attempt | 24 | The model shows its optimisation skill only about a quarter of the time on its own. |
| Best of 8, compiler and tests pick | **66** | Two thirds of problems have a winning sample. The skill is there; the verifier extracts it. This is the engine of the whole method: these selected wins become the training data. |

## Slide F. Rewrite DPO: fewer wins, but much deeper ones

Rewrite task, 97 problems, best of 8.

| Metric | Untrained | DPO | Why show this line |
|---|---|---|---|
| Problems won | 66 | 34 | Be upfront: by win count alone, DPO looks worse on rewrite. |
| Median cut per win | 13.8% | **45.1%** | The twist: DPO's wins are three times deeper. |
| Average cut over all problems | 14.4% | **17.5%** | Despite half the wins, DPO removes more instructions overall. |
| Wins matching or beating the best human | 4 | **19** | DPO's wins usually reach the best code any human wrote. |
| Share of the best-human reduction captured (median) | 29% | **103%** | Its typical win is as lean as the best human solution. |
| Single-attempt programs failing the examples | 29 | 58 | The cost: ambitious rewrites break more often. This motivates our safer DPO run. |

**Key message:** the untrained model makes many small, safe edits; DPO learned to attempt big rewrites. An honest trade-off like this scores better than a clean-looking table.

## Slide G. Runtime: fewer instructions never made code slower

Each problem's best win, paired runtime test against the typical human solution.

| Run | Wins | Measurably faster (upper bound ≤ 1.0) | Median runtime ratio | Why show this line |
|---|---|---|---|---|
| From scratch, trained | 28 | 3 | 0.999 | The headline wins cost no speed. |
| Rewrite, untrained | 66 | 7 | 0.998 | Small edits are runtime-neutral. |
| Rewrite, DPO | 34 | **13** | **0.991** | Deep rewrites bring real speedups: 13 of 34 are measurably faster. |

**Key message:** this slide answers the professor's only concern from the proposal: *"reducing static assembly instruction count does not necessarily improve actual execution performance."* Say explicitly that we never assume fewer instructions means faster. We measure runtime and reject any slower program.

---

## Supporting slides (show if time allows; must be in the report)

| Result | Numbers | Why include it |
|---|---|---|
| Headroom (motivation) | The best human is a median **61%** leaner than the typical human. | Shows the problem is real: typical code leaves a lot on the table. |
| Expert-iteration dataset | Training problems with a verified win: **393 → 416 → 422** of 530; median cut in the latest round **21.5%**. | A reusable dataset contribution, and it shows the loop keeps finding wins. |
| Prompting a small model | 1.5B pass rate: **10%** standard, **8%** assembly-aware prompt. | Asking for efficiency in the prompt doesn't help a small model. |
| Iterative refinement | **11%** pass rate at **5.8×** the tokens. | Feedback loops at inference time are expensive. Training is a one-time cost. |
| Assembly-reward GRPO | About **+1%** over a correctness-only control. | Shows that reward design matters, which links to the professor's feedback. |

## Still missing (high priority, queued for the teammate's account)

| Run | Question it answers | Why it matters |
|---|---|---|
| `efficient-base`, `generic-base` | Would just asking the untrained model for efficient code match training? | The first question we will get in Q&A. If the prompted model stays well below 28 wins, slide A holds without qualification. |
| `dpo-safe`, `grpo-1gpu` | Can we keep DPO's deep wins without the correctness collapse? | Turns slide F from a trade-off into a fix. |

## Suggested slide order

| # | Slide | Source |
|---|---|---|
| 1 | Motivation and headroom | Supporting table |
| 2 | Simple fixes fall short | Supporting table |
| 3 | Method: verifier, best of 8, expert iteration, DPO, and the win definition | Rules table |
| 4 | The verifier unlocks hidden skill (24 → 66) | Slide E |
| 5 | **Headline: from scratch** | Slide A |
| 6 | Win rate on solved problems | Slide B |
| 7 | Paired test | Slide C |
| 8 | Style shift and code snippet | Slide D |
| 9 | Rewrite DPO: depth vs correctness | Slide F |
| 10 | Runtime: answering the feedback | Slide G |
| 11 | Limits and next steps | Still-missing table |
