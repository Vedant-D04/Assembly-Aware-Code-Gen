# Related work: everything collected so far (Assembly-Aware-Code-Gen)

Compiled 2026-12-13. Three parts:
- Part A: papers to cite, grouped by the role they play in the report. A paper is marked "verified" if its arXiv ID was checked against arxiv.org today.
- Part B: the two entries already in `references.bib`.
- Part C: the earlier literature review of RL rewards for code (2026-12-01), copied verbatim.

What the related-work section still lacks: everything in Part A groups 1, 2, 3 and 5. The handoff notes that "Related Work is empty" in the report draft.

---

## Part A: papers to cite, grouped by role

### Our project in one line (for positioning)
We fine-tune Qwen2.5-Coder-14B-Instruct (LoRA) with DPO on its own verified wins, where a win is a correct program (strong human-agreement tests), no slower (runtime gate 1.025), with a lower weighted static x86 instruction count under GCC -O3. We evaluate on CodeNet (AtCoder/AIZU) problems in two settings: rewriting a typical human solution, and writing from scratch.

How we differ from prior work:
- Our target is a *static compiler-output* signal: assembly size with costlier multiplies and divides. Prior work mostly targets measured runtime or speedup.
- Our training data comes from the model's own verified samples (expert iteration plus DPO), not from human-written fast/slow pairs.
- We check portability across 7 compiler setups (GCC 13 O3/O2/Os, clang 18 O3/O2, ARM64 GCC/clang).

### 1. Code efficiency: benchmarks and methods (closest related work)
| Paper | arXiv | Status | Why we cite it |
|---|---|---|---|
| Shypula et al., *Learning Performance-Improving Code Edits* (PIE), ICLR 2024 | 2302.07867 | verified | The closest prior work. C++ CodeNet slow→fast human edit pairs, measured with the gem5 simulator. Uses prompting, retrieval, fine-tuning and self-play. We differ: compiler-output metric, self-generated pairs, DPO. |
| Huang et al., *EffiBench: Benchmarking the Efficiency of Automatically Generated Code* | 2402.02037 | verified | Shows LLM code is less efficient than canonical human solutions (time and memory). Motivates the problem. |
| Du et al., *Mercury: A Code Efficiency Benchmark for Code LLMs* | 2402.07844 | verified | Runtime-percentile efficiency benchmark. Includes DPO/SFT baselines for efficiency, which is a direct comparison point for our DPO. |
| Waghjale et al., *ECCO: Can We Improve Model-Generated Code Efficiency Without Sacrificing Functional Correctness?*, EMNLP 2024 | 2407.14044 | verified | Finds that efficiency gains often cost correctness. This matches our DPO correctness collapse and the safer-DPO trade-off. |
| Huang et al., *EffiLearner: Enhancing Efficiency of Generated Code via Self-Optimization*, NeurIPS 2024 | 2405.15189 | verified | Self-optimization using execution profiles: a prompting/iterative alternative to training. |
| Huang et al., *Effi-Code: Unleashing Code Efficiency in Language Models* | 2410.10209 | verified | Fine-tunes on self-optimized efficient code. Closest in spirit to our expert iteration, but uses runtime, not assembly. |

### 2. LLMs and compilers / assembly
| Paper | arXiv | Status | Why we cite it |
|---|---|---|---|
| Cummins et al., *Large Language Models for Compiler Optimization* | 2309.07062 | verified | LLM predicts LLVM pass lists to reduce code size, using an instruction-count target as we do, but optimizes the compiler, not the source. |
| Grubisic et al., *Compiler Generated Feedback for Large Language Models* | 2403.14714 | verified (found today) | Feeds compiler output back to the LLM to improve code-size optimization. Closest to our "compiler feedback" refinement step. |
| Cummins et al., *Meta Large Language Model Compiler: Foundation Models of Compiler Optimization* | 2407.02524 | verified | Models pretrained on LLVM-IR and assembly for code-size tuning and disassembly. Shows assembly-level signals are learnable. |
| Mankowitz et al., *Faster sorting algorithms discovered using deep reinforcement learning* (AlphaDev), Nature 618, 2023 | not on arXiv (Nature) | cited in our proposal; check the DOI | RL that discovers shorter assembly sort routines. The proposal's main motivation. We apply the same objective (fewer instructions) to LLM-written source code.
| Classic superoptimization: Massalin 1987 (*Superoptimizer*, ASPLOS); Schkufza, Sharma, Aiken 2013 (*Stochastic Superoptimization*, ASPLOS, STOKE) | not on arXiv | from memory, check venue details | Background: the search for the shortest equivalent instruction sequence. Our metric is in the same spirit, at the source level. |

