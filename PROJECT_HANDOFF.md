# Assembly-Aware-Code-Gen project handoff

Updated 2026-12-08 by Codex. This is the shared working record for Claude Code, Codex and Vedant. Job status below reflects the last evidence supplied from NYU. Add dated entries when files, jobs, decisions or results change. See [contributor instructions](AGENTS.md).

## What this project measures

We try to produce C++ that passes CodeNet tests and compiles to fewer weighted static assembly instructions without a material runtime penalty. There are two tracks. **Generation** starts from a problem statement. **Rewriting** starts from a known passing human C++ program and can also receive compiler assembly. Results across the two tracks have different inputs and baselines.

The audited original-example manifest has 538 ready training problems. The project also has 100 validation and 100 reserved evaluation IDs. Historical runs may use smaller cohorts or earlier suites. Use the manifest tied to the run. Preserve the distinction between original-example passes, correctness on stronger tests, static count reduction and measured speedup. The rewrite verifier uses a paired 95% wall-time ratio interval and requires an upper bound at or below 1.025 for a verified improvement. Check the run configuration for generation variants and report changes with and without newline cleanup where available.

## Where to start

| Area | Files |
| --- | --- |
| Project history and data setup | [Research procedure](RESEARCH_PROCEDURE.md), [NYU transfer](README_NYU_TRANSFER.md), [GRPO environment](README_GRPO_ENVIRONMENT.md) |
| Statement-only generation results and settings | [14B GRPO](README_QWEN14B_GRPO.md), [GRPO results](GRPO_RESULTS.md), [historical machine-readable run log](GRPO_RUN_LOG.json) |
| Teacher data and acceptance criteria | [Human optimization run log](HUMAN_OPTIMIZATION_RUN_LOG.md), [dataset audit](audit_human_rewrite_dataset.py), [pair review tools](rewrite_pair_review_tools/) |
| Rewrite prompts, assembly and LoRA training | [Rewrite pilot](rewrite_assisted_tools/pilot.py), [assembly context](rewrite_assisted_full_tools/assembly_context.py), [ordered SFT](rewrite_assisted_full_tools/train_full.py), [learning-rate comparison launcher](submit_ordered167_validation.sh) |
| Reward diagnostics and greedy check | [Sample calibration](rewrite_rl_calibration_tools/calibrate.py), [greedy comparison](rewrite_greedy_calibration_tools/check.py), [launch script](submit_rewrite_greedy_calibration.sh) |
| Correctness and optimization metrics | [Original suite](original_example_suite.py), [instruction scorer](step1c_weighted_asm.py), [runtime benchmark](benchmark_grpo_runtime.py), [rewrite source review](reports/qwen14b-rewrite-source-review-59976.md) |
| Pinned NYU scripts and helper snapshots | [Source bundles](nyu_bundles/README.md) |

## Results that guide the next run

