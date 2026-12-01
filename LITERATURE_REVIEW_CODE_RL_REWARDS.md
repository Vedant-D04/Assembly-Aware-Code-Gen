# Code-generation RL rewards: evidence and project decision

Reviewed 2026-12-01. This is a focused review of relevant primary papers and
authors' technical reports, not a claim of an exhaustive survey or a universal
state-of-the-art ranking. The studies span different languages, model sizes,
test suites and compute budgets. Recent 2026 arXiv papers are treated as
research reports, not assumed to have peer-reviewed acceptance.

## Recommendation

Do not replace the current correctness gate with raw test-pass fraction as the
default on the assumption that denser rewards necessarily improve correctness.
Evidence supports testing it, but not assuming it wins. The recommended next
step is a supervised correctness warm-up and independent validation, followed
by a controlled reward comparison if the starting policy improves. Graded
execution failures are a practical first alternative; raw pass fractions remain
a separate experimental arm conditional on useful diagnostic evidence.

This is a project-specific judgment, not a result established by a single
paper. No reward, environment or training script is changed by this review.

## What “partial reward” can mean

- Test-fraction reward: K/N when K of N examples pass.
- Graded failure outcomes: distinguish invalid syntax, runtime failure, wrong
  output and full success without estimating a fraction.
- Process or difficulty-aware feedback: weight individual tests, intermediate
  states or execution traces, sometimes using a learned critic.

These methods are not interchangeable. A gain from one is not evidence that
simply returning K/N will help our GRPO run.

## Primary evidence

### 1. Controlled pass-rate comparison — Li et al., May 2026

