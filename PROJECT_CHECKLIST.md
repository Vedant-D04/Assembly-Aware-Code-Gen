# Shared project checklist

Assembly-Aware Code Generation through Reinforcement Learning

Last reviewed: 2026-12-01. Update this shared checklist as work progresses.
See [GRPO results](GRPO_RESULTS.md) and the [run log](GRPO_RUN_LOG.json) for
completed pilot results and exact job/artifact paths.

## Completed

- [x] Prepare CodeNet C++ problems, test paths and human reference data.
- [x] Build compilation, output checking and weighted assembly scoring: default 1, multiply 3, divide 10.
- [x] Run initial model trials and the full Qwen14B baseline.
- [x] Set up NYU containers, Python environment, GPU jobs and dataset transfer.
- [x] Recompile and benchmark 182 saved human/14B pairs on NYU; produce reports. Human references were selected as fastest on Jackal, not by a new NYU search.
- [x] Run the initial 10-problem Qwen1.5B-Instruct standard-prompt trial; retain its failures for diagnosis. This is not the full baseline.
- [x] Verify the transferred 547/100/100 split lists, source/sample hashes and zero split overlap; exclude three failed training human references (544 eligible).
- [x] Reproduce sample outputs and audited instruction counts for 16 training human references using host GCC 11.5.
- [x] Run the 64-candidate reward diagnostic and create a separate GRPO environment.
- [x] Complete one real GPU GRPO/LoRA step and confirm adapter parameters changed.
- [x] Complete 16- and 64-step pilots on 16 training problems with a fixed 20-problem validation subset; record positive and negative outcomes.
- [x] Evaluate the saved 64-step adapter on all 100 validation problems: base 17/100 passes, trained 15/100; mean count reduction 5.19% on 15 matched passes, median 0%.
- [x] Review supplied program diffs: four count reductions, eleven unchanged; identify the two lost passes and p02258's failure on another original example by static inspection.
- [x] Audit all recoverable original examples and recheck both saved validation arms (job 47449): 738 reference suites ready, 538 eligible training problems; base 10/100 and legacy trained 9/100 pass all originals.
- [x] Complete one-epoch GRPO on all 538 eligible problems and validate steps 200, 400 and final (job 48213): final 9/100 vs base 10/100 passes; mean instruction reduction 33.55% on eight matched passing problems only.
- [x] Review all eight final matched program pairs and gained/lost cases from the uploaded bundle; verify 22 source hashes. All eight remove endl; one also removes a redundant check. Identify the wrong-index and missing-header regressions.

## Remaining

- [x] Complete supervised warm-up on all 538 audited training references and validate three checkpoints on 100 problems. Base passed 10, and epochs 1–3 passed 10, 9 and 10.
- [ ] Compare sampled passing coverage before selecting a checkpoint for further RL.
- [ ] Resolve historical pilot overlap and document remaining dataset-quality and original-sample correctness limitations.
- [ ] Establish the fixed Qwen1.5B starting baseline: correctness/sample-pass rate, weighted count, runtime and generated tokens.
- [ ] Run controlled standard versus assembly-aware prompting on the same problems and model revision.
- [ ] Implement and evaluate iterative compiler-feedback optimisation without weight updates.
- [ ] Finalise and validate the reward: correctness, runtime, instruction count and generation-token penalty; specify the human reference and timing rule.
- [ ] Calibrate paired NYU execution-time measurements on the saved 14B validation outputs before scaling GRPO; report timing uncertainty and separate static-count gains from measured runtime gains.
- [ ] Verify checkpoint/optimizer resume; checkpoint saving and diagnostics are implemented, but resume has not been demonstrated.
- [x] Complete output-cleanup compiler ablation: seven trained counts match simple cleanup; one saves 14 more instructions. Mean residual reduction 0.60%, median 0%; all variants pass original examples.
- [ ] Use validation and cleanup-adjusted evidence to select settings/checkpoint; full training, source review and cleanup ablation are complete, but checkpoint selection remains open.
- [ ] Evaluate held-out problems: starting 1.5B, both prompt approaches, iterative optimisation and RL; compare with available human/14B references.
- [ ] Complete reward ablations and analyse correctness, runtime, instruction-count and token-cost tradeoffs.
- [ ] Finish final plots, report, limitations and presentation.

## How we maintain this

Either teammate can edit this file on GitHub using the pencil icon, change
`[ ]` to `[x]`, and commit the update. Add a short result link or run path next
to each newly completed item and update the review date. If branch protection
requires it, open a pull request and have the other teammate merge it.

Before editing locally, pull the latest changes; commit and push only the
intended files. Keep datasets, model weights and environments out of Git.
Mark a task complete only when its run or deliverable exists, not when its
script has merely been written. Add blockers or revised scope beside an open
item rather than checking it off.

Reference results: the NYU recheck found humans measured faster on 173/182,
using fewer weighted instructions on 157/182, and both on 154/182. Median
per-problem reductions were 13.39% in measured runtime and 51.86% in weighted
count. These are original-sample comparisons, not full correctness guarantees
or statistically confirmed speedups. See the [NYU recheck report](recheck14b/SUMMARY.md) and the
[project handoff](PROJECT_HANDOFF.md) for the latest experiment status.