- **Generation, 53453/53454.** The original full Qwen2.5-Coder-14B-Instruct GRPO arm started from base with fresh LoRA and trained on 538 problems. Validation had 42/100 original-example passes versus 40/100 for base, with a mean 8.07% cleanup-adjusted weighted-count reduction on 37 shared passes. Reserved evaluation had 39/100 versus 35/100. The rerun in job 64424 uses the same inputs, implementation and settings with learning rate raised from `1e-5` to `1e-4`. Its CPU scoring comparison still needs to be prepared.
- **Rewrite teacher.** GPT-OSS-120B produced 182 verified pairs from 411 eligible higher-count seeds, including eight from the earlier pilot and 174 from eight batches. A separate 127 training problems lacked an eligible higher-count seed. Pair review produced 182 structurally usable annotations, including 71 recovered by format repair. Full assembly plus target fit 59/182 at a 4096-token budget. Source-linked excerpts brought coverage to 167/182. Median changed-line coverage on the 108 added excerpt records was 31.1%. The first SFT epoch used the 59 full-assembly records first, then the 108 excerpt records. Later epochs shuffled.
- **Rewrite SFT, 62577 and 62585.** Qwen2.5-Coder-14B-Instruct learned from teacher explanations and optimized C++ targets. Both runs had 167 training records, three epochs and 126 updates. On matched, held-out 20-problem greedy validation, `2e-5` gave 14/20 original-example passes and 5/20 verified wins with median 33.72% count reduction among wins. `1e-4` gave 9/20 and 1/20 with 30.23% reduction on its win, despite lower training loss. Keep 62577 as the rewrite parent. A matched untuned baseline for these exact excerpt prompts is still open. A separate earlier full-assembly versus source-only pilot gave 16/20 versus 13/20 passes with four verified wins each.
- **Answer-assisted pilot, 60976 and 61276.** On 20 training problems, the trained model passed 14 independently and 18 including retries. Untuned passed 15 independently and 19 including retries. The retries supplied the verified optimized code and its assembly. Both arms rescued the same four. A static read-only byte table made one retry exceed context. This pilot measured assistance during inference. The separate playbook from the older adapter is a set of self-reported suggestions. The saved program diffs provide stronger evidence about behavior.
- **Rewrite RL calibration, 63821/63822.** Frozen 62577 generated four samples each on 16 training IDs outside the teacher's 182. Temperature 0.7, top-p 0.95 and completion cap 4096. Prompts contained the statement, passing seed and its assembly or excerpts. Scores were computed with zero optimizer updates. There were 13/64 original-example passes, 9/64 verified wins, and 6/16 problems with any pass. Every sample failed on 10/16. Wrong outputs accounted for 36 attempts, compiler errors for 10, and invalid output for five. Five groups had differing correctness rewards and six had differing full rewards. The earlier 182-problem GRPO attempt stopped during prompt preflight at 174/182 fitting, before optimizer updates.
- **External reference.** SuperCoder uses a different task and benchmark, producing assembly from C and a GCC assembly baseline. Its SFT targets came from the best verified candidate of eight. Its small GRPO–PPO gap makes reward and candidate quality higher priorities for our next rewrite experiment. [SuperCoder, sections 3.4 and 5.2](https://arxiv.org/html/2505.11480v3)

## NYU jobs and artifacts

On NYU, use `~/projects/Assembly-Aware-Code-Gen` and `work="${SCRATCH:-/scratch/$(id -un)}/assembly-aware"`. Paths below are relative to that scratch root.

| Job | Last evidence | Artifact |
| --- | --- | --- |
| 64424 | Submitted, last seen pending for resources | `grpo/runs/qwen14b-grpo538-lr1e4-assembly-64424/` |
| 64713 / 64714 | GPU greedy generation and dependent CPU evaluation submitted | `sft/runs/rewrite-rl-calibration.LM0AKF/calibration/greedy-check.*/greedy_comparison.json`. Match the run's `jobs.txt` to the job IDs. |
| 63821 / 63822 | Sample calibration completed | `sft/runs/rewrite-rl-calibration.LM0AKF/calibration/` contains `calibration_plan.json`, `reward_calibration.json`, `seeds/` and `trained/` |
| 62577 / 62585 | Ordered rewrite SFT completed | `sft/runs/rewrite-ordered167-62577/training/adapter` and `sft/runs/rewrite-ordered167-lr1e4-62585/` |
| 62591–62593 | Matched 20-problem learning-rate validation completed | `sft/runs/rewrite-lr-validation.23mTVT/comparison_summary.json` |
| 60375 / 60529 and format recovery | Pair review completed | `gptoss120b/datasets/pair-review-182.OJakh4/` |
| 53453 / 53454 | Original-generation baseline and scoring completed | `grpo/runs/qwen14b-grpo538-assembly-53453/` and `grpo/reviews/qwen14b-grpo538-53454/summary.json` |

```bash
cd "$HOME/projects/Assembly-Aware-Code-Gen"
squeue -j 64424,64713,64714 -o "%.10i %.28j %.14T %.12M %R"
sacct -X -j 64424,64713,64714 --format=JobID,JobName%30,State,Elapsed,ExitCode
tail -n 30 logs/qwen14b-grpo538-lr1e4-64424.out \
  logs/rewrite-greedy-gen-64713.out logs/rewrite-greedy-eval-64714.out
```

A log may appear after node configuration finishes. Use `squeue` to distinguish configuring from running. Repeated config restarts, `NODE_FAIL` and no log occurred during earlier NYU cloud node provisioning. Inspect `scontrol show job JOBID` and confirm the current submit date when `sacct -D` returns historical duplicate IDs.

## Where to resume

1. Read the greedy comparison for the same 16 inputs as sampled calibration. Compare one greedy attempt with the first sample at equal attempt count. Also report how many problems pass among any of four samples and which all-fail groups greedy rescues.
2. Reuse saved rewrites for a CPU audit. For recurring failures, run the original seed and candidate on the same test and identify the first behavioral difference with a source diff. Prior review found errors in tie handling, state update order and signed arithmetic. Distinguish repeated mistakes across samples from failures tied to a seed or a prompt.
3. If the audit supports it, pilot a correctness reward with partial test credit against the existing binary reward. Freeze the adapter, prompts and rollout budget, and keep verified optimization credit gated on full test pass, lower weighted count and the runtime margin. Candidate arms discussed are correctness-only GRPO, correctness plus optimization GRPO, and PPO with the same combined reward. These arms are proposals. Measure transfer on fresh held-out rewrite problems.
4. When 64424 has saved generations, reproduce the 53454 scoring comparison on the same 100 validation IDs. Check matching prompts and record original-example passes, shared-pass count changes, raw and cleanup-adjusted metrics, and timing. Keep this comparison in the generation track.

## Activity

- **2026-12-08 · Codex.** Added Claude Code onboarding, shared contributor instructions and this experiment record. Published local experiment scripts, reports and source bundles with the existing teacher batch log. NYU statuses are from the latest supplied terminal output.
- **2026-12-08 · Claude Code.** Prepared, not submitted: stronger correctness tests from agreeing human solutions ([guide](README_DIFFTEST.md), `difftest_tools/difftest.py`, `nyu_difftest_build.sbatch`, `nyu_difftest_rescore.sbatch`, `submit_difftest.sh`, `test_difftest.py`). The Mac `select` step packed 6 accepted C++ humans for each of the 647 training and validation problems (3,882 files; evaluation excluded) into `transfers/difftest_humans.zip`, SHA-256 `bf859c1a…`. Bundle `transfers/nyu_difftest.zip`, SHA-256 `944631534b33c641…`. On NYU, the CPU build keeps a mutated example input only when at least 3 humans that pass all audited originals agree on its output. The dependent rescore reruns the 63821 calibration samples and any greedy check against those tests and lists earlier verified wins that fail them. Local check: GCC 13, statement examples rather than the audited suite. 40/40 sampled problems got tests (median 76). The p03131 signed-shift rewrite passes all originals and fails generated input `1 3 12`. Next: `bash submit_difftest.sh`, then send back the `manifest.json` summary and the `rescore-*.json` summary blocks.
- **2026-12-08 · Claude Code.** The first `submit_difftest.sh` was rejected at submission ("Memory specification can not be satisfied") because the build asked for 32G on `n2c48m24`. The build now asks for 16 CPUs and 16G, under the 24G an earlier job on that partition used. Replacement `transfers/nyu_difftest.zip` holds only that change; on NYU the same edit is a one-line `sed`.
- **2026-12-08 · Vedant / Claude Code.** Submitted the human-agreement tests: CPU build 65935 and dependent rescore 65936. Output `difftest/human-agreement-v1/` (manifest.json, rescore-calibration-samples.json, rescore-greedy-check.*.json, jobs.txt). Result pending.
- **2026-12-08 · Vedant / Claude Code.** Observed the matched greedy check after the fix: generation 65873, evaluation 65874, 16 calibration IDs, adapter 62577, original examples only. Passes: greedy 5/16, first sample 6/16, any of four samples 6/16. Verified wins: greedy 4/16, first sample 3/16, any of four 4/16. Greedy alone solved p04017, where all four samples failed; the first sample alone passed p01163 and p03822. Sampling adds little at this size, and correctness, not decoding, is the limit. The difftest rescore 65936 also scores every `greedy-check.*/greedy/` folder against the stronger tests.
- **2026-12-08 · Vedant / Claude Code.** Observed difftest build 65935. Tests were built for 633 of 647 problems: training 533/547 (median 141 tests per problem) and validation 100/100 (median 131). Of the rest, 9 training problems had no audited original-example suite, the same 9 outside the 538, and 5 problems had no input that every human agreed on. Of about 97k mutated inputs, 13,444 were rejected for human disagreement, 9,604 for a human runtime error and 269 for empty output. Output `difftest/human-agreement-v1/manifest.json`. Rescore 65936 pending.
- **2026-12-08 · Vedant / Claude Code.** Observed difftest rescore 65936 on the 63821 calibration samples. Of 59 saved candidates, 49 compiled and 13 passed the originals; 12 of those also passed the generated tests, so there was 1 false pass. All 9 earlier verified wins survived. 4 of 31 seeds failed some generated tests: p03040, p03409, p03747 and p04017. Those inputs are probably invalid, since humans can agree on input that breaks a constraint, or the seed differs there. The greedy rescore then crashed because `greedy_comparison.json` stores `problems` as a count. Fix in `transfers/nyu_difftest_rescore_fix.zip`: the greedy lookup is corrected, seeds run first, and for each problem, generated tests its seed fails are left out of its rewrites (`--keep-seed-failures` restores them). The greedy step now also passes `--seeds`. Next: rerun only the rescore and inspect the 4 seeds' first failures.