### 3. GPU / CUDA efficiency (for the "applications" and future-work slides)
| Paper | arXiv | Status | Why we cite it |
|---|---|---|---|
| Ouyang et al., *KernelBench: Can LLMs Write Efficient GPU Kernels?*, ICML 2025 | 2502.10517 | verified | Efficiency-centric benchmark for CUDA kernels. Supports the claim that the method could extend to GPU code. |

### 4. RL and preference training for code
| Paper | arXiv | Status | Why we cite it |
|---|---|---|---|
| Rafailov et al., *Direct Preference Optimization* | 2305.18290 | well known; ID from memory | The method we use. |
| Shao et al., *DeepSeekMath* (introduces GRPO) | 2402.03300 | well known; ID from memory | Our GRPO baseline. |
| Le et al., *CodeRL* | 2207.01780 | in the earlier review | RL from unit-test feedback. |
| Liu et al., *RLTF: Reinforcement Learning from Unit Test Feedback* | 2307.04349 | cited earlier in thread | Fine-grained test-feedback rewards. |
| Yu et al., *DAPO* | 2503.14476 | in the earlier review | GRPO variant. |
| *SuperCoder: Assembly Program Superoptimization with Large Language Models* | 2505.11480 | verified (title) | RL to make LLMs emit faster *assembly*. Very close in goal; we work at the source level instead. |
| Pass-rate reward (Li et al. 2026), VeRPO, CodeLift, DeepCoder, small-model verification | see Part C | in the earlier review | Reward-design discussion for why GRPO stayed at base level. |

### 5. Models, data and infrastructure
| Paper | arXiv | Status |
|---|---|---|
| Hui et al., *Qwen2.5-Coder Technical Report* | 2409.12186 | already in references.bib |
| Puri et al., *Project CodeNet* | 2105.12655 | already in references.bib |
| Hu et al., *LoRA* | 2106.09685 | well known; ID from memory |
| Kwon et al., *vLLM / PagedAttention* | 2309.06180 | well known; ID from memory |
| Ahmad et al., *OpenCodeReasoning* (Nemotron) | 2504.01943 | cited earlier in thread (we ran a Nemotron 14B baseline) |
| Expert iteration / rejection-sampling fine-tuning: Anthony et al. 2017 *Thinking Fast and Slow with Deep Learning and Tree Search* (1705.08439); Zelikman et al. 2022 *STaR* (2203.14465) | IDs from memory | Justifies the harvest-then-train loop. |

### Suggested structure (3 paragraphs)
1. **Efficient code generation.** EffiBench and Mercury show LLM code is inefficient. PIE, EffiLearner, Effi-Code and ECCO try to fix it with human pairs, self-optimization or fine-tuning, measured by runtime. ECCO notes the efficiency-correctness tension, which we also observe.
2. **LLMs and compilers.** Cummins 2023, compiler feedback (2403.14714) and LLM Compiler optimize compiler passes or IR. SuperCoder and classic superoptimization work on assembly directly. We instead use the compiler's output as a *training signal* for source code, so the result stays portable C++ (checked on 7 setups).
3. **Training signals for code.** CodeRL, RLTF and GRPO/DAPO with test rewards, the reward-density debate (Part C), DPO, and expert iteration. We find that offline DPO on self-verified wins beats online GRPO in our budget.

---

## Part B: current references.bib
@article{hui2024qwen25coder,
  title = {Qwen2.5-Coder Technical Report},
  author = {Hui, Binyuan and others},
  journal = {arXiv preprint arXiv:2409.12186},
  year = {2024},
  url = {https://arxiv.org/abs/2409.12186}
}

@article{puri2021codenet,
  title = {Project CodeNet: A Large-Scale AI for Code Dataset for Learning a Diversity of Coding Tasks},
  author = {Puri, Ruchir and others},
  journal = {arXiv preprint arXiv:2105.12655},
  year = {2021},
  url = {https://arxiv.org/abs/2105.12655}
}

---

## Part C: earlier literature review (verbatim copy of LITERATURE_REVIEW_CODE_RL_REWARDS.md)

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