[Exploring Pass-Rate Reward in Reinforcement Learning for Code Generation](https://arxiv.org/html/2605.02944v1)
compares binary and test-fraction rewards under GRPO and RLOO, including multiple
models and difficulty-reweighted/two-stage variants. Partial rewards sometimes
accelerate early learning but do not consistently improve final pass metrics.
Its analysis finds that additional reward variation need not direct updates
toward full correctness. Experiments use 16 rollouts per problem and stronger
models than ours. This is the most direct caution against automatically choosing
K/N; it does not prove every partial-reward design fails.

### 2. VeRPO — Wang et al., May 2026 revision

[Beyond Binary: Turning Partial Success into Dense Verifiable Rewards](https://arxiv.org/html/2601.03525v3)
reports benefits from difficulty/density-calibrated test feedback combined with
a global correctness signal. It also finds naive pass fractions can underperform
the binary baseline. Its main setup uses Qwen3-8B, about 7.4K TACO problems and
10 rollouts per problem, with single- and multi-turn settings. This supports
carefully calibrated partial feedback, not a drop-in K/N replacement. Our few
examples and four rollouts provide much weaker data for estimating test weights.

### 3. CodeLift — Xu et al., October 2026 revision

[CodeLift: Your Test Suite Is Secretly a Dense SWE Curriculum](https://arxiv.org/html/2610.17224v2)
groups tests and patches by execution behavior, then assigns difficulty-aware
weights and credit to intermediate repository snapshots. It reports improvements
over binary and pass-rate baselines on SWE benchmarks. The transferable insight
is to avoid letting many easy or redundant tests dominate the reward. Its
repository-agent setting differs substantially from our standalone C++ programs;
replicating the whole method is not justified by our current small test suites.

### 4. DAPO — Yu et al., May 2025 revision

[DAPO](https://arxiv.org/html/2503.14476v2) uses dynamic sampling to filter groups
whose binary outcomes are all zero or all one and refill batches with informative
groups. It addresses zero-advantage groups without densifying correctness rewards.
The central evaluation is mathematical reasoning, not our C++ setup. Adaptation
must cap rollout cost and revisit hard problems rather than silently abandon
them. Our passing groups can still have useful instruction-reward variation,
so a future filter must inspect the actual final rewards, not only pass counts.

### 5. DeepCoder — Together AI and Agentica, April 2025

The authors' [DeepCoder report](https://www.together.ai/blog/deepcoder) deliberately
uses pass-all verification, rejects proportional partial rewards, and emphasizes
test-suite quality. It requires at least five tests per problem and samples up
to 15 selected tests for rewards. Its 14B model and much larger training budget
are not comparable to our 1.5B experiment. This is a practical counterexample
to the claim that strong coding RL requires partial credit. Its five-test rule
is their recipe, not a universal safe threshold or a reason to invent tests here.

### 6. CodeRL — Le et al., NeurIPS 2022; foundational

[CodeRL](https://arxiv.org/html/2207.01780v3) uses outcome rewards of -1 for compile
errors, -0.6 for runtime errors, -0.3 for failed tests and +1 for full success,
together with supervised learning and a learned critic. It warm-starts with
reference programs. Its findings also warn that further supervised optimization
alone can degrade test performance. This supports supervised warm-up and graded
execution feedback as established ideas, not proof that copying its coefficients
or adding more SFT epochs is optimal for our model.

### 7. Small-model verification study — Skopin and Kotelnikov, May 2026

[Improving Small Language Models for Code Generation with Reinforcement Learning from Verification Feedback](https://arxiv.org/html/2605.30478v1)
studies LoRA, GRPO/GSPO and graded execution rewards on 0.6B/1B Python models.
Functional feedback is more reliable than static-analysis-only shaping; shorter,
cleaner outputs can coincide with worse correctness. Under stronger EvalPlus
checks, combined shaping does not consistently beat test-only rewards. This is
closer in model scale to our experiment, but not a controlled C++ replication or
evidence that per-test fractions outperform binary rewards.

## What follows for this project

Our completed run covered all 538 eligible training problems. Final validation
passes fell from 10/100 to 9/100. Cleanup explains the count reductions on seven
of eight matched problems; additional mean reduction beyond cleanup is 0.60%.
At an intermediate training snapshot, 233/329 groups had four failures.
That snapshot is not the complete-run zero-variance rate.

Our immediate problem is limited correct-solution coverage and weak verification,
not merely a lack of fractional reward values. Both binary and partial rewards
can overfit when the only feedback is public examples already present in the
prompt. Passing all examples is not proof of general correctness. The user's
decision to exclude unvalidated generated tests remains in force.

Compile failures, crashes and zero-test-pass programs can still all receive
zero under raw K/N, so fractional credit would not distinguish many candidates.
Few examples also provide coarse fractions and unstable difficulty estimates.
These are inferences from our pipeline and test availability, not universal
claims from the cited studies.

### Check the actual information before another GPU comparison

The current reward worker stops execution at the first failed example. That is
valid and efficient for the all-pass reward, but `tests_passed` in its IPC replies
is then a passed-prefix count, not the total number of cases the candidate would
pass. Do not divide that field by `tests_total` to retrofit K/N rewards.

Use a CPU-only replay of saved training completions on every original example,
starting with a random training-only subset. Reconstruct source from saved IPC
requests if needed. Keep original results unchanged. Measure:

- Groups with differing binary outcomes versus differing complete pass fractions.
- All-compile-failure, all-runtime-failure and all-zero-pass groups.
- Whether graded outcome categories add distinctions unavailable to binary rewards.
- The original-example count and correlated outcome patterns per problem.

This reveals whether partial credit provides additional variation. It cannot
establish that the new gradient direction improves held-out correctness; only
a controlled training comparison can do that.

### Recommended experiment order

1. Warm-start on accepted, audited human solutions from the 538 training IDs
   only. Retain full statements, constraints, original examples and proper chat
   formatting. Select duration through validation, not a copied epoch count.
   The small corpus may overfit; improvement is a hypothesis to verify.
2. Evaluate the supervised checkpoint against the original 1.5B on the same
   validation problems and all original examples. Keep it as an explicit
   baseline; do not attribute supervised gains to RL.
3. If the starting policy improves, compare correctness-only RL with binary
   outcomes against graded execution-failure feedback from the same checkpoint.
   Add bounded per-test partial credit only as a separate arm if replay suggests
   meaningful extra distinctions. Do not change optimizer, sampling and reward
   together. Published failure penalties are reproducible baselines, not optimal
   constants for this project.
4. Keep prompt, decoding, seed policy and original tests fixed. Match rollout/
   token budgets rather than only update counts, especially for dynamic sampling.
   Repeated seeds are preferable when budget permits. Report paired gained/lost
   validation problems; 100 problems and one run give uncertain comparisons.
5. Reintroduce instruction efficiency only for candidates passing every original
   example and meeting the runtime condition. Compare with the same warmed-up
   model and output-cleanup baseline. Any hybrid reward must keep every incorrect
   candidate's reward below the minimum full-pass reward; otherwise a cheap
   wrong solution could outrank a costly passing one. This separation still does
   not guarantee improved population-level pass rates or generalization.

No positive reward for compilation alone is selected here. Compilation/runtime
categories may supply less severe failure penalties, but “runs without crashing”
is not correctness. Keep the final 100 evaluation problems out of reward tuning.

## Decision

Raw partial-test reward is **worth a controlled ablation, not justified as the
default next direction**. Prioritize supervised warm-up, verification of its
held-out benefit, and a diagnostic of available reward information. Graded
execution feedback is the first practical reward alternative to investigate.
Advanced test weighting, process critics and more epochs are not automatic fixes.
