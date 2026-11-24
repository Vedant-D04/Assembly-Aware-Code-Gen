# Shared project checklist

Assembly-Aware Code Generation through Reinforcement Learning

Last reviewed: 2026-11-23. Status reflects work confirmed in our shared records;
only work completed together in this chat is checked. Each teammate can update
their own progress after confirming results.

## Completed

- [x] Prepare CodeNet C++ problems, test paths and human reference data. (Vedant)
- [x] Build compilation, output checking and weighted assembly scoring: default 1, multiply 3, divide 10. (Vedant)
- [x] Run initial model trials and the full Qwen14B baseline. (Vedant)
- [x] Set up NYU containers, Python environment, GPU jobs and dataset transfer. (Vedant)
- [x] Recompile and benchmark 182 saved human/14B pairs on NYU; produce reports. Human references were selected as fastest on Jackal, not by a new NYU search. (Vedant)
- [x] Run the initial 10-problem Qwen1.5B-Instruct standard-prompt trial; retain its failures for diagnosis. This is not the full baseline. (Vedant)

## Remaining

- [ ] Audit dataset quality and freeze problem-level train/validation/test splits; use original dataset samples only and document their limited correctness coverage. (Vaanya lead; both review)
- [ ] Establish the fixed Qwen1.5B starting baseline: correctness/sample-pass rate, weighted count, runtime and generated tokens. (Vaanya)
- [ ] Run controlled standard versus assembly-aware prompting on the same problems and model revision. (Vaanya)
- [ ] Implement and evaluate iterative compiler-feedback optimisation without weight updates. (Vaanya)
- [ ] Finalise and validate the reward: correctness, runtime, instruction count and generation-token penalty; specify the human reference and timing rule. (Vedant lead; both review)
- [ ] Implement GRPO with checkpointing, resume and diagnostics; check that sampled candidates provide a useful learning signal before scaling. (Vedant)
- [ ] Run a small training pilot, review results and complete the agreed training run. (Vedant)
- [ ] Evaluate held-out problems: starting 1.5B, both prompt approaches, iterative optimisation and RL; compare with available human/14B references. (Vaanya lead; both review)
- [ ] Complete reward ablations and analyse correctness, runtime, instruction-count and token-cost tradeoffs. (Both)
- [ ] Finish final plots, report, limitations and presentation. (Both)

## How we maintain this

Either teammate can edit this file on GitHub using the pencil icon, change
`[ ]` to `[x]`, and commit the update. Add a short result link or run path next
to each newly completed item and update the review date. If branch protection
requires it, open a pull request and have the other teammate merge it.

Before editing locally, pull the latest changes; commit and push only the
intended files. Keep datasets, model weights and environments out of Git.
Mark a task complete only when its run or deliverable exists, not when its
script has merely been written. Add blockers or revised scope beside an open
item rather than checking it off. Owners follow the submitted proposal and
can be changed by agreement.

Reference results: the NYU recheck found humans measured faster on 173/182,
using fewer weighted instructions on 157/182, and both on 154/182. Median
per-problem reductions were 13.39% in measured runtime and 51.86% in weighted
count. These are original-sample comparisons, not full correctness guarantees
or statistically confirmed speedups. The `recheck14b` report folder is shared
separately; its presence in a local checkout does not mean it is on GitHub.
