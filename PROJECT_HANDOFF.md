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
- **2026-12-08 · Claude Code.** Prepared, not submitted: step 2, greedy vs best-of-8 for adapter 62577 on the 100 validation problems, scored on the originals, the runtime gate and the human-agreement tests. Code `bestof_tools/bestof.py` (prepare, generate, score, summary), `run_bestof.sh`, `nyu_bestof_{prepare,generate,score,summary}.sbatch`, `submit_bestof.sh`, `README_BESTOF.md`, `test_bestof.py`. Generation uses the vLLM 0.15.1 image on `c24m170-a100-2` with tensor parallel 2 and LoRA, with the calibration's prompt rule (first option within 3,072 tokens), the model's repetition penalty and the HF per-draw seeds. Scoring runs as a 10-task CPU array. Output `sft/runs/bestof8-62577.*/run/bestof_summary.json`. Bundle `transfers/nyu_bestof8.zip`.
- **2026-12-08 · Vedant / Claude Code.** Observed the fixed difftest rescore. Calibration samples: 59 candidates, 13 pass the originals, 12 also pass the generated tests (1 false pass), and all 9 prior verified wins survive. 180 generated tests were left out because the problem's own seed fails them. Greedy check `greedy-check.3nucD5` (the 65873 run): 13 saved answers out of 16, 5 pass the originals and all 5 pass the generated tests (no false passes), and all 4 prior verified wins survive (59 tests left out). `greedy-check.QHCWEm` and `greedy-check.trkKV4` are empty folders from crashed runs, so their 0-candidate reports are expected. Conclusion: on this cohort, the originals rarely overstate correctness (1 of 18 passes). The seed failures on p03040, p03409, p03747 and p04017 are still unexplained.
- **2026-12-08 · Vedant / Claude Code.** Submitted step 2, best-of-8 vs greedy: prepare 66065, generate 66066, score 66067 (array 0-9), summary 66068. Run `sft/runs/bestof8-62577.6cwt7y/run/` (summary in `bestof_summary.json`). Result pending.
- **2026-12-08 · Vedant / Claude Code.** Best-of-8 prepare 66065 failed in 1 second: the NYU copy of `rewrite_assisted_full_tools/map_assembly.py` has no `compile_candidates`, so 66066-66068 were cancelled and no GPU time was used. Fix: the bundle now ships the Git version as `bestof_tools/bestof_map_assembly.py`, and `run_bestof.sh` no longer adds `rewrite_assisted_full_tools` to the path. NYU's own `map_assembly.py` is untouched. Replacement `transfers/nyu_bestof8_v2.zip`; resubmit with `bash submit_bestof.sh`, which makes a new run folder.
- **2026-12-08 · Vedant / Claude Code.** Second best-of-8 submission 66074-66077 cancelled by Vedant before it ran: the import check showed NYU's root `benchmark_grpo_runtime.py` lacks `human_runtime_gate`, which `human_rewrite_sft182_tools/mine_local_optimization_patches.py` needs, so scoring would have failed after generation. The NYU checkout's root modules are older than Git in places. v3 (`transfers/nyu_bestof8_v3.zip`) ships Git copies of all 22 project modules the CPU steps import in `bestof_tools/vendor/` (path order: sft182 tools, then vendor, then root), and `submit_bestof.sh` now runs `run_bestof.sh check` first and submits nothing if any import fails or the scorer hash differs.
- **2026-12-08 · Claude Code.** v3 submit stopped at the import check because the OOD Jupyter shell sets `SLURM_SUBMIT_DIR` to the dashboard folder. `run_bestof.sh` now changes to its own folder instead (one-line `sed` on NYU, committed here).
- **2026-12-08 · Vedant / Claude Code.** Submitted step 2 best-of-8 (third attempt, import check passed): prepare 66080, generate 66081, score 66082 (array 0-9), summary 66083. Run `sft/runs/bestof8-62577.L4BKru/run/`. Earlier folders `bestof8-62577.6cwt7y` and `bestof8-62577.lIKa2I` are failed/cancelled attempts. Result pending.
- **2026-12-08 · Vedant / Claude Code.** Observed step 2 best-of-8 (66080-66083, `sft/runs/bestof8-62577.L4BKru/run/bestof_summary.json`), adapter 62577, vLLM, 97 validation problems (3 prompts over 3,072 tokens: p02660, p02936, p03517). Correct on originals / correct on human-agreement tests / strong wins (verified win that also passes those tests): greedy 32 / 28 / 9; one sample 33 / 28 / 7; best of 2 47 / 40 / 13; best of 4 65 / 58 / 20; best of 8 76 / 70 / 26; greedy plus 8 76 / 70 / 27. Median best strong reduction 38-41%. Sampling helps a lot at this scale (strong-correct 28 to 70, strong wins 9 to 26), unlike the 16-problem calibration. The stronger tests matter: 49 of 286 original-example passes (17%) fail them (greedy 4/32, samples 45/254). Greedy failures: 45 fail the originals, 21 raise the count, 10 hit the 4,096-token limit, 7 do not compile. Samples: 135 of 776 do not compile and 52 have no extractable program. Greedy 32/97 is below the earlier HF 14/20, but cohort, prompt (that run used excerpts; this one uses full assembly when it fits) and engine all differ. An overlap check on the same 20 IDs is pending.
- **2026-12-08 · Vedant / Claude Code.** Observed: on the 20 problems of the earlier 14/20 HF validation, best-of-8 run L4BKru got greedy 8/20 and any-of-8 18/20 on the originals. The prompts differ. L4BKru used `rewrite_assisted_tools/pilot.py` `build_prompt`, a short instruction that also asks for a brief explanation. `train_full.py` imports the same builder for 62577's training (with `rewrite_assisted_tools` first on the path), so this is the training-time prompt. The 14/20 run used the longer prompt from `human_rewrite_sft182_tools/pilot.py` and asked for code only. Smaller differences from training: the excerpt prefix wording, and training compacted read-only byte tables before falling back to excerpts. Prepared, not submitted: a prompt A/B, `submit_bestof_prompt_ab.sh` (new `prepare-from` phase), that reruns greedy plus 8 samples with vLLM on those 20 problems using the 14/20 run's exact `prompt.txt` files, with seeds and scoring the same as L4BKru. Bundle `transfers/nyu_bestof8_v4.zip`.
- **2026-12-08 · Claude Code.** Step 3 (best-of-8 on training, then SFT on the best real wins) paused at Vedant's request until a headroom check. Partial code is committed: `bestof.py --split training|validation` and `run_bestof.sh` taking `BESTOF_SPLIT` and `BESTOF_ADAPTER`. There is no training script or submit chain yet. Headroom from `data/native_tradeoff_all_summary.json` (182 problems, native-input timing): 138/182 have a lower-count human within 2.5% of the fastest human time (median 18% fewer weighted instructions; 117 at ≥10%), and 104/182 within 1%. Only 22 validation problems are covered. A per-problem join with run L4BKru was requested.
- **2026-12-08 · Claude Code.** Prepared, not submitted: step 3, as agreed with Vedant. `submit_rs_step3.sh` chains best-of-8 with 62577 on the 538 training problems (30-shard scoring), then `bestof_tools/train_rs.py`: one best real win per problem (verified, passes the human-agreement tests, runtime bound ≤1.01, within 4,096 tokens) as `<pid>#self` records plus the 167 records from 62577's `snapshot.json`, trained as a fresh LoRA with the 62577 recipe (2e-5, 3 epochs). Then greedy vs best-of-8 on validation with the new adapter. Summaries add `arms_seed_count_50_plus`. The evaluation split is not touched. Bundle `transfers/nyu_rs_step3.zip`. Estimated GPU use is about 12 GPU-hours.
- **2026-12-08 · Vedant / Claude Code.** Submitted step 3: folder `sft/runs/rs-step3.AsybIm/`. Training best-of-8: prepare 66434, generate 66435, score 66436 (array 0-29), summary 66437. Select and train 66438. Validation best-of-8: prepare 66439, generate 66440, score 66441 (array 0-9), summary 66442. Result pending.
- **2026-12-08 · Vedant / Claude Code.** Step 3 recovery. Training score shards 66436_14, _15 and _21 were held by Slurm ("user env retrieval failed requeued held"); `scontrol release` and `scontrol update` both returned "Unspecified error". Shards 14, 15 and 21 were rerun as 66685 (`--wrap`, `--shards 30`), the held tasks and dependents 66437-66442 were cancelled, and the rest was resubmitted in the same folder `rs-step3.AsybIm`: training summary 66690 (afterany:66436, afterok:66685), select and train 66691, validation prepare 66692, generate 66693, score 66694 (array 0-9), summary 66695. Result pending.
- **2026-12-08 · Vedant / Claude Code.** Training summary 66690 was held by the same Slurm node error, so Vedant ran it in the OOD terminal: `train-bestof/bestof_summary.json`. In the 396 training problems with seed count ≥50 (394 with strong tests), correct on originals / correct on strong tests / strong wins: best of 1 –/89/23, best of 2 173/147/45, best of 4 233/205/73, best of 8 289/259/106 (median best strong reduction 31%). The all-problem arms were cut off in the pasted output. 66690-66695 were cancelled and resubmitted: select and train 66762, validation prepare 66763, generate 66764, score 66765 (array 0-9), summary 66766. Selection applies the ≤1.01 runtime bound and the 4,096-token cap, so fewer than 106 self-generated records are expected.
- **2026-12-08 · Vedant / Claude Code.** Count before the token cap, from the training scores: 76 problems have a real win within the 1% runtime bound (verified, passes the human-agreement tests). 26 of those are among the 167 teacher problems and 50 are new problems. The training set will have at most 243 examples (167 + 76); `sft/selection.json` gives the final count after the 4,096-token cap.
- **2026-12-09 · Vedant / Claude Code.** Step 3 training 69022 (2-GPU node, second GPU hidden) completed all 183 steps in 22 minutes, loss about 0.95 to 0.7. It was then killed by SIGTERM at 26m24s, before the adapter and the "completed" metadata were saved, so validation 69023-69026 was cancelled. Selection: 75 self-generated wins kept, 1 over the token cap, 448 problems with no qualifying win, 242 examples in total. Likely cause (Vedant): the cluster cancels jobs that leave an allocated GPU idle. Fix: `train_rs.py` honours `RS_SHARDED=1` (passed as `SINGULARITYENV_RS_SHARDED`) to run the existing `sft_warmup` two-GPU model split, with the same data, batch and optimizer, so both GPUs are used. Retrain goes to `sft2/`.
- **2026-12-09 · Vedant / Claude Code.** Two-GPU retry not used: Vedant heard the cluster flags GPUs under 50% utilization, and a model split would sit near 50% per GPU. Retrain resubmitted on one A100 with a 1-hour limit: train 69261 → `sft2/`, then validation prepare 69262, generate 69263, score 69264 (array 0-9), summary 69265 in `val-bestof/`. The `RS_SHARDED` switch stays in Git but is not used. Result pending.
- **2026-12-09 · Vedant / Claude Code.** Parallel two-GPU arm (model split via `SINGULARITYENV_RS_SHARDED=1`, `c24m170-a100-2`, 1-hour limit): train 69500 → `sft3/`, validation prepare 69501, generate 69502, score 69503 (array 0-9), summary 69504 in `val-bestof-2gpu/`. Same data and settings as the single-A100 arm (69261-69265). Whichever training job finishes first is kept, and the other arm's training job is cancelled, which takes its validation jobs with it.
- **2026-12-09 · Vedant / Claude Code.** Single-A100 retrain 69261 finished (left the queue, and the dependent validation prepare 69262 started), so the adapter is in `sft2/training/adapter`. The two-GPU arm 69500 was cancelled. Validation 69262-69265 is running.
- **2026-12-09 · Vedant / Claude Code.** Observed step 3 validation (69262-69265 all COMPLETED; 69500 cancelled), adapter `rs-step3.AsybIm/sft2/training/adapter`, same 97 validation problems, prompt, seeds and scoring as L4BKru. Correct on originals / strong-correct / strong wins, step 3 vs 62577 (L4BKru): greedy 44/42/9 vs 32/28/9; best of 1 42/36/10 vs 33/28/7; best of 2 50/44/12 vs 47/40/13; best of 4 63/57/19 vs 65/58/20; best of 8 73/66/25 vs 76/70/26; greedy plus 8 77/70/27 vs 76/70/27. Seed count ≥50 (74 problems): greedy 26/24/8, best of 8 51/46/23. Reading: rejection-sampling SFT made greedy much more often correct (strong-correct 28 to 42) but produced no more wins (9 to 9), and best-of-8 is flat. Most of the extra correct answers do not lower the count. The bottleneck is proposing cheaper rewrites, not correctness. Median greedy strong reduction 19%.
- **2026-12-09 · Vedant / Claude Code.** Greedy diagnostic, L4BKru vs step 3 validation (script `~/diag/greedy_diag.py` on NYU, read-only). Strong-correct greedy answers are not copies of the seed: line similarity median 0.11 before and 0.12 after, none ≥0.80. Before, the 28 split into 18 that raise the weighted count, 9 wins and 1 unchanged. After, the 42 split into 29 that raise it, 9 wins, 3 lowered but timing inconclusive (`inconclusive_deadline_fallback`) and 1 lowered but rejected by the runtime gate (reductions 7.8, 10.4, 36.7, 52.7%). So most of step 3's extra correct answers make the program more expensive. The 9 wins are not the same 9: 5 kept, 4 lost (p00836, p02247, p02256, p03611), 4 new (p00968, p02457, p02929, p03086). Per-problem moves: fail→fail 48, fail→ok 18, fail→win 3, ok→fail 5, ok→ok 13, ok→win 1, win→fail 2, win→ok 2, win→win 5. Conclusion: the model rewrites freely and correctly but does not know which direction lowers the count; SFT on wins alone does not teach that.
- **2026-12-09 · Vedant / Claude Code.** DPO pair count from the step 3 training best-of-8 (`train-bestof/scores`, 524 problems, script `~/diag/pair_count.py` on NYU). A win here is verified, passes the human-agreement tests and has runtime upper bound ≤1.01. 76 problems have a win, 46 have a win plus a strong-correct count-raising sample (58 one-to-one pairs) and 70 have a win plus an incorrect sample (87 pairs). 269 problems have a strong-correct count-raising sample but no win. Candidate statuses: 1,796 original_example_fail, 1,216 weighted_count_increased, 705 compile_error, 338 verified_improvement, 316 invalid_output, 157 response_truncated, 107 inconclusive_deadline_fallback, 60 unchanged, 20 rejected, 1 no_patch. Proposed DPO from the step 3 adapter (frozen reference, plus an SFT term on chosen), with human solutions that are cheaper and not slower as chosen for the 269 no-win problems. Awaiting Vedant's choice between human-chosen pairs and model pairs only.
- **2026-12-09 · Vedant / Claude Code.** Prepared, not submitted: step 4, preference training. Vedant chose human-chosen pairs, and needs results for a presentation on 16 Dec. Code is in `bestof_tools/dpo.py` (phases pack, humans, ceiling, train), with `run_dpo.sh`, `nyu_dpo_{humans,ceiling,train}.sbatch`, `submit_dpo.sh` and `test_dpo.py` (3 tests pass). Docs are in README_BESTOF.md.
  - Human data: the lowest weighted-count accepted human per problem comes from `data/qwen14b_baseline/comparison.csv`. These were packed on the Mac as `transfers/dpo_humans.zip`, SHA-256 `092f04a3…`: 547 training and 100 validation problems, no evaluation problems.
  - Human checks: on NYU, each human, plus the 6 difftest humans, is checked against the problem's seed with the model-sample checks. The validation humans only give a ceiling (`val-ceiling/ceiling.json`) and are never trained on.
  - Pairs: the chosen answer is the cheapest real win from model samples or humans. Rejected answers are up to 2 strong-correct count-raising samples plus 1 failing sample. Both answers are written as a single cpp block, and each sequence is capped at 4,096 tokens.
  - Training: the step 3 LoRA continues with DPO (β 0.1) plus the chosen answer's NLL (α 1.0), lr 5e-6, 2 epochs, accumulating 8 pairs per step. The reference is the step 3 adapter before any update, with log-probs precomputed. Chosen and rejected run as separate single-sequence passes, so memory matches the SFT runs.
  - Validation: best-of-8 on validation with the new adapter.
  - Testing: a CPU smoke test on a tiny random Qwen2 model with a LoRA parent ran the full loop. Loss started at ln 2, pair accuracy rose and the adapter was saved.
  - Bundle: `transfers/nyu_dpo_step4.zip`, SHA-256 `de6782f9d38e18ca…`. It includes `dpo_humans/`.
- **2026-12-09 · Vedant / Claude Code.** The first `submit_dpo.sh` stopped at its own import check, and nothing was submitted. The `python3 -c` check ran from the project root, so the stale root `benchmark_grpo_runtime.py` shadowed `vendor/`. The real phases run `dpo.py` as a script, so `bestof_tools/` and then `vendor/` come first, as in the bestof jobs. `run_dpo.sh check` now runs from `bestof_tools/`, and the bundle has been rebuilt.
- **2026-12-09 · Vedant / Claude Code.** Submitted step 4 (import check passed after the in-place `run_dpo.sh` patch). Folder `sft/runs/dpo-step4.H8iMaG/`. Training humans 70598 (array 0-19) → ceiling 70601 (`ceiling.json`); validation humans 70599 (array 0-4) → ceiling 70600 (`val-ceiling/ceiling.json`); pairs + DPO train 70602 (`pairs.json`, `training/`); validation best-of-8 prepare 70603, generate 70604, score 70605 (array 0-9), summary 70606 (`val-bestof/bestof_summary.json`). Result pending.
- **2026-12-09 · Vedant / Claude Code.** Early human checks (15 training problems from 70598) found the following. For 6 problems, the seed already is the lowest-count human (`no_patch`). Otherwise the lowest-count human is often much cheaper (p00018 280→28, p00150 113→43, p00009 96→37), but its paired runtime upper bound usually lands between 1.01 and 1.04. The CSV counts differ from our scorer's. Vedant chose the project verifier gate (upper bound ≤1.025, `HUMAN_RUNTIME_THRESHOLD`) instead of 1.01 for a chosen DPO answer. In `dpo.py`, `RUNTIME_BOUND` now defaults to 1.025 (env `DPO_RUNTIME_BOUND`), and pairs recompute `is_real_win` instead of reading the stored flag. Vedant patches the NYU copy in place before 70602 starts. That is consistent with how validation wins are counted (`verified_improvement`).
- **2026-12-09 · Vedant / Claude Code.** Human real wins (≤1.025, passes the human-agreement tests) on training: 235 of 493 problems checked so far, 178 of them from the lowest-count human. Validation ceiling before DPO (`bestof_tools/head_to_head.py`, step 3 run `rs-step3.AsybIm/val-bestof` vs `dpo-step4.H8iMaG/val-ceiling`): a human real win exists on 46 of 97 problems. The model wins on 7 more problems that no human does: 5 from best-of-8 (e.g. p01680 2117→300, p00836 198→106) and 2 from greedy only (p00968, p03086). So 53 problems are achievable. Step 3 greedy wins 9 of them (7 of the 46 human-win problems), matching or beating the human count once, median reduction 19%. Step 3 best-of-8 wins 25 (20 of the 46), matching or beating the human count 5 times (e.g. p03611 64 vs 87, p02465 184 vs 277), median reduction 44%. Re-run the same command with `dpo=.../dpo-step4.H8iMaG/val-bestof` after 70606.
- **2026-12-09 · Vedant / Claude Code.** Training human checks 70598 finished: 249 of 524 problems have a real human win at ≤1.025, 187 of them from the lowest-count human. Training ceiling 70601 and DPO train 70602 were starting (CF) at 20:30 ET.
- **2026-12-10 · Vedant / Claude Code.** Step 4 DPO training 70602 COMPLETED in 1h27m with a peak of 31.8 GiB.
  - Pairs: 284 problems paired; 238 had no chosen answer, 1 had a chosen answer but no rejected, and 1 chosen answer was over the token cap. Chosen sources: human 227, sample 48, greedy 9. 531 pairs: 256 direction, 275 correctness.
  - Training: 134 optimizer steps. DPO loss went 0.693 → 0.244 (end of epoch 1) → 0.021, pair accuracy 1.0, margin 38.7, and chosen NLL 0.554 → 0.386. Training preferences are fully separated, so watch validation for overfitting.
  - Validation: prepare 70603 and generate 70604 completed. Score shards 1 and 2 completed, but shards 0 and 3-9 and summary 70606 were "CANCELLED by 0" (Slurm/root) before starting. Fix: resubmit the full score array (finished problems are skipped), then the summary.
- **2026-12-10 · Vedant / Claude Code.** Observed step 4 validation (rescored after the Slurm cancellations), DPO adapter `dpo-step4.H8iMaG/training/adapter`, same 97 problems and seeds. Originals / strong-correct / strong wins / median strong reduction, step 4 vs step 3:

  | Arm | Step 4 | Step 3 |
  |---|---|---|
  | Greedy | 61 / 59 / 12 / 34.7% | 44 / 42 / 9 / 19% |
  | Best of 1 | 28 / 28 / 7 | 42 / 36 / 10 |
  | Best of 2 | 43 / 43 / 14 | |
  | Best of 4 | 56 / 55 / 18 | 63 / 57 / 19 |
  | Best of 8 | 71 / 70 / 26 / 35% | 73 / 66 / 25 / 44% |
  | Greedy plus 8 | 78 / 77 / 28 | 77 / 70 / 27 |

  Seed count ≥50: greedy 44/43/10, best of 8 52/51/21.

  Greedy statuses: 31 weighted_count_unchanged and 4 no_patch (step 3 had 0 unchanged), 14 increased (step 3: 31), 12 verified, 22 original_example_fail, 11 compile_error. Most of the greedy correctness gain is count-unchanged output, so DPO moved count-raising answers to count-neutral ones rather than to cheaper ones.

  Head-to-head (46 problems with a human win): DPO greedy has 12 wins, 10 of them on human-win problems, matching or beating the human count once. DPO best-of-8 has 26 wins (20/46), matching or beating 6 times, plus 6 wins with no human win. New wins include p02426 538→135 (greedy), p03612 163→56, p02465 →114 and p03060 →65; some step 3 wins were lost (p01680, p00836, p02278). Wins churn heavily, and +3 greedy wins on 97 problems is within noise.
- **2026-12-10 · Claude Code.** Prepared, not submitted (awaiting Vedant's choice): step 4b, on-policy DPO round 2. Script `submit_dpo_round2.sh DPO_ROUND1_FOLDER`.
  - Sampling: training best-of-8 with the round 1 DPO adapter (generate 2×A100, score 0-29, summary uses afterany).
  - Pairs: the round 1 human checks are reused (`--humans-dir`, seed counts checked). There is a new rejected kind, `unchanged` (`--unchanged-pairs 1`): a correct answer with an unchanged count, or `no_patch`.
  - Training: 1 epoch from the round 1 adapter, then validation best-of-8.
  - Code: `nyu_dpo_train.sbatch` now passes extra flags to `dpo.py train`. `test_dpo.py` has 4 tests, all passing.
- **2026-12-10 · Vedant / Claude Code.** Vedant chose to run step 4b and submitted it to the folder `sft/runs/dpo-round2.*`; the first line of the submit output, with the folder name, was not pasted. Jobs:
  - Training best-of-8 with the round 1 adapter: prepare 71543, generate 71544, score 71545 (array 0-29), summary 71546.
  - Pairs and DPO round 2: 71547.
  - Validation best-of-8: prepare 71548, generate 71549, score 71550 (array 0-9), summary 71551.

  Result pending.
- **2026-12-10 · Claude Code.** Prepared, not submitted: step 5, a GRPO-style update with a human-gap reward (`bestof_tools/grpo_step.py`, `nyu_grpo_step.sbatch`, `submit_grpo_step.sh`). Vedant asked about RL and is open to running it after DPO round 2. It takes one on-policy update of the round 1 DPO adapter from round 2's training best-of-8, which was sampled by that adapter; the script refuses samples whose adapter hash differs.
  - Reward: a real win scores 0.5 + 0.5·min(gap closed, 1.5), measured to the best verified human, or relative to the seed if no human won. Lower but slow scores 0.1, raised scores 0, and unchanged, a copy or a wrong answer scores −0.1. Copies are never scored below broken programs.
  - Update: the advantage is the reward minus the group mean, and groups with equal rewards are skipped. A sequence-level PPO clip (ε 0.2) is taken against the starting adapter, with lr 2e-6, 16 samples per step, one pass.
  - Testing: a CPU smoke test on a tiny model ran end to end.

### 2026-12-10 13:30 ET — Step 5 submitted; extra validation baselines prepared (Claude)
- Step 5 GRPO step submitted by the user: folder `/scratch/vad6929/assembly-aware/sft/runs/grpo-step5.y8An7K`. GRPO update 71933; validation best-of-8 prepare 71934, generate 71935, score 71936 (array 0-9), summary 71937. Job IDs: 71933,71934,71935,71936,71937.
- `bestof_tools/bestof.py`: `BESTOF_ADAPTER=none` now runs the untrained base model (adapter fingerprint "base-model", no LoRA in vLLM, no leakage check needed). `BESTOF_DRAW_OFFSET=N` (read at prepare, stored as `prepared["draw_offset"]`) shifts sample draws to N+1..N+8, giving fresh sampling seeds that `verify_candidate` still accepts. Default 0 leaves earlier runs unchanged. Tests: test_bestof 6 OK, test_dpo 4 OK.
- `submit_extra_val.sh ROUND1_FOLDER` queues two independent validation chains (prepare, 2-GPU generate, score array 0-9, summary afterany): `sft/runs/base-val.*` (untrained baseline) and `sft/runs/dpo1-noise.*` (round 1 DPO adapter, draws 9-16, to measure seed noise against the 12 greedy / 26 best-of-8 wins). Bundle: `nyu_extra_val.zip`. Not yet submitted.

### 2026-12-10 13:34 ET — Extra validation runs submitted (Claude)
- Round 2 folder: `/scratch/vad6929/assembly-aware/sft/runs/dpo-round2.3iV9bl`. Its training generate 71544 was requeued (BeginTime) before writing run_meta.json (train-bestof holds only prepared.json and seeds), so it runs safely with the new bestof.py.
- Base model: `sft/runs/base-val.ZCij33`, prepare 71946, generate 71947, score 71948 (array 0-9), summary 71949.
- Noise check (round 1 DPO adapter, draws 9-16): `sft/runs/dpo1-noise.rR0D0C`, prepare 71950, generate 71951, score 71952 (array 0-9), summary 71953.
- Job IDs: 71946,71947,71948,71949,71950,71951,71952,71953.

### 2026-12-10 13:35 ET — Standing priority from the user (Claude)
- The goal is a research paper, not the 16 Dec presentation. Choose runs for paper-grade evidence: baselines (untrained model, SFT, DPO, RL), seed-noise estimates and confidence intervals, ablations, and a clean one-time evaluation split. Do not pick runs because they produce slides faster.
- Proposed evaluation protocol: freeze the model choice on validation, then score every arm (base, SFT, DPO 1, DPO 2, RL, human ceiling) once on the reserved evaluation split, with paired bootstrap confidence intervals over problems. Needs the user's agreement before the evaluation split is touched.

### 2026-12-10 13:36 ET — Research claim clarified by the user (Claude)
- The user's thesis: training on assembly feedback makes a model write lower-count code on its own, so future code models should train this way. The headline must be the trained model's single-shot (greedy) result against the same untrained model. Inference-time search (feedback loops, best-of-N) is supporting evidence, not the claim.
- Ceiling note: with fastest-human seeds, only 53/97 validation problems have any cheaper correct version, so this setting caps near 55% (now 27% best-of-8, 12% greedy).
- Proposed next (awaiting the user's choice): (a) expert iteration, harvesting compiler-feedback-refined wins on training problems and feeding them to DPO/RL rounds; (b) typical-code (median-human) seeds for training and evaluation, reported beside the hard setting; (c) the key ablation, the same pipeline without assembly or counts in the prompt and reward.

### 2026-12-10 13:50 ET — Expert iteration with typical-code seeds prepared (Claude)
The user chose to build both: median-human seeds and compiler-feedback expert iteration. The headline stays single-shot greedy, trained vs untrained.
- `bestof_tools/typical_seeds.py`:
  - `pack` (Mac) was already run. It wrote `transfers/typical_humans.zip` (sha b3160c0a…, 10,348 accepted programs, up to 16 random per problem for 547 training + 100 validation problems, 0 evaluation problems).
  - `build` (NYU CPU array 0-39) compiles and tests each program on the original examples, normalizing endl as for the fastest seeds.
  - `finalize` picks the lower-median passing count as the seed and writes `seeds-typical/{training,validation}/manifest.json` in the bestof layout.
- `bestof_tools/refine.py`: compiler-feedback refinement rounds. Per problem it keeps up to 4 distinct answers: the cheapest real win (asked to go lower), then correct non-wins, then wrong answers, then compile errors.
  - Each prompt is the original prompt plus the previous answer plus plain-language feedback: the compiler error, the failing sample, a hidden-test disagreement, a count that was unchanged or raised, or the slowdown percentage.
  - Generation: 1 sample, temperature 0.7, prompt ≤6144 and completion ≤2048 tokens. Scoring uses the same frozen verifier plus the human-agreement tests.
  - `refine_summary.json` gives problems with a real win before and after each round, plus transitions by answer kind.
- `run_bestof.sh`: `BESTOF_SEEDS` overrides the seeds folder (default seeds-56067). `refine-*` phases run refine.py.
- `dpo.py --refine-dirs`: real wins from refine rounds join the chosen pool, relabeled to the single-shot prompt. Their non-wins join the rejected pools. With no flag the behavior is unchanged.
- `submit_typical_seeds.sh` builds the seeds. `submit_expert_iter.sh PARENT SEEDS [WAIT]` runs these steps:
  - training best-of-8 with the parent, plus human checks;
  - refine 1, then refine 2;
  - DPO (`--refine-dirs`, `--unchanged-pairs 1`, 1 epoch);
  - validation of the new adapter on typical and fastest seeds, plus the parent and the base model on typical seeds.
- Tests: test_refine 3 OK (median choice, feedback text, two refine rounds with no nesting, DPO picking a refined win), test_dpo 4 OK, test_bestof 6 OK. Bundle `transfers/nyu_expert_iter.zip` (sha 2d38b88d…). Not yet submitted. Planned parent: the round 1 DPO adapter (dpo-step4.H8iMaG).

### 2026-12-10 16:35 ET — Noise check result (Claude)
- `dpo1-noise.rR0D0C`: the round 1 DPO adapter on validation with draws 9-16 (generate 71951, 11m54s). Columns are originals / strong-correct / strong wins / median strong reduction:
  - greedy 62/60/12/34.7%
  - best of 1: 33/30/9
  - best of 2: 46/43/13
  - best of 4: 61/55/18
  - best of 8: 81/73/29/30.3% (36 verified wins on the originals)
  - greedy plus 8: 87 on the originals, 40 verified wins
- Compared with the original draws 1-8 (greedy 61/59/12, best of 8 71/70/26):
  - Greedy is nearly identical; a 1-problem drift comes from vLLM batch nondeterminism.
  - Best-of-8 moved by +10 originals, +3 strong-correct and +3 strong wins on fresh seeds alone.
  - Read differences of about 3 strong wins, or about 10 originals passes, in best-of-8 on these 97 problems as noise. Greedy is stable to about ±1.
  - The pooled 16 draws give a better best-of-8 estimate for later comparisons.
- 71544 (round 2 training generate) and 71947 (base-model generate) were REQUEUED by Slurm. Both started with the current bestof.py, so they resume cleanly.

### 2026-12-11 09:25 ET — Base model beats every trained adapter on validation (Claude)
`base-val.ZCij33` is the untrained Qwen2.5-Coder-14B-Instruct with fastest-human seeds and the same prompts, seeds and verifier. Columns are originals / strong-correct / strong wins / median strong reduction:

| Arm | Untrained base | DPO round 1 (draws 1-8; 9-16) |
|---|---|---|
| greedy | 56/54/14/12.0% | 61/59/12/34.7% |
| best of 1 | 63/60/20 | 28/28/7; 33/30/9 |
| best of 2 | 77/74/30 | 43/43/14; 46/43/13 |
| best of 4 | 87/84/40 | 56/55/18; 61/55/18 |
| best of 8 | 93/91/49/23.4% | 71/70/26; 81/73/29 |
| greedy plus 8 | 93/92/51 | 78/77/28; 87/-/- |

Reading:
- The SFT → RS → DPO chain made sampled answers much worse: best-of-8 fell from 49 to 26-29 strong wins, and best-of-1 correctness fell from 60 to 28-30.
- Greedy wins are equal within noise (14 vs 12). DPO greedy is a little more correct (59 vs 54) and its wins are larger (34.7% vs 12.0% median).
- So far, training lowered diversity and sample quality, likely starting with the teacher-rewrite SFT (62577). It did not teach the model to find wins.
- With temperature sampling, the base model reaches 49 of the 53 problems known to be winnable.
- Round 2 training scores are complete: 524/524.

Change:
- `dpo.py --parent-adapter none` now starts a fresh rank-8 LoRA on the untrained model (the reference is the base model).
- `submit_expert_iter.sh none SEEDS [WAIT]` runs expert iteration from the base model and skips the duplicate parent validation.
- Recommended next: expert iteration from the base model, because its samples give far more verified wins to learn from. The SFT lineage (round 2, GRPO) stays as an ablation.

### 2026-12-11 09:24 ET — Expert iteration from the base model submitted (Claude)
- Typical seeds: `grpo/human-optimization-training/seeds-typical`, build 73172 (array 0-39), finalize 73173.
- Expert iteration folder: `sft/runs/expert-iter.UMQOh4`. Parent: none (a fresh LoRA on the untrained model). Seeds: typical.
  - Training best-of-8: prepare 73174, generate 73175, score 73176 (array 0-29), summary 73177. Human checks: 73178 (array 0-19).
  - Refine 1: prepare 73179, generate 73180, score 73181 (array 0-29), summary 73182.
  - Refine 2: prepare 73183, generate 73184, score 73185 (array 0-29), summary 73186.
  - DPO: 73187.
- Validation:
  - new adapter, typical seeds: 73188, 73189, 73190 (array 0-9), 73191;
  - new adapter, fastest seeds: 73192, 73193, 73194 (array 0-9), 73195;
  - base model, typical seeds: 73196, 73197, 73198 (array 0-9), 73199.
- Job IDs: 73172,73173,73174,73175,73176,73177,73178,73179,73180,73181,73182,73183,73184,73185,73186,73187,73188,73189,73190,73191,73192,73193,73194,73195,73196,73197,73198,73199.
- Watch first: `seeds-typical/report.json` (headroom), the training best-of-8 summary, then `refine1/refine_summary.json` (problems newly won by feedback).

### 2026-12-11 09:31 ET — NYU allowance (Claude)
- Account csci_ga_3033-2026fa, user vad6929. Limits are cpu=360000 and gres/gpu=18000 minutes. Used as of now: cpu 291,793 and gpu 8,806. That leaves about 68,000 CPU-minutes and about 9,200 GPU-minutes (≈153 GPU-hours).
- Everything queued (old-chain DPO 71547, GRPO 71933 and their validations; the expert iteration 73174-73199) should use roughly 900 GPU-minutes at past job lengths. A validation generate takes ≈12 min on 2 GPUs.
- Slurm checks requested time × GPUs against the remaining allowance, so keep `--time` close to the real need. The 73172 tasks showed AssocGrpCPUMinutesLimit briefly while 4h requests were pending. Each task actually takes about 3 min.

### 2026-12-11 19:00 ET — Round 2, typical seeds and expert-iteration harvest results (Claude)
- GRPO update 71933 COMPLETED (1h41m), and validation prepare 71934 COMPLETED. Generate 71935 was CANCELLED before running (a node problem, as before), so 71936 and 71937 never ran. Resubmit generate, score and summary on `grpo-step5.y8An7K/val-bestof`.
- DPO round 2 (71547, 1h05m) validation `dpo-round2.3iV9bl/val-bestof`, columns originals / strong-correct / strong wins / median strong reduction:
  - greedy 30/28/13/21.4%
  - best of 1: 25/23/8
  - best of 2: 37/32/12
  - best of 4: 44/39/15
  - best of 8: 52/47/24/48.2%
  - greedy plus 8: 53/49/26
- Round 2 reading: correctness collapsed (greedy strong-correct went from 59 in round 1 to 28) while wins stayed flat (13). Rejecting unchanged answers pushed the model to edit, and the edits often broke the code. When it does win, the reduction is larger.
- Typical seeds `seeds-typical` (finalize 73173):
  - training: 538 seeded, 537 have a cheaper sampled human, median headroom to the lowest sampled human 51.2%;
  - validation: 100/100 seeded, 100 with a cheaper human, median headroom 46.2%.
- Expert-iteration harvest `expert-iter.UMQOh4/train-bestof`, base model on typical seeds, training split (73177):
  - greedy 346 originals / 320 strong-correct / 160 strong wins;
  - best of 8: 494 / 483 / 387 strong wins of 538.
  - That gives 387 problems with a model-found real win before refinement or humans: rich training signal.

### 2026-12-11 19:20 ET — DPO and RL side by side on one 2-GPU node (Claude)
- Cluster state: the 2-GPU partition is mostly powered-off nodes (`idle~` 84). Each job cold-boots a node (long CF), and failed boots requeue with a BeginTime cooldown, which `scontrol update JobId=X StartTime=now` skips. The 1-GPU partition is crowded (59 running, 160 pending). FairShare is 0.047.
- At the user's request, the single-GPU DPO job 73187 is replaced by `nyu_pair_train.sbatch` (2xA100): DPO on GPU 0 and a GRPO step on GPU 1. Both start from a fresh LoRA on the base model, use lr 1e-5, and train on the same harvest:
  - DPO: chosen answers from samples, refine rounds and humans, rejected answers from the rest, 1 epoch, `--unchanged-pairs 1`.
  - GRPO: on-policy samples only, human-gap reward.
- `grpo_step.py --parent-adapter none` is now supported. The GRPO output is `expert-iter.*/grpo/adapter`.
- `submit_pair_train.sh` submits the pair job (after refine 2's summary and the human checks), repoints the DPO validation prepares to it, cancels the old DPO job, and adds GRPO validations on typical and fastest seeds. Bundle `transfers/nyu_pair_train.zip`.

### 2026-12-11 19:20 ET — Pair training submitted (Claude)
- Pair training 74301 (DPO on GPU 0, GRPO on GPU 1, from the base model) waits on refine 2's summary 73186. It replaces 73187, which was cancelled; the old validations 73188-73195 were cancelled with it. Human checks: 530 files present.
- New validations, each listed as prepare, generate, score (array 0-9), summary:
  - DPO adapter, typical seeds (`val-typical`): 74303, 74304, 74305, 74306
  - DPO adapter, fastest seeds (`val-fastest`): 74307, 74308, 74309, 74310
  - GRPO adapter, typical seeds (`val-typical-grpo`): 74311, 74312, 74313, 74314
  - GRPO adapter, fastest seeds (`val-fastest-grpo`): 74315, 74316, 74317, 74318
- Job IDs: 74301,74303,74304,74305,74306,74307,74308,74309,74310,74311,74312,74313,74314,74315,74316,74317,74318. The base-model typical validation is still 73196-73199.
- NYU refuses user `scontrol update` of Dependency and TimeLimit, so `submit_pair_train.sh` now cancels and requeues instead.

### 2026-12-11 21:45 ET — CPU allowance leak and packed scoring (Claude)
- NYU allocates and bills 24 CPUs for every job: Jupyter, score tasks that request 1 CPU, and GPU jobs. sacct CPUTimeRAW examples (CPU-seconds): Jupyter 35 min = 50,376; dpo-humans task 17 min = 27,264; refine-generate 16 min = 22,848.
- Slurm also reserves requested time × 24 CPUs against the remaining cpu GrpTRESMins. By 21:30 ET, score arrays and GPU jobs were pending on AssocGrpCPUMinutesLimit.
- Fix in `run_bestof.sh` (read at run time, so already-queued jobs pick it up): for an array score task, the first task to start scores every unclaimed shard from its own index up. It runs up to 12 shards in parallel, each pinned to its own core with taskset (the score code still pins one core per process). Claims are made with an atomic mkdir in `<run>/score-claims/`, and a requeued task re-takes its own claims. Later tasks find nothing left and exit in seconds. This applies to both bestof and refine scoring. Tested locally with a fake scorer.
- Advice to the user: close idle Jupyter sessions, since each hour costs about 1,440 CPU-minutes.

### 2026-12-11 21:35 ET — Allowance check (Claude)
- Used cpu 330,878 of 360,000 (29,122 CPU-minutes left; 39,000 used since 09:31 ET) and gpu 10,356 of 18,000 (7,644 GPU-minutes left).
- Packed scoring is deployed on NYU (`run_bestof.sh`, 2 matches for "Packed scoring").
- Estimated actual cost of the rest of the queued pipeline with packed scoring: about 10-12k CPU-minutes.
- Starts are limited by reservations (requested time × 24 CPUs). An open Jupyter session reserves its whole time limit, so close it while waiting.
- Ask course staff for more CPU allowance before the evaluation-split run if needed.

### 2026-12-11 21:46 ET — Refine round 1 (training, base model, typical seeds) (Claude)
- Packed scoring worked: 73181_2 scored shards 2-29 in minutes.
- 393/538 problems had a real win before feedback (greedy plus 8 samples). 322 had a real win among the round 1 retries. 23 were newly won, so 416/538 now have one. Feedback solved 23 of the 145 previously unsolved problems (16%).
- Most round 1 wins were on already-won problems, where the retry starts from the best win and asks for a lower count. Those can give cheaper chosen answers for DPO.

### 2026-12-11 22:30 ET — From-scratch test (Claude)
- The user's end goal: a model that writes lean code by default when asked to solve a problem. Cheap habits such as scanf and dropping endl count as wins if baked in. The current training is rewrite-based, so transfer to from-scratch generation must be measured.
- `bestof.py`: `BESTOF_PROMPT=scratch` at prepare uses the problem statement alone. There is no program, no assembly and no request to optimize. Answers are scored against the seed with the same verifier (the seed is only the reference). `prepared["prompt_mode"]` records it.
- `submit_scratch_val.sh EXPERT_DIR SEEDS [TRAINING_JOB]` queues validation on typical seeds: base model now, and the DPO and GRPO adapters after the pair training. Folders: `scratch-base`, `scratch-dpo`, `scratch-grpo`. Bundle `transfers/nyu_scratch_val.zip`.
- Also correct an earlier note: the typical-seed training run covers 530 problems (8 prompts exceed 3,072 tokens), so refine round 1 went from 393 to 416 of 530.
- Next round option (undecided): train on the same verified lean programs paired with statement-only prompts.

### 2026-12-11 22:35 ET — From-scratch training variant (Claude)
- At the user's request, both items are added:
  - the from-scratch test;
  - a second training run, DPO with the statement-only prompt (`dpo.py --prompt-mode scratch`). It uses the same chosen pool (samples, refine rounds 1-2, humans) and the same rejected pools, plus the typical seed program as the first unchanged-rejected answer ("correct but heavier"). The statement is parsed from the rewrite prompt, so no host modules are needed.
- `submit_scratch_val.sh EXPERT_DIR SEEDS PAIR_JOB REFINE2_SUMMARY_JOB` queues:
  - from-scratch tests for the base, rewrite-DPO and GRPO models;
  - from-scratch DPO training on 1xA100 (`nyu_dpo_train.sbatch`, out `expert-iter.*/scratch-train`, fresh LoRA, lr 1e-5, 1 epoch) and its from-scratch test (`scratch-scratchdpo`).
- Tests: test_refine 5 OK (adds the scratch pairs test), test_dpo 4 OK, test_bestof 6 OK.
- 73183 (refine 2 prepare) was held after "user env retrieval failed"; the user was asked to `scontrol release` it.

### 2026-12-11 22:28 ET — Expert iteration re-queued from refine round 2 (Claude)
- 73183 was held ("user env retrieval failed"), and NYU refuses user `scontrol release`. The chain 73183-73186, 74301 and 74303-74318 was cancelled, and the following were requeued with `resume_expert_iter.sh`.
- Refine 2: prepare 74682, generate 74683, score 74684 (array 0-29, packed), summary 74685.
- Pair training (DPO on GPU 0, GRPO on GPU 1, 2xA100): 74686. From-scratch DPO training (1xA100): 74687, out `scratch-train`.
- Tests, each listed as prepare, generate, score (array 0-9), summary:
  - Rewrite tests, typical seeds unless noted:
    - DPO, typical (`val-typical`): 74688, 74689, 74690, 74691
    - DPO, fastest (`val-fastest`): 74692, 74693, 74694, 74695
    - GRPO, typical (`val-typical-grpo`): 74696, 74697, 74698, 74699
    - GRPO, fastest (`val-fastest-grpo`): 74700, 74701, 74702, 74703
  - From-scratch tests (typical seeds as the reference):
    - base (`scratch-base`): 74704, 74705, 74706, 74707
    - rewrite DPO (`scratch-dpo`): 74708, 74709, 74710, 74711
    - GRPO (`scratch-grpo`): 74712, 74713, 74714, 74715
    - from-scratch DPO (`scratch-scratchdpo`): 74716, 74717, 74718, 74719
- Still queued from before: base on typical seeds 73196-73199, and the old GRPO rerun 74242-74244.
- Job IDs: 74682,74683,74684,74685,74686,74687,74688,74689,74690,74691,74692,74693,74694,74695,74696,74697,74698,74699,74700,74701,74702,74703,74704,74705,74706,74707,74708,74709,74710,74711,74712,74713,74714,74715,74716,74717,74718,74719.

### 2026-12-12 09:10 ET — Overnight results (Claude)
- Base model, typical seeds, validation (`expert-iter.UMQOh4/val-typical-base`): greedy 61/59/24, best of 8 91/88/66 (originals / strong-correct / strong wins). This is the baseline for the typical-seed tests.
- Refine round 2: 1,793 feedback prompts; 200 problems had a real win this round, 6 newly won, so 422/530 training problems now have a verified win (median best reduction this round 21.5%).
- Pair training 74686 was CANCELLED at 2:47:54 of its 5 h limit. GRPO reached step 210/231 (mean reward 0.08-0.25, grad norm about 0.005, ratio about 1.0, nothing clipped). GRPO saves only at the end, so its adapter is lost. Whether the DPO half saved `training/adapter` is still being checked. The dependent rewrite tests (74688-74703) and the from-scratch DPO and GRPO tests (74708-74715) were cancelled by kill-on-invalid-dep.
- From-scratch DPO training 74687 COMPLETED (1:07). Its test: prepare 74716 done, generate 74717 pending on AssocGrpCPUMinutesLimit.
- Old GRPO validation 74242 was cancelled. The from-scratch base test (74704-74707) has no summary yet; status being checked.
- Allowance at 09:06 ET: cpu 345,083 of 360,000 used (about 14,900 CPU-minutes left).

### 2026-12-12 09:15 ET — Pair-train cancel diagnosed; DPO adapter saved (Claude)
- The DPO half of 74686 finished all 163 steps (epoch 1.0, last logged dpo_loss 0.12, accuracy 0.875, margin 44.8, chosen NLL 0.48) and saved `expert-iter.UMQOh4/training/adapter` (and `training/epoch-1`). The GRPO half (step 210/231) was lost because it saves only at the end.
- The log shows `CANCELLED AT 2026-12-12T10:51:02 DUE to SIGNAL Terminated`, about 40 min after DPO finished (elapsed 7,769 s). This fits the idle-GPU kill policy (GPU 0 idle after DPO). Lesson: do not pair jobs of unequal length on one 2-GPU allocation, and make GRPO save checkpoints.
- The from-scratch base test also failed: generate 74705 was cancelled before it started, and summary 74707 failed. `scratch-base` holds only prepared.json and seeds.
- Sent the user a command (not yet confirmed submitted) that queues, with generate --time 2h and score --time 1h30 to reserve less CPU allowance:
  - `dpo-typical` (rewrite, DPO adapter, typical seeds), compared with `val-typical-base`;
  - `dpo-scratch` (from-scratch, DPO adapter);
  - `scratch-base` generate, score and summary (reusing its prepare).
- The from-scratch DPO test (74716-74719, `scratch-scratchdpo`) is still queued. The GRPO rerun is deferred until course staff grant more CPU allowance (about 14,900 CPU-minutes left).

### 2026-12-12 09:10 ET — DPO tests submitted (Claude)
- `expert-iter.UMQOh4/dpo-typical` (rewrite, DPO adapter, typical seeds): prepare 75195, generate 75196, score 75197, summary 75198.
- `expert-iter.UMQOh4/dpo-scratch` (from-scratch, DPO adapter): prepare 75199, generate 75200, score 75201, summary 75202.
- `expert-iter.UMQOh4/scratch-base` (from-scratch, base model; prepare already done): generate 75203, score 75204, summary 75205.
- Still queued: `scratch-scratchdpo` generate 74717, score 74718, summary 74719.
- Job IDs: 75195,75196,75197,75198,75199,75200,75201,75202,75203,75204,75205,74717,74718,74719.

### 2026-12-12 10:55 ET — DPO (expert iteration, typical seeds) rewrite result (Claude)
- `dpo-typical` (DPO adapter `expert-iter.UMQOh4/training/adapter`, rewrite prompt, typical seeds, 97 validation problems): greedy 24/21/19, best of 8 44/39/34 (originals / strong-correct / strong wins). Base on the same setup (`val-typical-base`): greedy 61/59/24, best of 8 91/88/66.
- Correctness collapsed again (as in DPO round 2), but precision rose: 19 of 21 strong-correct greedy answers are wins (base 24 of 59). Training log: final accuracy 0.875-1.0, margin about 45-49, so the policy was likely over-optimized. Failure statuses requested from the user before choosing a fix (for example an NLL/SFT term on chosen answers, lower beta or learning rate, or early stopping).
- The leftover score tasks of 75197, 75201 and 75204 were cancelled after all problems were scored (packed scoring). The summaries for `scratch-base` and `dpo-scratch` can now run.
- The 1-GPU GRPO rerun has not been submitted yet (no grpo-step job since 09:00 ET).

### 2026-12-12 10:57 ET — From-scratch transfer: first positive signal (Claude)
- From-scratch test (statement-only prompt, typical human seed as the reference only, 100 validation problems), originals / strong-correct / strong wins:
  - `scratch-base` (untrained): greedy 39/38/10, best of 8 59/49/16. Greedy statuses: improvement 10, heavier 27, unchanged 2, example fail 54, compile error 7.
  - `dpo-scratch` (rewrite-trained DPO adapter `expert-iter.UMQOh4/training/adapter`): greedy 42/36/14, best of 8 51/44/28. Greedy statuses: improvement 17, heavier 24, unchanged 1, example fail 52, compile error 6.
- Reading: the rewrite-trained DPO transfers to from-scratch generation. Best-of-8 strong wins 16 → 28 (well above the ±3 noise seen on rewrite runs), greedy strong wins 10 → 14, and greedy correctness is unchanged (39 → 42 on examples, 38 → 36 strong). The correctness collapse appears only on the rewrite prompt (`dpo-typical`). Not yet checked: per-problem paired significance, whether wins are I/O habits (scanf, endl) or algorithmic, and a seed-noise rerun on from-scratch.
- Next: the from-scratch DPO test (74717-74719) is still waiting on the CPU allowance; then win-type analysis and a paired test of dpo-scratch vs scratch-base.

### 2026-12-12 11:05 ET — From-scratch paired analysis and prompted baseline prepared (Claude)
- Paired wins (status verified_improvement, 100 problems), `dpo-scratch` vs `scratch-base`: one shot both 4, only untrained 6, only DPO 13 (exact sign test p = 0.17); best of 8 both 16, only untrained 6, only DPO 16 (p = 0.052).
- Style of the 100 greedy programs, untrained vs DPO: bits/stdc++ 3 vs 97; sync_with_stdio 10 vs 29; endl 83 vs 55; vector 72 vs 60; scanf/printf 0 vs 3; median length 39 vs 26 lines. The gain is mostly a shift to a lean competitive-programming style (I/O habits, fewer containers, shorter code).
- A reviewer will ask whether a prompt gets the same result. Added `BESTOF_PROMPT=efficient` to `bestof.py`: the from-scratch prompt plus an explicit request for lean code (judged on the weighted assembly count, must stay correct and no slower), with the habits named (fast I/O, '\n' not endl, no unnecessary containers or copies). Only rewrite mode adds assembly excerpt variants. test_bestof 6 OK. Bundle `transfers/nyu_efficient_prompt.zip` (sha256 85876412…). Not yet submitted; the user is choosing between this baseline, the RL rerun and a safer DPO round.

### 2026-12-12 11:05 ET — Full follow-up queue sent; teammate prompting check (Claude)
- The user approved all three follow-ups. The command sent to the user patches `bestof.py` on NYU (BESTOF_PROMPT=efficient) and queues:
  - prompted baseline `efficient-base` (untrained model, efficient prompt, from scratch);
  - the GRPO rerun alone on 1xA100 (`grpo-1gpu`, lr 1e-5, --time 4h), tested as `grpo-typical` (rewrite) and `grpo-scratch`;
  - safer DPO (`dpo-safe`: direction 1, correctness 2, unchanged 0, beta 0.5, lr 5e-6, 1 epoch, refine 1-2, fresh LoRA, 1xA100), tested as `dpo-safe-typical` and `dpo-safe-scratch`.
  Test generate jobs use --time 2h and score --time 1h30. Job IDs pending from the user.
- Branch `qwen-1.5b-experiments` (teammate) has `step2_qwen15b_prompting.py`: standard vs assembly-aware prompt ("prefer a compact implementation that compiles to a low weighted static assembly instruction count with GCC -O3 …") on Qwen 1.5B, with no result files committed. It is not a substitute for a same-model, same-protocol prompted baseline on 14B; its wording could be added as a second, generic prompted baseline.

### 2026-12-12 11:03 ET — Generic prompted baseline added (Claude)
- Added `BESTOF_PROMPT=generic` to `bestof.py`: the from-scratch prompt plus the teammate's assembly-aware instruction from `qwen-1.5b-experiments/step2_qwen15b_prompting.py` (no named habits). It pairs with `efficient` (habit-specific) to show whether either prompt explains the DPO from-scratch gain. test_bestof 6 OK.
- Sent the user a second command (run after the big one) that patches NYU `bestof.py` in place and queues `expert-iter.UMQOh4/generic-base` (untrained model, generic prompt). As of 11:02 ET neither command had been run; 74717 is still pending on AssocGrpCPUMinutesLimit while Jupyter 75309 runs.

### 2026-12-12 11:06 ET — Follow-ups bundled (Claude)
- The long pasted commands were mangled in the terminal and the second one exited at its safety check, so nothing was changed on NYU. Replaced both with `submit_followups.sh` plus the updated `bestof_tools/bestof.py` (efficient and generic prompts) in `transfers/nyu_followups.zip`. Run: unzip -o in ~/projects/Assembly-Aware-Code-Gen, then `bash submit_followups.sh`.
- It queues `efficient-base`, `generic-base`, GRPO rerun `grpo-1gpu` (tests `grpo-typical`, `grpo-scratch`) and safer DPO `dpo-safe` (tests `dpo-safe-typical`, `dpo-safe-scratch`). It refuses if any of those folders exist and appends job IDs to `expert-iter.UMQOh4/jobs.txt`.

### 2026-12-12 11:04 ET — Follow-ups submitted (Claude)
- `efficient-base`: prepare 75338, generate 75339, score 75340, summary 75341.
- `generic-base`: prepare 75342, generate 75343, score 75344, summary 75345.
- GRPO rerun `grpo-1gpu` (1xA100): 75336. Tests `grpo-typical` 75346, 75347, 75348, 75349 and `grpo-scratch` 75350, 75351, 75352, 75353.
- Safer DPO `dpo-safe` (1xA100): 75337. Tests `dpo-safe-typical` 75354, 75355, 75356, 75357 and `dpo-safe-scratch` 75358, 75359, 75360, 75361.
- Still queued: `scratch-scratchdpo` 74717, 74718, 74719.
- Job IDs: 75336,75337,75338,75339,75340,75341,75342,75343,75344,75345,75346,75347,75348,75349,75350,75351,75352,75353,75354,75355,75356,75357,75358,75359,75360,75361,74717,74718,74719.
- Comparison plan (from scratch, 100 problems): untrained plain (`scratch-base`) vs untrained + generic prompt vs untrained + habit prompt vs rewrite-DPO (`dpo-scratch`) vs statement-DPO (`scratch-scratchdpo`) vs safer DPO vs GRPO. Rewrite on typical: `val-typical-base` vs `dpo-typical`, `dpo-safe-typical`, `grpo-typical`.

### 2026-12-12 11:10 ET — Queue blocked on the CPU cap (Claude)
- At 11:08 ET sshare showed cpu 346,944 of 360,000 used (about 13,000 left). Jupyter 75309 has TimeLimit 1 h. Yet every startable job, including 1-h prepare jobs (1,440 CPU-minutes reserved at 24 CPUs), was pending with AssocGrpCPUMinutesLimit.
- Likely explanation (unconfirmed): the cap is on the shared course account, and other users' running jobs reserve the remaining minutes. The user was asked to email course staff for a raise of about 30,000 CPU-minutes and to close Jupyter.
- Fallback if no raise: keep only `efficient-base`, `generic-base` and `scratch-scratchdpo` (about 5,000 CPU-minutes) and cancel the GRPO rerun, safer DPO and their tests.

### 2026-12-12 11:20 ET — CPU cap is per user; teammate split prepared (Claude)
- `sacctmgr` shows GrpTRESMins cpu=360000,gres/gpu=18000 on every user association of csci_ga_3033-2026fa, so the cap is per user. assoc_mgr for vad6929: cpu 346,944 of 360,000, gpu 11,314 of 18,000.
- CPU-minutes by job name since September: ood-jupyter 156,712 (about 45%), bestof8-score 14,524, dpo-humans 12,673, qwen14b-grpo538 10,591, openvla-spatial500 6,396, pair-review-teacher 6,340, gptoss120b-batch 5,848, groq-rewrite-batch 5,839, bestof8-generate 5,335, grpo-full538 5,122, typical-seeds 5,061, pair-train 4,030. Advice: submit from OOD Shell Access (login node, not billed) instead of Jupyter.
- Plan: vad6929 keeps training jobs 75336 (GRPO) and 75337 (safer DPO). A teammate runs every test on their own allowance against vad6929's files.
  - `share_with_teammate.sh NETID` (run by vad6929): setfacl rwX plus default ACLs for the teammate on /scratch/vad6929/assembly-aware, traverse on /scratch/vad6929, and an rsync code copy at `assembly-aware/code-shared`.
  - `submit_tests.sh RL_JOB DPO_JOB` (run by the teammate with SCRATCH=/scratch/vad6929): efficient-base, generic-base, scratch-scratchdpo (generate onward), grpo-typical, grpo-scratch, dpo-safe-typical, dpo-safe-scratch. Tests of trained models depend afterok on vad6929's training jobs.
  - vad6929 cancels 74717-74719 and 75338-75361 first. Bundle `transfers/nyu_teammate.zip`.
- Unverified: whether NYU scratch accepts setfacl, and whether cross-user afterok dependencies are allowed.

### 2026-12-12 11:20 ET — Why jobs are blocked: running reservation (Claude)
- `scontrol show assoc_mgr users=vad6929 flags=assoc`: GrpTRESMins cpu 360000(347184), GrpTRESRunMins cpu 11,856, with only Jupyter 75309 running. Used plus reserved is 359,040, so about 960 CPU-minutes are free. Training job 75336 requests ReqTRES cpu=4 for 4 h (960 at cpu=4), so it does not fit.
- Fix: close Jupyter, and check the queue from OOD Shell Access (login node) instead.
- Test jobs 74717-74719 and 75338-75361 were cancelled. Training 75336 and 75337 remain queued. The teammate share failed: `vp2852` is not a cluster user; waiting for the teammate's `id -un`.

### 2026-12-12 11:30 ET — Free shell access to the burst cluster (Claude)
- Greene is not reachable (ssh times out even on the NYU VPN), and the OOD shell app on ood.burst has no host configured. NYU docs (services.rt.nyu.edu/docs/cloud/hpc_bursting_to_cloud/intro/) give the route: `ssh <NetID>@login.torch.hpc.nyu.edu`, then `ssh burst`. The burst login node runs squeue, sbatch, scancel and sacct without a billed job.
- Use this instead of a Jupyter terminal for every cluster command. Jupyter sessions are batch jobs billed at 24 CPUs and account for 156,712 of the 347k CPU-minutes used.
- Jupyter 75309 was cancelled at about 11:20 ET so the training jobs 75336 and 75337 can start.

### 2026-12-12 11:40 ET — Training still blocked; plan to move everything to a teammate (Claude)
- OOD Jobs → Active Jobs shows the queue for free (no session needed). At 11:35 ET, 75336 and 75337 were still PENDING with AssocGrpCPUMinutesLimit (4 CPUs, 4 h, 1×A100) and nothing of vad6929's was running, so vad6929 cannot start a 4-h GPU job until staff raise the cap.
- `ssh burst` from login.torch.hpc.nyu.edu and `ssh log-burst.hpc.nyu.edu` both give No route to host. login.torch.hpc.nyu.edu works with Microsoft device-PIN login.
- `submit_tests.sh new` now also submits both training jobs under the caller's account. Plan: the teammate runs everything after vad6929 runs `share_with_teammate.sh NETID` and cancels 75336 and 75337. Updated `transfers/nyu_teammate.zip`. Waiting for the teammate's cluster username.

### 2026-12-12 11:50 ET — Teammate report reviewed; presentable results listed (Claude)
- The user shared the teammate's report draft (docx) and the course rubric (PDF). Presentation is 12/16, 25 min plus 5 min Q&A. Rubric: clarity 25, technical approach 15, depth 15, Q&A 15, problem and motivation 10, results 10, team and time 10. Report due 12/20, NeurIPS format, 4-7 pages.
- Report issues flagged: the Abstract and References come from an unrelated pneumonia project; Related Work is empty; Figures 1-2 are placeholders; the 6.5 DPO paragraph covers the old 71-pair run.
- The report lists the teammate as vp2852, but `id vp2852` failed on the burst compute node. `share_with_teammate.sh` now accepts a numeric UID (ask for `id -u`). Updated `transfers/nyu_teammate.zip`.
- Story proposed to the user: headroom (182 pairs, 51.9% median) → naive fixes fail (1.5B prompting, refinement cost, endl ablation; assembly GRPO only about 1% over control) → verifier finds wins (typical seeds: greedy 24, best of 8 66) → expert iteration data (393 → 416 → 422 of 530) → from-scratch transfer (best of 8 16 → 28, p = 0.05) → rewrite collapse diagnosis. Pending, and strongest if added: the prompted baselines.

- **2026-12-12 · Vedant / Claude Code.** Grade planning discussed with Vedant (no project change). Then added `bestof_tools/reduction_report.py` (bundle `transfers/nyu_reduction.zip`). It reads existing score files only, with no compiling. For each run and arm (greedy, best of 8) it reports:
  - strong wins and their median reduction;
  - mean reduction over all problems (a non-win counts as 0);
  - the best-human ceiling vs the seed (from `dpo_humans/manifest.json`, static count only);
  - how many wins match the best human, and the median share of the ceiling captured;
  - the paired runtime interval of each best win (upper bound ≤1.0 and ≤1.025, median midpoint).
  To run on NYU: `python bestof_tools/reduction_report.py --humans dpo_humans/manifest.json $w/sft/runs/expert-iter.UMQOh4/{scratch-base,dpo-scratch,val-typical-base,dpo-typical}`. Result pending.

- **2026-12-12 · Vedant / Claude Code.** Teammate's cluster username, from her commit email on branch `qwen-1.5b-experiments`: `vp2852`, committing from nodes `b-10-20` and `b-10-80` of `hpc-slurm-9c75` (last commit 10 Dec). `id vp2852` failed earlier, likely because the cloud nodes do not resolve users who have no active session. To get the numeric UID for `share_with_teammate.sh`, try `stat -c '%u %U' /scratch/vp2852`.

- **2026-12-12 · Vedant / Claude Code.** Results of `reduction_report.py`, validation only. "Wins" means strong wins. "Mean" is averaged over all problems, with a non-win counting as 0. The ceiling is the lowest-count accepted human vs the typical seed, static count only; its median is 61.4% from scratch and 60.6% on rewrite.

  | Run, arm | Wins | Median reduction | Mean | Matches best human | Share of ceiling | Upper bound ≤1.0 | Runtime midpoint |
  |---|---|---|---|---|---|---|---|
  | scratch-base, greedy | 10 | 15.6% | 2.2% | 1 | 0.35 | 0 | 1.002 |
  | scratch-base, best of 8 | 16 | 9.4% | 3.3% | 2 | 0.27 | 1 | 1.000 |
  | dpo-scratch, greedy | 14 | 16.0% | 3.0% | 1 | 0.44 | 0 | 1.003 |
  | dpo-scratch, best of 8 | 28 | 18.7% | 7.1% | 6 | 0.45 | 3 | 0.999 |
  | val-typical-base, greedy | 24 | 8.1% | 3.0% | 0 | 0.15 | 0 | 0.999 |
  | val-typical-base, best of 8 | 66 | 13.8% | 14.4% | 4 | 0.29 | 7 | 0.998 |
  | dpo-typical, greedy | 19 | 41.9% | 9.2% | 11 | 1.02 | 6 | 0.991 |
  | dpo-typical, best of 8 | 34 | 45.1% | 17.5% | 19 | 1.03 | 13 | 0.991 |

  - All wins pass the ≤1.025 gate by construction.
  - Reading: rewrite DPO has fewer wins but much deeper ones. Its mean reduction per problem is higher than base's, and it matches the best human on 19 problems.
  - Runtime: the wins are "no slower", not measurably faster. Median midpoints are about 1.0.
- Teammate's numeric UID (from `stat /scratch/vp2852`): 4766943.

- **2026-12-12 · Vedant / Claude Code.** Added two documents for the teammate, for the presentation (16 Dec) and report (20 Dec):
  - `MUST_SHOW.md`: slide-ready tables, with a "why show this line" note on every row, plus the suggested slide order.
  - `RESULTS_SUMMARY.md`: the full results digest.

  Vedant approved pushing branch `claude/project-thread-14i093` to GitHub. Also: `setfacl` is not supported on `/scratch` (`Operation not supported`), so `share_with_teammate.sh` cannot work as written. 75336 and 75337 were cancelled. The fallback (group or world read plus a copy to her scratch) is pending a check of `id` and `du`.

- **2026-12-12 · Vedant / Claude Code.** Teammate plan changed: she copies inputs to her own scratch, since ACLs are not supported.
  - vad6929 rsynced the code to `assembly-aware/code-shared` and set `o+x` on `/scratch/vad6929`.
  - A targeted `chmod -R o+rX` is running on only the inputs she needs:
    - `code-shared`;
    - the HF model `cache/huggingface/hub/models--Qwen--Qwen2.5-Coder-14B-Instruct`;
    - `env/overlay-grpo.ext3`;
    - `grpo/setup/cpu_smoke.json`, `grpo/original-examples-v2`, `grpo/human-optimization-training/seeds-typical`;
    - `difftest/human-agreement-v1`;
    - from `expert-iter.UMQOh4`: `train-bestof`, `humans`, `refine1`, `refine2`, `scratch-train/training/adapter`, `scratch-scratchdpo`;
    - `gptoss120b/vllm-openai-v0.15.1.sif`.
  - Her command: `rsync -aR` those paths from `/scratch/vad6929/assembly-aware` to `/scratch/vp2852/assembly-aware`, then `SCRATCH=/scratch/vp2852 bash submit_tests.sh new` from her `code-shared`. Results will land under `/scratch/vp2852/assembly-aware/sft/runs/expert-iter.UMQOh4/`.
  - After her copy, vad6929 runs `chmod o-x /scratch/vad6929`.
  - The `gptoss120b` folder (102 GB) holds the vLLM .sif that generate uses. Clean the rest only, after listing it.

- **2026-12-12 · Vedant / Claude Code.** CPU allowance findings.
  - **Interactive partition.** Jupyter on partition `interactive` is billed 2 CPUs, against 24 on the default partition. Always use it for terminals.
  - **Billed vs requested (sacct since September).** Total billed 291,386 CPU-minutes against 36,420 requested; `ood-jupyter` alone was billed 158,181 against 6,615.
  - **Current usage.** cpu 348,556 / 360,000; gpu 11,314 / 18,000 minutes.
  - **Billing rates.** GPU jobs bill about 12 CPU-minutes per GPU-minute (1-GPU node: 12 CPUs; 2-GPU node: 24 CPUs).
  - **Top-up request.** Vedant emailed Yifei (TA) asking for a top-up. Remaining work was estimated at about 25,000 CPU-minutes: 2 trainings about 4,300 and 7 evaluation chains about 21,000. Shortfall about 14,000.
- Course announcement: burst is OOD-only; there is no `ssh burst` for this course.
- `nohup` targeted chmod (log in `~/chmod.log`) started at 13:21 ET in interactive job 75599.
- `gptoss120b/cache` (78 GB, Singularity build cache) and `gptoss120b/tmp` (17 GB) are being deleted. Kept: `vllm-openai-v0.15.1.sif`, `datasets`, `pilot-58291`, `screen-57462`, `smoke-*`.

- **2026-12-12 · Vaanya / Vedant / Claude Code.** Vaanya (vp2852) copied 54.7 GB of inputs to `/scratch/vp2852/assembly-aware`, which took about 1 h. She refreshed `submit_tests.sh` from GitHub branch `claude/project-thread-14i093` (identical to the `nyu_teammate.zip` version) and ran `submit_tests.sh new` with `SCRATCH=/scratch/vp2852`.
  - Training: RL (GRPO) 75834, safer DPO 75835.
  - Summary jobs: efficient-base 75839, generic-base 75843, scratch-scratchdpo 75846, grpo-typical 75850, grpo-scratch 75854, dpo-safe-typical 75858, dpo-safe-scratch 75862.
  - Results will be in `/scratch/vp2852/assembly-aware/sft/runs/expert-iter.UMQOh4/<run>/bestof_summary.json`.
  - Pending: vad6929 runs `chmod o-x /scratch/vad6929` to close read access.

- **2026-12-12 · Vedant / Claude Code.** At 17:56 ET Vaanya reported:
  - Both training jobs (75834, 75835) are running.
  - `efficient-base` is on an admin hold, and `generic-base` was cancelled by the system. Their chains are presumably 75836-75839 and 75840-75843.
  - Fix: added `requeue_baselines.sh RANGE`. It does the following:
    - prints sacct and the prepare logs;
    - stops if a prepare log has a Python Traceback;
    - otherwise cancels the old range, moves each run folder aside as `<run>.failed-<time>`, and resubmits both chains (prepare, generate 2 h, score 1 h 30, summary).
  - Tested with fake Slurm commands.

- **2026-12-12 19:48 ET · Vaanya / Vedant / Claude Code.** Status update:
  - Vaanya fixed the prepare jobs.
  - Safer DPO training is done, and GRPO is nearly done.
  - The generate jobs on `c24m170-a100-2` keep getting requeued without logs (2-GPU nodes not booting).

  Fix added:
  - `nyu_bestof_generate_1gpu.sbatch`: `c12m85-a100-1`, 1 A100, `--tensor-parallel 1`, 4 h, 60G. This is a new run setting, but the same generation config except `tensor_parallel_size`.
  - `move_generate_1gpu.sh`: for each of the 7 test runs, it finds that run's jobs from sacct SubmitLine.
    - It skips runs that are scored or whose generation is running or done.
    - It moves aside a `run_meta.json` with tensor parallel 2 if no generation was saved.
    - It cancels the run's queued generate, score and summary jobs, then submits generate1 → score → summary, after the run's queued prepare if there is one.
    - It never cancels training or prepare jobs.
    - Tested with fake Slurm commands.
  - Risk: KV cache room on one 40 GB A100 with max_model_len 7168. If vLLM fails at startup, the log `bestof8-generate1-*.out` will say so.

## 2026-12-12 21:10 ET: compiler and architecture portability check (Claude)

- New `bestof_tools/portability_report.py`. For each run and arm (greedy, best of 8), it takes each problem's leanest strong win and recompiles it along with the problem's seed under gcc -O3/-O2/-Os, clang -O3/-O2, arm64 gcc -O3 (`aarch64-linux-gnu-g++`) and arm64 clang -O3 (`--target=aarch64-linux-gnu`). Static assembly only: nothing is executed.
- A win counts as kept in a setup when the model program's weighted count (ARM mul/div classes added) is still below the seed's. Model programs get the same endl cleanup that the reward scored.
- The gcc-O3 setup must reproduce the recorded counts; `gcc_O3_count_mismatches` reports any that differ. Setups whose compiler or ARM headers are missing are skipped and listed.
- Tested on a fake run in the cloud container with all 7 setups (0 mismatches). Not yet run on real data.
- Run from the repo in an interactive session: `python bestof_tools/portability_report.py /scratch/vad6929/assembly-aware/sft/runs/expert-iter.UMQOh4/{scratch-base,dpo-scratch,val-typical-base,dpo-typical} --out portability.json`. Bundle: `nyu_portability.zip`.
- Purpose: test whether the learned patterns generalize beyond x86 GCC (paper generality claim / future-work slide).

## 2026-12-12 21:15 ET: portability results (Claude)

- Ran `bestof_tools/portability_report.py` in the cloud container (g++ 13.3, clang 18.1.3, aarch64-linux-gnu-g++ 13.3) on the inputs packed from NYU (plan, scores, seeds, solution.cpp for scratch-base, dpo-scratch, val-typical-base, dpo-typical): 362 programs × 7 setups, 4m40s. Full JSON: `results/portability_gcc13_clang18_arm64.json`.
- `gcc_O3_count_mismatches` = 211 is expected, because NYU's reward used GCC 11.5. The cluster GCC-11 sanity run was stopped early by choice.
- Best of 8, wins still leaner than the seed (kept/wins), in this order: gcc13-O3, gcc-O2, gcc-Os, clang-O3, clang-O2, arm64-gcc-O3, arm64-clang-O3:
  - scratch-base 16: 14, 13, 10, 12, 12, 13, 12
  - dpo-scratch 28: 26, 24, 20, 23, 22, 26, 22
  - val-typical-base 66: 58, 56, 51, 50, 47, 59, 49
  - dpo-typical 34: 33, 33, 32, 30, 31, 33, 30
- Greedy: scratch-base 10 → 5–8; dpo-scratch 14 → 10–14; typical-base 24 → 21–23; dpo-typical 19 → 15–19.
- Reading: DPO wins are the most portable (rewrite 88–97% kept vs base 71–89%; scratch DPO keeps 20–26 vs base 10–14 in every setup). Median cut of kept DPO rewrite wins stays about 40–46% in all setups. -Os and clang are the hardest settings. This is static only; nothing was executed on ARM.

## 2026-12-12 21:55 ET: anatomy of the wins (Claude)

- Read all 144 best-of-8 strong wins by hand against their seeds (base scratch 16, DPO scratch 28, base rewrite 66, DPO rewrite 34). Files in `results/`: `win_anatomy.md` (findings), `win_notes.md` (one note per win), `win_anatomy.xlsx` (one row per win: tags, note, per-compiler cut, kept-on-all-setups; Patterns sheet with formula summaries), `win_tags.py` (hand tags), `portability_per_win.json`, `anatomy_classes.json` (instruction-class breakdown from `bestof_tools/win_anatomy.py`).
- Main finding: DPO's dominant habit is I/O collapse (iostream -> stdio) in 91% of DPO rewrite wins vs 11% base rewrite (21% vs 0% from scratch), plus string -> char[] (26%), container flattening (24%) and loop fusion/streaming (15%). These are portable: DPO rewrite wins are kept on all 7 compiler setups 79% of the time vs 48% for base.
- The base model's wins include GCC-specific artefacts: manual unrolling that defeats auto-vectorisation (p02836 is +53% under GCC 11 but -75% under GCC 13).
- Limitations to report: 11/144 wins are asymptotically worse algorithms that still pass the runtime gate on small tests (e.g. p03060 DPO greedy -> 2^n; p03364 both DPO runs O(n^3) -> O(n^4)); 2 latent correctness hazards (p02777 DPO first-letter compare; p03823 base drops +MOD); log10 libm substitution.
- Evidence of a learned style: DPO scratch and DPO rewrite independently converge on the same solutions (p02465, p00780, p03364, p03775).
- Correction: the best-of-8 win total across the four runs is 144, not 162.

## 2026-12-12 23:40 ET: teammate (vp2852) job status via sacct -j
- `sacct -u vp2852` / `-u 4766943` give "Invalid user id"; querying by job ID works: `sacct -S 2026-12-08 -X -j <ids> ...` (times shown in UTC).
- COMPLETED: training grpo-step 75834, dpo-train 75835; generates 75844, 75848, 75852, 75860, 76173, 76182, 76206; summaries 75846 (scratch-scratchdpo), 75850 (grpo-typical), 75854 (grpo-scratch), 76175, 76184, 76208 (resubmits, inferred to replace 75839 efficient-base, 75843 generic-base, 75858 dpo-safe-typical; confirm with Vaanya).
- FAILED/CANCELLED: 75843 (failed), 75839 (cancelled), 75858 (failed): all replaced. 75862 dpo-safe-scratch summary auto-cancelled 23:00 ET (likely scoring dependency failed); generate 75860 finished, so only CPU scoring + summary need rerunning (interactive partition).
- Next: get bestof_summary.json files from /scratch/vp2852/assembly-aware/sft/runs/expert-iter.UMQOh4/<run>/ and build comparison tables.

## 2026-12-13 18:30 ET: all seven follow-up runs complete (Vaanya, vp2852)
- dpo-safe-scratch summary regenerated by Vaanya from the completed generate + score outputs. Summaries under /scratch/vp2852/assembly-aware/sft/runs/expert-iter.UMQOh4/<run>/bestof_summary.json.
- Best of 8, strong-correct / strong wins / median reduction among wins (reported by Vaanya; greedy arms not yet received):
  - From scratch (100 problems): generic-base 46/23/16.13%; efficient-base 46/30/32.67%; scratch-scratchdpo 32/30/54.37%; grpo-scratch 50/15/21.54%; dpo-safe-scratch 51/24/14.71%. Earlier: scratch-base 49/16; dpo-scratch (rewrite DPO) 44/28.
  - Rewrite, typical seeds (97 problems): grpo-typical 90/68/11.39%; dpo-safe-typical 90/70/19.81%. Earlier: val-typical-base 88/66; dpo-typical 39/34 (median 45.1%).
- Reading: (1) prompting is a strong baseline from scratch: asking for lean code (efficient-base) matches rewrite-DPO's win count (30 vs 28) at higher correctness; even the generic prompt lifts 16 -> 23. (2) Safer DPO fixes the correctness collapse (typical 90 vs 39 for DPO, 88 base) but keeps only a small win gain (70 vs 66, within noise) and a smaller cut (19.8% vs 45.1%): a correctness vs magnitude trade-off. (3) GRPO is at base level on rewrite (68 vs 66, 11.4%) and below base from scratch (15). (4) Statement DPO (scratch-scratchdpo) gives the largest cuts (54%) at the lowest correctness (32).
- Next: get greedy arms (the thesis headline) and the JSONs for paired per-problem tests; update MUST_SHOW / RESULTS_SUMMARY / talk doc.

## 2026-12-13 18:45 ET: greedy numbers and paired tests over all 11 runs (Claude)
- Source: Vaanya's new_runs.tgz (plan, scores, seeds, solutions for the 7 new runs) plus the earlier 4 runs. Script `bestof_tools/paired_compare.py`, output `results/paired_all_runs.txt` (exact two-sided sign test on per-problem strong wins / strong-correct).
- Greedy, strong-correct / strong wins / median cut. Scratch (100): scratch-base 38/10/15.6; generic-base 36/17/12.1; efficient-base 35/16/17.5; dpo-scratch 36/14/16.0; scratch-scratchdpo 17/15/48.1; dpo-safe-scratch 37/8/19.8; grpo-scratch 40/11/9.6. Rewrite typical (97): val-typical-base 59/24/8.1; dpo-typical 21/19/41.9; dpo-safe-typical 55/30/17.2; grpo-typical 60/26/10.6.
- Greedy wins: no trained model or prompt differs significantly from its untrained baseline (closest: generic vs plain 0.065; dpo-safe-typical vs dpo-typical 19 -> 30, p 0.071; dpo-safe-typical vs base 24 -> 30, p 0.26).
- Best of 8 wins vs scratch-base 16: efficient prompt 30 (p 0.001), dpo-scratch 28 (p 0.012), scratch-scratchdpo 30 (p 0.013), dpo-safe-scratch 24 (p 0.039), generic prompt 23 (p 0.065), GRPO 15 (n.s.). Efficient prompt vs DPO: 30 vs 28 (p 0.77), 30 vs 30 (p 1.0). Rewrite: dpo-safe-typical 70 vs base 66 (p 0.56), GRPO 68 (p 0.82).
- Correctness: scratch-scratchdpo loses correctness significantly (greedy 38 -> 17, p < 0.001); safer DPO restores it (rewrite greedy 21 -> 55, bo8 39 -> 90, both p < 0.001; equal to base).
- Cut size is where DPO differs: greedy median cut dpo-typical 41.9% and scratch-scratchdpo 48.1% vs 8-18% for every base/prompt run.

## 2026-12-13 18:50 ET: cut size on shared wins vs the lean (efficient) prompt (Claude)
- Paired on problems both runs win (`bestof_tools/paired_cut_size.py`, `results/paired_cut_size_shared_wins.txt`, sign test on which cut is bigger).
- From scratch, best of 8: scratch-scratchdpo cuts more than the lean prompt (23 shared, median 55.0% vs 33.3%, bigger on 15, smaller on 3, p 0.008). Rewrite-trained dpo-scratch (21.4% vs 33.3%, p 0.29) and dpo-safe-scratch (13.9% vs 37.1%, p 0.38) do not. Greedy: too few shared wins (5-8) to test.
- Rewrite (no lean-prompt run there; compared to untrained): dpo-typical cuts more (bo8 30 shared, 45.1% vs 23.3%, 26 vs 3, p < 0.001; greedy 7/7 bigger, p 0.016); dpo-safe-typical greedy 6 bigger, 0 smaller (p 0.031), bo8 n.s. (p 0.29).
- Claim to make: only statement-trained DPO beats the lean prompt on cut size; the rewrite DPO's large cuts are shown against the untrained rewrite baseline only.

## 2026-12-13 18:55 ET: related-work notes compiled (Claude)
- `RELATED_WORK_NOTES.md`: papers grouped by role, with arXiv IDs checked today for PIE, EffiBench, Mercury, ECCO, EffiLearner, Effi-Code, Cummins 2023, compiler feedback 2403.14714, LLM Compiler, KernelBench and SuperCoder; plus the current references.bib and the earlier RL-reward review. Sent to Vedant for report drafting.

## 2026-12-13 19:00 ET: generation token cost per run, and the proposal (Claude)
- Median generated tokens, greedy / per sample (from score records `generated_tokens`): scratch-base 290/322; generic-base 218/230; efficient-base 230/254; dpo-scratch 155/186; scratch-scratchdpo 142/152; dpo-safe-scratch 223/254; grpo-scratch 302/324. Rewrite: val-typical-base 581/586; dpo-typical 195/234; dpo-safe-typical 591/603; grpo-typical 598/588.
- Reading: the original DPO roughly halves inference tokens (from scratch 290 -> 155; rewrite 581 -> 195). Safer DPO and GRPO keep base-level length. The proposal promised token cost as a metric, so this goes in the report.
- Proposal (Vedant uploaded): planned 1.5B + GRPO, prompting and iterative compiler-feedback baselines, token cost, human references, held-out evaluation. Deviations for the report: 14B instead of 1.5B; DPO on self-verified wins instead of GRPO (GRPO run as a baseline); all results on validation, evaluation split untouched. AlphaDev (cited in the proposal) added to RELATED_WORK_NOTES.md.

## 2026-12-14 ~00:40 ET: hand reading of the 260 wins in the seven follow-up runs (Claude)
- Read every best-of-8 win (leanest strong win per problem) by hand: generic-base 23, efficient-base 30, scratch-scratchdpo 30, dpo-safe-scratch 24, grpo-scratch 15, dpo-safe-typical 70, grpo-typical 68. Same tag legend plus ASM (inline x86 assembly). 7-compiler check rerun on them (GCC 13 O3/O2/Os, clang 18 O3/O2, ARM64 GCC/clang).
- Files: `results/win_notes_new_runs.md`, `results/win_anatomy_all_runs.xlsx` (11 runs, 404 wins, formulas, recalc 0 errors), `results/win_tags_new_runs.py`, `results/portability_new_runs.json`, `results/portability_per_win_new_runs.json`, `bestof_tools/build_win_anatomy_xlsx.py`.
- Share of wins switching iostream -> stdio: statement DPO 93%, rewrite DPO 91%, lean prompt 37%, untrained typical 11%, rewrite-DPO from scratch 21%, safer DPO 0% (scratch) / 7% (rewrite), GRPO 0% / 4%, generic prompt 0%.
- Kept on all 7 setups: statement DPO 80%, rewrite DPO 79%, safer DPO 71% / 56%, generic 65%, rewrite-DPO scratch 64%, lean 57%, untrained 50% / 48%, GRPO 47% / 50%.
- Safer DPO lost the learned style (reads like the untrained model), which explains its small cuts. GRPO typical p02256 used an inline x86 __asm__ gcd (x86-only exploit).
- ALGO- (worse complexity that passes small tests) in every run (3-17%), often on the same problems (p01151 in 6 runs, p03364 in 5). Hazards: statement DPO 4/30 (p00101, p02900 sieve to 1e4, p02937 overflow, p03611 OOB), safer DPO typical 5/70 (p02936 adj[n][n] VLA, p01151 int-overflow memo key, p00734, p03364, p01360), GRPO typical 4/68.

## 2026-12-14 01:25 UTC: complexity summary added (Claude)
- `results/win_notes_new_runs.md` now ends with a per-run table of ALGO-/ALGO+ counts: 30/404 wins (7%) got asymptotically slower; best model (rewrite DPO) kept or improved complexity in 31/34 (91%), only 2 meaningful slowdowns (p03364, p03060). Showcase p03557: DPO kept binary search at count 444 while untrained/GRPO went O(n^2) at 561.

## Future-work plan (2026-12-14, Claude)
- Tree diagram: `results/future_work_tree.png` (also Mac `transfers/future_work_tree.png`).
- Goal: lean, correct and portable code by default. Order of work 1 -> 2 -> 3; immediate checks any time.
  1. Fix the signal: max-size test inputs; executed-instruction reward (perf/Valgrind gate, then static ranking).
  2. Retrain on it: DPO + supervised term (lean habits of DPO with safer-DPO correctness); larger training set.
  3. Generalize: multi-compiler reward (x86/ARM, GCC/Clang); application-specific optimization (GPU work renamed to this; ignore GPU for now).
  - Immediate checks: DPO + lean prompt; held-out evaluation split for best models.

## Report figures (2026-12-14, Claude)
- Report draft reviewed (9 pages incl. refs; target 4-7). Suggested: drop Figure 1 (token trade-off; Table 1 has the numbers), trim 5.3/6.3/6.4.
- New figures in `results/report_figs/` (PDF + PNG), made by `bestof_tools/report_figures.py <outdir> <newruns dir>`:
  - `fig_tradeoff`: best-of-8 strong correctness vs median reduction, marker size = wins, scratch and rewrite panels (Table 2 numbers).
  - `fig_paired_reduction`: efficient prompt vs statement-trained DPO on 23 shared bo8 wins; median 33.3% -> 55.0%, DPO larger 15 / smaller 3 / equal 5, p = 0.008.

## Report figures restyled (2026-12-14, Claude)
- Replaced bubble/slope plots with bar charts (user found dots ugly). `fig_tradeoff` removed.
  - `results/report_figs/fig_bestof8_overview.{pdf,png}`: Table 2 best-of-8 as three aligned horizontal-bar panels (correct, wins, median reduction); grey untrained, blue DPO, orange GRPO.
  - `results/report_figs/fig_paired_reduction.{pdf,png}`: sorted per-problem difference (DPO minus efficient prompt) on the 23 problems both runs won; 15 larger, 3 smaller, 5 equal; median 33.3% -> 55.0%; p = 0.008.
- Note for the report text: 23 is the overlap of two 30-win runs, not a total.

## Paired-reduction figure now 2x2 (2026-12-14, Claude)
- `results/report_figs/fig_paired_reduction.{pdf,png}`: statement-trained DPO (scratch-scratchdpo) vs baselines on problems both won, sorted per-problem difference.
  - Greedy vs efficient prompt: 7 shared, larger 5 / smaller 2, median 44.4% -> 56.9%, p = 0.453.
  - Best-of-8 vs efficient prompt: 23 shared, 15 / 3 / 5 equal, 33.3% -> 55.0%, p = 0.008.
  - Greedy vs untrained (scratch-base): 5 shared, 5 / 0, 43.2% -> 58.0%, p = 0.062.
  - Best-of-8 vs untrained: 9 shared, 9 / 0, 21.5% -> 60.5%, p = 0.004.

## Paired-reduction figure trimmed to 1x2 (2026-12-14, Claude)
- User asked for only DPO vs efficient prompt: greedy (7 shared of 16/15 wins, 5/2, p = 0.453) and best-of-8 (23 shared of 30/30, 15/3/5, p = 0.008). Untrained-baseline rows dropped (numbers kept in h58).

## Paired-reduction figure 2x2 vs efficient prompt (2026-12-14, Claude)
- Rows: statement-trained DPO (scratch-scratchdpo), rewrite-trained DPO (dpo-scratch); cols: greedy, best-of-8; all vs efficient-base on problems both won.
  - Rewrite-trained DPO greedy: 8 shared, 5/3, 17.5% -> 14.0%, p = 0.727.
  - Rewrite-trained DPO best-of-8: 23 shared, larger 8 / smaller 14 / equal 1, 33.3% -> 21.4%, p = 0.286 (prompt cuts more; not significant).

## Paired-reduction figure back to 1x2 (2026-12-14, Claude)
- User chose the statement-trained DPO vs efficient prompt version (greedy + best-of-8). Rewrite-trained row numbers stay recorded in h60.

## Paired-reduction figure final 2x2 (2026-12-14, Claude)
- Rows: scratch (statement-trained DPO vs efficient prompt), rewriting (original DPO dpo-typical vs untrained val-typical-base). Cols: greedy, best-of-8.
  - Rewriting greedy: 7 shared (wins 24 / 19), DPO larger 7 / 0, median 7.4% -> 60.5%, p = 0.016.
  - Rewriting best-of-8: 30 shared (wins 66 / 34), 26 / 3 / 1 equal, 23.3% -> 45.1%, p < 0.001.
- Use for the claim: on rewriting, DPO cuts deeper on the same problems; its lower win count (34 vs 66) comes from correctness loss (39 vs 88 correct), not weaker efficiency.

## Motivation figure (2026-12-14, Claude)
- `results/report_figs/fig_headroom.{pdf,png}` from `bestof_tools/headroom_figure.py recheck14b/comparison.csv <outdir>`.
- Sorted per-problem human vs Qwen2.5-Coder-14B reductions on 182 matched passing pairs: instructions median 51.9%, human better 157 (86.3%), 7 bars clipped at -100%; runtime median 13.4%, human better 173 (95.1%). For report section 1 / 6.1.

## Motivation figure redone on the full 746-problem study (2026-12-14, Claude)
- `fig_headroom` now: (a) Qwen2.5-Coder-14B outcomes on 746 (313 pass / 373 wrong / 60 compile error, from data/qwen14b_baseline/comparison.csv); (b) gap to lowest-count human on the 313 passing, median 72.6%, human better 309 (98.7%); (c) runtime gap to fastest human on the 182 timed problems (recheck14b), median 13.4%, human better 173 (95.1%).
- Usage: `bestof_tools/headroom_figure.py data/qwen14b_baseline/comparison.csv recheck14b/comparison.csv <outdir>`.
- Note: report text's 51.86% is vs the fastest human on 182; panel (b) is vs the lowest-count human on 313.

## Motivation figure simplified (2026-12-14, Claude)
- `fig_headroom` is now two plain bar pairs (model vs best human, medians): weighted instructions 213 vs 59 on 313 passing problems (human better on 309); runtime 3.79 ms vs 3.29 ms on 182 timed problems (human faster on 173).

## Motivation figure as histograms (2026-12-14, Claude)
- `fig_headroom` now two histograms: instruction reduction by lowest-count human on 313 passing problems (median 72.6%, human better 309) and runtime reduction by fastest human on 182 (median 13.4%, human faster 173).
- 182 = problems whose exhaustive human-timing search (356,279 programs) had completed, in processing order, out of 313; not a quality filter.

## Motivation figures on the 182 timed problems (2026-12-14, Claude)
- `fig_headroom` (option A): subset bars 746 -> 313 solved -> 182 timed, then histograms of instruction (median 51.9%, human leaner 157) and runtime (median 13.4%, human faster 173) reductions for the SAME fastest human solution; both on 154/182. Red = Qwen better, blue = human better.
- `fig_headroom_bands` (option C): same 182 as stacked share bars (instructions: Qwen better 14%, 50%+ 53%; runtime: 10-25% band 85%).
- Script: `bestof_tools/headroom_figure.py recheck14b/comparison.csv <outdir>`.

## Motivation figure 2x2 (2026-12-14, Claude)
- `fig_headroom` now 2x2: (a) 746 -> 313 -> 182 subsets; (b) instruction histogram (182, median 51.9%); (c) runtime histogram (same 182 solutions, median 13.4%); (d) Qwen2.5-Coder-1.5B inference-time strategies from report Table 1: standard 91k tokens 10/100 all-original correct, assembly-aware 100k 8/100, iterative refinement 528k 11/100.

## Motivation panel (d) switched to instruction change (2026-12-14, Claude)
- (d) now shows mean cleanup-adjusted instruction reduction vs standard prompt for Qwen2.5-Coder-1.5B (report Table 1): assembly-aware -24.5% (7 matched, 1.1x tokens), iterative refinement +3.2% (9 matched, 5.8x tokens); correctness numbers removed per user. Medians were 0 for both.

## Motivation figure final: 3 panels (2026-12-14, Claude)
- User dropped panel (d) (1.5B). `fig_headroom` is now one row: (a) 746 -> 313 -> 182 subsets, (b) instruction histogram median 51.9%, (c) runtime histogram median 13.4%, same 182 fastest-human solutions.

## Report review checklist, to apply on Vaanya's next draft (2026-12-14, Claude)
- Title: "Assembly-Aware Code Generation (AACG)" (user decision).
- Fix: 6.3 reports GRPO on the reserved evaluation cohort, but 6.8/Conclusion say that cohort is untouched; reconcile.
- Add bo8 vs standard-prompt significance: rewrite DPO 16 -> 28 p = 0.012, statement DPO p = 0.013, correctness DPO p = 0.039, efficient prompt p = 0.001.
- Add final DPO details: pair count, beta 0.5, lr 5e-6, 1 epoch, fresh LoRA, correctness-DPO mix direction 1 : correctness 2.
- Reconcile 747 (5.1) vs 746 (baseline). Reference fig_headroom in 6.1 and fig_paired_reduction in 6.5; say 182 = completed timing search.
- Cuts: drop token figure; shrink 5.3/6.2 and Table 1; trim 6.3 detail; shorten 6.4, 5.2; abstract to ~170 words.
- Story/readability (add to review list): 6.2-6.4 read like a lab log; keep only "didn't work well enough, so we moved on". Add a one-line configuration roadmap at the start of Section 6 or in 5.6. Open 6.8 with a one-sentence takeaway before the limitations.
- Suggested report outline: 1 Intro (+Fig 1, contribution bullets); 2 Related Work; 3 Setup (problem, data/splits, scoring, verification, runtime gate); 4 Preliminary Approaches (prompting/refinement, GRPO, SFT/teacher; method+result together); 5 Preference Optimization (expert iteration, DPO pairs, training details, configuration roadmap); 6 Results (Table 2, paired figure, significance, behaviour, portability, runtime); 7 Discussion & Limitations (open with takeaway); 8 Conclusion & Future Work; 9 Individual Contributions at the end. Use consistent run names across table, figures and text.
- Course guidelines (Final_Presentation_and_Final_Report PDF): report sections required in order: Introduction, Individual contribution, Problem Description, Related work, Method, Experiment results, Conclusion; NeurIPS 2024 template; 4-7 pages; due 12/20 11:59pm. Outline in h73 revised to keep these headings: Method = 5.1 Data/scoring/verification, 5.2 Preliminary approaches, 5.3 Preference optimization; Results = 6.1 Headroom, 6.2 Preliminary results (short), 6.3 DPO main results, 6.4 Behaviour/portability, 6.5 Discussion & limitations. Individual contribution stays 2nd. Presentation 12/16: 25+5 min; rubric weights organization/clarity 25, technical approach 15, depth 15, Q&A 15, problem/motivation 10, results 10, team/time 10; parts: intro, background, methodology, evaluation, conclusion.

## Review of report draft v2 (2026-12-14, Claude)
- v2 (9 pp incl. refs) uses NeurIPS template, fig_headroom_bands as Fig 1, own Table-2 bar chart as Fig 3, fig_paired_reduction 2x2 as Fig 4; numbers checked and match.
- Remaining: body runs onto p8 (cut Fig 2, the 1.5B plots); eval-split contradiction (6.3 vs 6.8/Conclusion) still present; statistical-analysis paragraph should add bo8 vs standard-prompt p-values; 5.6 still lacks DPO pair count / beta / lr / epochs / correctness-DPO mix. Optional: title to "Assembly-Aware Code Generation", intro contribution bullets, trim 6.3.

- **2026-12-14 · Claude Code (h76).** Report review correction: 6.3's "reserved evaluation cohort" is accurate. Per GRPO_RESULTS.md, jobs 54338/54339 scored the 14B GRPO arms (base 35, control 35, assembly 39 of 100) one-shot on the 100 reserved evaluation problems. The DPO and best-of-8 work is on validation only. The earlier review item "change 6.3 to validation set" is withdrawn; 6.8 and the Conclusion were reworded so they no longer claim the evaluation split is untouched.

- **2026-12-16 · Claude Code (h77).** NYU HPC raised vad6929's limits on csci_ga_3033-2026fa: GrpTRESMins cpu=500000, gres/gpu=36000 (were 360000 / 18000). At the last check usage was cpu 348,556 and gpu 11,314 minutes, so about 151,000 CPU-minutes and about 411 GPU-hours remain. Keep using the `interactive` partition for terminal work.

- **2026-12-17 · Claude Code (h78).** Post-presentation plan; the vad6929 HPC account expires 12/31/26 (renewal sponsorship requested from the course). Prepared, not submitted: `submit_dpo_efficient.sh`, immediate experiment 1. It runs the statement-trained DPO adapter (`scratch-train/training/adapter`) and the correctness-oriented DPO adapter (`dpo-safe/training/adapter`) with EFFICIENT_PROMPT on the 100 validation problems, as `statement-dpo-efficient` and `dpo-safe-efficient` under `expert-iter.UMQOh4`. Seeds, engine and scoring match the earlier tests. Compare paired against scratch-scratchdpo, dpo-safe-scratch and efficient-base. Run as vad6929: `bash submit_dpo_efficient.sh`. Before 12/31, copy `expert-iter.UMQOh4` summaries, scores and adapters off /scratch.

- **2026-12-17 · Vedant / Claude Code (h79).** Submitted `submit_dpo_efficient.sh` as vad6929 (20:37 UTC). The correctness-oriented DPO adapter was not readable in any scratch, so it is being retrained under vad6929 with the same recipe (β 0.5, lr 5e-6, 1 epoch, direction:correctness pairs 1:2) as job 83119 → `expert-iter.UMQOh4/dpo-safe/training/`. Tests on the 100 validation problems with EFFICIENT_PROMPT: statement-dpo-efficient prepare 83120, generate 83121, score 83122, summary 83123; dpo-safe-efficient (afterok 83119) prepare 83124, generate 83125, score 83126, summary 83127. The retrained adapter will differ from the teammate's by seed and hardware, so compare dpo-safe-efficient against a rerun of dpo-safe-scratch with this adapter if the gap is small. Result pending.

- **2026-12-17 · Vedant / Claude Code (h80).** Result: statement-dpo-efficient (83120-83123, adapter a08b3248…, the same adapter as scratch-scratchdpo). Strong tests, on 100 validation problems:

  | Run | Greedy correct | Greedy wins | Greedy median cut | Best-of-8 correct | Best-of-8 wins | Best-of-8 median cut |
  |---|---|---|---|---|---|---|
  | Statement DPO + efficient prompt | 20 | 16 | 44.8% | 34 | 32 | 52.6% |
  | Statement DPO, plain prompt | 17 | 15 | 48.1% | 32 | 30 | 54.4% |
  | Efficient prompt, no DPO | 35 | 16 | 17.5% | 46 | 30 | 32.7% |

  Reading: the prompt adds almost nothing on top of DPO (+2 wins, +2 correct, similar cut), so the effects are not additive. DPO already captures what the prompt asks for, and its correctness gap to the prompted base (34 vs 46) remains. The paired test needs per-problem `scores/`. dpo-safe-efficient is waiting on training 83119.

- **2026-12-17 · Vedant / Claude Code (h81).** Next direction: dynamic instruction counts and better DPO data. Added the large-input verifier `scaletest_tools/scaletest.py` with `nyu_scaletest_generate.sbatch` (GPT-OSS-120B, 2×A100, 3h), `nyu_scaletest_cpu.sbatch` (build/rescore/summary) and `submit_scaletest.sh`. Steps: (1) GPT-OSS writes an input generator per validation problem (`gen.py SCALE SEED`, scales 0.25 and 1.0, seeds 1 and 2); (2) build keeps an input only if ≥3 accepted human solutions agree on the output; (3) rescore reruns every strong win (verified + strong tests) from the existing runs on these inputs, measuring executed instructions with valgrind callgrind (NYU has no perf; perf_event_paranoid=2) and CPU time against the seed program; (4) verdicts: complexity_regression (timeout at scale 1.0 or cost-ratio growth ≥2 from 0.25 to 1.0), fails_large_input, wrong_on_large_input, not_cheaper_at_scale, survives. Checked locally on a synthetic problem: O(n²) rewrite flagged (ratio 6.3→30.3), hashmap rewrite survives (~0.93), wrong program caught. Validation split only. Compare with the manual estimate of 30/404 complexity regressions. Then: relabel DPO pairs with this verifier, retrain DPO with a supervised term. Run as vad6929 after uploading the four files: `bash submit_scaletest.sh`. Not submitted yet.

- **2026-12-17 · Vedant / Claude Code (h82).** Scale test submitted: generate 83209, build 83211, rescore 83212, summary 83213 (5 runs; output `$SCRATCH/assembly-aware/scaletest/v1`). Generate 83209 (GPT-OSS, 2×A100) is running; the CPU jobs were rejected ("CPU count per node can not be satisfied") because `n2c48m24` refuses 32 CPUs / 48G. CPU jobs now use 16 CPUs / 16G (rescore 8h). `GEN_JOB=<id> bash submit_scaletest.sh` chains build/rescore/summary onto an existing generate job and skips prepare. Runs found with scores under vad6929: scratch-base, dpo-scratch, val-typical-base, dpo-typical, statement-dpo-efficient (generic-base, efficient-base, scratch-scratchdpo, dpo-safe-scratch, grpo-scratch, dpo-safe-typical, grpo-typical have no readable scores/ under vad6929).

- **2026-12-17 · Vedant / Claude Code (h83).** dpo-train 83119 COMPLETED (2h19, 154 steps, 1,232 pairs); dpo-safe-efficient generate 83125 done, scoring running. Scale-test generate 83209 FAILED after 24 s: the GPT-OSS weights are no longer in `gptoss120b/cache/huggingface` (that cache was deleted on 12/12, see h-entry at line ~488) and the job ran with HF_HUB_OFFLINE=1. 83211/83212 cancelled, 83213 failed. Fix: generate now runs online (no offline flag, no local_files_only) and re-downloads the weights into the same cache; time limit 4h. Resubmit with `bash submit_scaletest.sh`.

- **2026-12-17 · Claude Code (h84).** Resubmit hit "Output folder holds a different scaletest": SCALES/SEEDS were tuples and the saved config.json lists, so the equality check always failed on rerun. Now lists. Also fixed the summary's median instruction ratio lookup (JSON keys are strings). Same `scaletest/v1` folder; rerun `bash submit_scaletest.sh`.
  Resubmitted (h84): generate 83282 (downloads GPT-OSS weights first), build 83283, rescore 83284, summary 83285.

- **2026-12-17 · Vedant / Claude Code (h85).** Result: dpo-safe-efficient (adapter bbca9f6d…, retrained by 83119 under vad6929) on 100 validation problems, strong tests. Greedy: 33 correct / 22 wins / 24.9% median cut. Best of 8: 49 / 33 / 40.8%. For reference: dpo-safe-scratch (teammate's adapter, plain prompt) greedy 37/8/19.8, bo8 51/24/14.7; efficient-base greedy 35/16/17.5, bo8 46/30/32.7; statement-dpo-efficient greedy 20/16/44.8, bo8 34/32/52.6. Highest win counts so far (greedy 22, bo8 33) while keeping correctness near the base. Unlike statement DPO, the prompt seems to add on top of correctness DPO, but the adapter differs from the teammate's, so `submit_dpo_safe_plain.sh` runs the same retrained adapter with the plain prompt as `dpo-safe-scratch-v2`. Paired tests need `scores/`.
  Submitted dpo-safe-scratch-v2: prepare 83286, generate 83287, score 83288, summary 83289.

- **2026-12-18 · Vedant / Claude Code (h86).** Results.
  - Control dpo-safe-scratch-v2 (retrained correctness-DPO adapter, plain prompt): greedy 38 correct / 11 wins / 18.0%; best of 8 50 / 23 / 13.9%. Matches the teammate's adapter (37/8, 51/24), so the jump in dpo-safe-efficient (greedy 22 wins, bo8 33) comes from the efficient prompt. Correctness DPO + efficient prompt stack; statement DPO + efficient prompt do not.
  - Scale test v1 finished: generate 83282 (12 min; 100/100 generators on the first attempt), build 83283 (ready 90, partial 7, no agreed inputs 3; 363 tests), rescore 83284 (11 min), summary 83285. Strong-win candidates on large inputs (valgrind): scratch-base 51 → survives 7, not_cheaper 43, regression 1; dpo-scratch 89 → 49 / 33 / 7; val-typical-base 183 → 146 / 34 / 3. Median executed-instruction ratio vs the seed at scale 1.0 is ≈1.00 for all three, so many static wins do not change executed work. Before trusting this, check input sizes and the ratio spread: `python3 scaletest_tools/inspect_scaletest.py $SCRATCH/assembly-aware/scaletest/v1`. "not_cheaper" currently means ratio ≥ 1.0, so 1.002 counts; the inspector splits out 0.98-1.02.

- **2026-12-18 · Vedant / Claude Code (h87).** Inspector output (scale test v1, per strong-win solution, executed instructions vs seed at scale 1.0): large tests are real (scale-1.0 inputs median 100 KB; seed executes median 58M instructions). Solutions with ≥2% fewer executed instructions: scratch-base 0/50, val-typical-base 42/181, dpo-scratch 8/83, dpo-typical 36/113, statement-dpo-efficient 39/105; most of the rest are within ±2% and 9-18 per run execute >10% more. Among real DPO wins about half cut >50%. Counts are per solution (samples counted separately); the inspector now also prints per-problem counts for greedy and best-of-8. Added `submit_scaletest_more.sh`: reruns efficient-base under vad6929 as efficient-base-v2, rescoring it with dpo-safe-efficient and dpo-safe-scratch-v2 (24 CPUs, 24G), then a summary over all 8 runs. Next: training-split scale test to relabel DPO pairs by executed instructions.
  Submit note: the first run queued the efficient-base-v2 chain, then the 24G rescore was rejected ("Memory specification can not be satisfied"). Rescore now uses the 16 CPU / 16G default; EFF_JOB=<summary id> attaches it to the queued chain.
  Submitted: efficient-base-v2 prepare 83351, generate 83352, score 83353, summary 83354; scale-test rescore 83356 (dpo-safe-efficient, dpo-safe-scratch-v2, efficient-base-v2), summary over 8 runs 83357.

- **2026-12-18 · Claude Code (h88).** Per-problem real wins (strong static win AND ≥2% fewer executed instructions than the seed at scale 1.0; 90 problems with full large tests). Format: problems with a real win / problems with a strong static win that ran on large tests; median real cut.
  | Run | Greedy | Best of 8 |
  |---|---|---|
  | scratch-base | 0 / 6 | 0 / 9 |
  | dpo-scratch | 1 / 12 (3.9%) | 6 / 21 (55.4%) |
  | statement-dpo-efficient | 3 / 10 (24.5%) | 12 / 26 (49.8%) |
  | val-typical-base | 6 / 19 (6.3%) | 19 / 57 (6.4%) |
  | dpo-typical | 5 / 17 (43.7%) | 12 / 29 (41.4%) |
  From the statement, DPO goes from 0 to 6-12 real wins. In the rewrite setting the base has more real wins (19 vs 12) but they are small (median 6% vs 41%). Overall only about a third of strong static wins are real.

- **2026-12-18 · Vedant / Claude Code (h89).** Dynamic DPO prepared (`submit_dynamic_dpo.sh`, not yet submitted).
  - `scaletest.py pool`: for each training problem of `train-bestof`, measures every strong-correct program dpo.py can pair (best-of candidates, refine1/refine2, checked humans) against the seed on large inputs (valgrind). Output `scaletest/train-v1/pool/<pid>.json`, keyed by program text sha256.
  - `dpo.py train --dynamic-pool DIR [--dynamic-win-ratio 0.98] [--static-only-pairs N]`: strong-correct programs are labelled by executed instructions at the top scale. Chosen = ≤0.98 of the seed's (lowest ratio first, humans included, any static status). Rejected: `static_only` (static win, no real gain), `direction` (no real gain or complexity regression), `correctness` (static failures plus wrong/failing on large inputs). Problems without large tests are skipped. Without the flag, behaviour is unchanged (checked on a synthetic problem). The chosen-NLL term (alpha 1.0) was already in dpo.py.
  - Chain: prepare → generate → build → pool (16 CPUs, 8h) → train dyn-safe (correctness recipe: β 0.5, lr 5e-6, 1 epoch, direction 1, correctness 2, static_only 1) and dyn-statement (statement recipe: scratch prompt, unchanged 1, lr 1e-5, 1 epoch, static_only 1), both fresh LoRA → validation tests (efficient and plain prompt for each) → rescore on scaletest/v1 → summary over all 12 runs.
  - `nyu_scaletest_cpu.sbatch` passes `$SCALETEST_EXTRA` through for pool flags.
  Submitted (h89): train scale test generate 83370, build 83371, pool 83372 (530 training problems); train dyn-safe 83373, dyn-statement 83374; tests dyn-safe-efficient 83375-83378, dyn-safe-scratch 83379-83382, dyn-statement-efficient 83383-83386, dyn-statement-scratch 83387-83390; rescore 83391, summary 83392.
  Delivery preference (Vedant): send NYU file updates as one zip that unpacks into `~/projects/Assembly-Aware-Code-Gen` with folders in place, not loose files.

- **2026-12-18 · Vedant / Claude Code (h90).** Overnight results.
  - Training pool (pool 83372, 2h59): 530 problems, 485 with full large tests; 7,486 strong-correct programs; 1,938 execute ≥2% fewer instructions than the seed; 360 problems have at least one real win (the static labels had 76 problems with a win). Verdicts: survives 4,225, not_cheaper 2,923, complexity_regression 250, wrong_on_large 57, fails_large 31.
  - Dynamic pairs: dyn-safe 352 problems paired (static_only 230, direction 260, correctness 611); dyn-statement 359 (static_only 232, direction 467, unchanged 359, correctness 323); 126 problems have no real-win chosen. Training: dyn-safe 83373 (2h04), dyn-statement 83374 (1h03).
  - Validation, strong tests, greedy / best of 8 (correct, wins, median cut): efficient-base-v2 34/13/15.2, 48/32/36.1 (teammate's efficient-base 35/16, 46/30); dyn-safe-scratch 37/11/23.9, 52/22/10.4; dyn-statement-scratch 28/11/39.5, 43/21/37.6.
  - Real per-problem wins (≥2% fewer executed instructions, greedy / best of 8): efficient-base-v2 4 / 9; dpo-safe-efficient 7 / 9; dpo-safe-scratch-v2 2 / 4; statement-dpo-efficient 3 / 12; dpo-typical 5 / 12; val-typical-base 6 / 19; scratch-base 0 / 0. So the efficient prompt alone reaches 9 real best-of-8 wins; the earlier DPO adapters add little on the real measure.
  - dyn-safe-efficient and dyn-statement-efficient generate jobs (83376, 83384) were CANCELLED before starting (0 s, cause unknown); prepare had finished. Rescore 83391 was cancelled and summary 83392 failed as a result. `submit_dyn_resume.sh` (zip `nyu_dyn_resume.zip`) reruns generate → score → summary for both, then rescores all four dynamic runs and writes the summary.
  Resubmitted (h90): dyn-safe-efficient generate 83901, score 83902, summary 83903; dyn-statement-efficient 83904-83906; rescore 83907, summary 83908.
  Training pool, best real win per problem (360 problems): median cut 52.4%; 2-10% 83, 10-50% 92, ≥50% 185. Best program from humans 288, refine rounds 46, samples 23, greedy 3, so the model itself has a real win on only 72 training problems; the chosen answers are mostly human programs.
  83901 was held by Slurm (user_env_retrieval_failed_requeued_held, a system hold users cannot release; likely the same cause as the overnight cancellations). Cancelled 83901-83903, 83907, 83908 and resubmitted dyn-safe-efficient: generate 83911, score 83912, summary 83913; rescore 83914 (afterok 83913 and 83906), summary 83915.

- **2026-12-18 · Vedant / Claude Code (h91).** Dynamic DPO results (validation; static strong tests: correct / wins / median cut; real = per-problem ≥2% fewer executed instructions on large inputs, greedy / best of 8):
  | Run | Greedy static | Bo8 static | Real greedy | Real bo8 |
  |---|---|---|---|---|
  | efficient-base-v2 (no DPO) | 34/13/15.2 | 48/32/36.1 | 4 | 9 |
  | dyn-safe-efficient | 33/15/21.4 | 50/31/40.5 | 5 | 9 |
  | dyn-safe-scratch | 37/11/23.9 | 52/22/10.4 | 1 | 4 |
  | dyn-statement-efficient | 9/7/51.9 | 32/18/54.1 | 0 | 6 |
  | dyn-statement-scratch | 28/11/39.5 | 43/21/37.6 | 2 | 4 |
  | statement-dpo-efficient (old) | 20/16/44.8 | 34/32/52.6 | 3 | 12 |
  | dpo-safe-efficient (old) | 33/22/24.9 | 49/33/40.8 | 7 | 9 |
  Dynamic labels did not raise real wins: dyn-safe matches the efficient prompt alone (9), dyn-statement lost greedy correctness (9 correct). Likely cause: 288 of 360 chosen answers were human programs, off the model's own distribution. The efficient prompt alone is as strong as any DPO model on real wins. Jobs: 83904-83906, 83911-83915 completed.

- **2026-12-18 · Vedant / Claude Code (h92).** Next direction: on-policy DPO dropped (the model's own real wins cover only ~72 training problems). Prepared execution-profile feedback at test time, then GRPO with an executed-instruction reward.
  - `scaletest.py profile --runs SOURCE`: per validation problem, up to 4 strong-correct answers of SOURCE (static wins first) are run on one large input per scale; callgrind at full size gives per-line executed instructions (own source lines, inclusive of non-inlined calls). Writes `scaletest/v1/profile-<source>/<pid>.json` with a plain-language note (instructions at 1/4 and full size, growth, top 5 lines with %, share in library code; or wrong/timeout on large input).
  - `refine.py prepare --profile DIR`: one feedback prompt per profiled answer (original prompt + previous answer + profile note + PROFILE_INSTRUCTION). Generate/score/summary unchanged.
  - `scaletest.py rescore` now accepts refine rounds (seeds from refine.json seed_run, candidates cand/<pid>/<key>); the inspector reports a separate `refine` arm.
  - `submit_profile_refine.sh` (zip `nyu_profile_refine.zip`): sources efficient-base-v2 (no adapter) and statement-dpo-efficient (scratch-train adapter), runs profile → refine prepare/generate/score/summary → rescore on scaletest/v1. Tested locally on a synthetic problem (profile notes, refine prepare, refine rescore).

- **2026-12-18 · Vedant / Claude Code (h93).** `nyu_profile_refine.zip` copied to the Mac project folder; the user was told to run `unzip -o nyu_profile_refine.zip && bash submit_profile_refine.sh` (job IDs pending). Vedant asked for a stronger RL reward. Planned GRPO reward on executed instructions (callgrind, scale 1.0 large inputs): no program/compile fail −1; wrong −1 + 0.5 × fraction of tests passed; correct on small but wrong/timeout on large −0.25; fully correct `clip(log(seed/count) / log(seed/best_pool), −1, 1.5)` with best_pool from the train-v1 dynamic pool; −0.5 extra on complexity regression. Advantages normalised by group std; train only on problems with ≥1 correct sample; 3 on-policy rounds (generate, score, update). Being implemented; not yet submitted.
- **2026-12-18 · Vedant / Claude Code (h94).** At Vedant's request the h93 reward was checked against literature and simplified. Adopted reward (after arXiv 2508.20124, which also uses CPU instruction counts): broken/no program −1; fails any test incl. large inputs 0; fully correct 1 + min-max of −log(executed instructions) over the group's correct samples, spread capped at 1 (S_max = min(2, 1 + max G − min G)). Dropped: partial test credit (arXiv 2605.02944: no final gain, rewards brute force), separate complexity penalty, best-pool target. Keep DAPO-style skip of equal-reward groups. Watch for hard-coded tables/caching; start from the most accurate adapter (dpo-safe); consider RLOO (2508.20124 found it kept correctness better than GRPO). Implementation in progress.
- **2026-12-18 · Vedant (h95).** Profile-feedback refine submitted (`submit_profile_refine.sh`). profile-efficient-base: profile 84011, prepare 84012, generate 84013, score 84014, summary 84015. profile-statement-dpo: profile 84016, prepare 84017, generate 84018, score 84019, summary 84020. Rescore of both refine runs on scaletest/v1: 84021. Job IDs: 84011-84021.
- **2026-12-18 · Claude Code (h96).** Built on-policy RL with the executed-instruction reward; bundle `transfers/nyu_rl_dynamic.zip` (grpo_step.py, scaletest.py, nyu_rl_dynamic.sbatch, submit_rl_dynamic.sh). Not yet submitted.
  - `grpo_step.py --reward dynamic --pool-dir DIR [--advantage rloo|grpo|mean] [--save-every 25]`: broken (truncated, invalid, compile error) −1; compiles but fails originals, human-agreement or large tests 0; correct 1 + min-max of −ln(instruction ratio at scale 1.0) over the group's correct samples, top capped at min(2, 1 + spread) (arXiv 2508.20124). RLOO advantages by default for dynamic; equal-reward groups skipped; problems without a scored pool skipped; checkpoint every 25 steps to `training/checkpoint`. Old human_gap reward unchanged (still the default).
  - `scaletest.py pool --pool-name NAME` writes to `OUT/NAME/` (so per-round pools do not reuse train-v1's cached `pool/`); `summary` lists runs without a rescore folder as "not rescored" instead of crashing.
  - `submit_rl_dynamic.sh [ROUNDS=3]`: from `dpo-safe/training/adapter`, efficient prompt, seeds-typical (checked against train-bestof's seed manifest). Per round under `expert-iter.UMQOh4/rl-dynamic/roundN/`: training best-of-8 (draw offset 8(N−1); prepare, generate 5h, score array 0-29, summary), pool on `scaletest/train-v1` as `rl-roundN` (8h), update (1×A100, lr 1e-5), validation best-of-8 `rl-rN-val` and rescore on scaletest/v1; final summary afterany over all rounds plus the earlier runs.
  - Tested locally: synthetic problem with 8 samples (fast hashmap, wrong-on-large, seed copy, slower correct, compile error, wrong on originals, truncated, duplicate) gave rewards 1.55/0/1.48/1.0/−1/0/−1/1.55; submit script dry-run with a fake sbatch produced the 34-job chain with correct dependencies and pool names. The GPU update loop itself was not run here (only the checkpoint save was added to it).
- **2026-12-18 · Vedant (h97).** Profile-feedback refine 84011-84021 all COMPLETED (profile ~5 min, generate 4-5 min, rescore 5 min). Static (refine_summary): profile-efficient-base 141 prompts, real static wins this round 29 problems (7 new), 33 → 40 after, median 41.9%; transitions win→failed 12, correct→failed 21. profile-statement-dpo 89 prompts, 25 problems (1 new), 34 → 35, median 44.4%; win→failed 17. Dynamic (scaletest/v1 inspector, real = ≥2% fewer executed instructions): profile-efficient-base refine 10 problems (≥50%: 3, median cut 32.1%) vs its source efficient-base-v2 best-of-8 9; profile-statement-dpo refine 10 (≥50%: 5, median 45.7%) vs source statement-dpo-efficient best-of-8 12. Union per problem pending.
- **2026-12-18 · Vedant (h98).** Union of real wins (validation, problems, non-greedy, survives): efficient-base-v2 best-of-8 9, its profile refine 10, new 5, union 14. statement-dpo-efficient best-of-8 12, refine 10, new 0, union 12. Profile feedback helps the base model (9 → 14) but adds nothing on top of statement DPO.
- **2026-12-18 · Vedant (h99).** `submit_rl_dynamic.sh` submitted (3 rounds), 84249-84282 (inferred from squeue order; exact lines in `rl-dynamic/jobs.txt`). Round 1: prepare 84249, generate 84250, score 84251 (0-29), summary 84252, pool 84253, update 84254, val prepare 84255, generate 84256, score 84257, summary 84258, rescore 84259. Round 2: 84260-84270 (update 84265). Round 3: 84271-84281 (update 84276). Final summary 84282. Jupyter 84231 was still open.
- **2026-12-18 12:58 ET (h100).** Allowance: cpu 366,119 of 500,000 used (~133,900 left; 17,893 reserved by running jobs), gpu 11,932 of 36,000 (~24,000 GPU-minutes ≈ 400 GPU-hours left). Rough estimate for the 3-round RL chain: ~50-60k CPU-minutes (CPU jobs bill a whole 24-CPU node) and ~1,000 GPU-minutes.
- **2026-12-18 18:42 ET (h101).** RL dynamic round 1 done; round 2 update 84265 COMPLETED (38 min), its validation running. Round 1: prepare 7 min, generate 21 min, pool 84253 65 min, update 84254 48 min (181 steps); val generate 7 min, rescore 4 min.
  - Groups: 366 with signal, skipped no_large_tests 53, equal_rewards 119. Samples: fails_tests 2231, correct 1198, broken 382, fails_large_input 69; 2889 trained (1848 positive advantage). grad_norm ~0.007-0.009 (0.029 last step), mean ratio drifted to 0.86-0.91 with 12-22% clipped at the end, mean reward 0.34-0.51.
  - Validation, efficient prompt (strong correct / strong wins / median cut): greedy 38/16/9.8 (start dpo-safe-efficient 33/22/24.9), best of 8 54/30/23.3 (start 49/33/40.8). Correctness up 5 on both arms, static wins down.
  - Real wins (scaletest/v1): rl-r1-val greedy 3 (all ≥50%, median 95.5%), best of 8 7 (6 ≥50%, median 74.2%) vs dpo-safe-efficient greedy 7, best of 8 9 (4 ≥50%, median 40.3%). Fewer real wins but larger cuts.
  - Reading: the reward mostly teaches correctness (correct ≥1, the within-group speed spread is usually small). If rounds 2-3 do not raise real wins, try a speed-weighted variant.
- **2026-12-18 · Claude Code (h102).** Built the easier external benchmark at Vedant's request; bundle `transfers/nyu_bench.zip` (not yet submitted). EffiBench-X was rejected: Qwen2.5-Coder-14B-Instruct gets 35.6% pass@1 in C++ there (arXiv 2505.13004, Table 3).
  - Data: MultiPL-E HumanEval-C++ (161) and MBPP-C++ (397), test split, from `nuprl/MultiPL-E` on Hugging Face, stored in `bench_tools/data/` (name, prompt, tests). External data, so the reserved evaluation split stays untouched.
  - `bench_tools/multipl_bench.py` phases prepare / generate (Qwen + LoRA per arm, greedy + 8 samples, T 0.7, top-p 0.95) / drivers (GPT-OSS-120B writes a stress `main(argc, argv)` per problem: SCALE in argv, mt19937_64 seed 12345, about 0.1-0.3 s at SCALE 1, checksum output) / score / summary. Prompts: plain or efficient function-completion wording; the model's own main() is renamed away.
  - Score: dedup answers by text; tests binary = prompt includes + answer + MultiPL-E asserts; driver binary = answer + `static auto* volatile __target_fn = &NAME; #define NAME (*__target_fn)` + driver, so the target is never inlined and `callgrind --toggle-collect=NAME(*` counts only inside it (input building excluded; whole-run count also kept). Large-input oracle per scale (0.25, 1.0) = most common output among passing answers, needing ≥2 distinct answers and a strict majority. `<bits/stdc++.h>` is precompiled once (`OUT/pch`).
  - Summary: per arm and dataset, pass@1, any@8, greedy correct on large inputs; vs the reference arm's (base-plain) greedy answer: median instruction ratio, real wins < 0.98, ≥10%, ≥50% cuts, losses > 1.02, for greedy and best-of-8.
  - `submit_bench.sh [WAIT_JOB=84276]`: drivers now; generate afterany the RL round 3 update (prepare inside the job skips arms whose adapter is missing); score afterok both; summary. Arms: base-plain, base-efficient, dpo-safe-efficient, rl-r1/r2/r3-efficient. Output `$SCRATCH/assembly-aware/bench/multipl-e-v1`.
  - Tested locally: has_close_elements O(n^2) vs sorted answer gave 190.6M vs 1.6M in-function instructions (whole run 193.4M vs 4.4M), wrong answer failed the asserts, oracle formed at both scales; an MBPP answer passed its asserts. Bug found and fixed: renaming main() in one combined binary made the tests fall off a non-void function (UB at -O3, crash/hang), so tests and driver are now separate binaries. Driver generation and Qwen generation were not run here (GPU).
  - Caveat: problems where every passing answer is the same text get no oracle (needs 2 distinct answers) and are left out of the efficiency comparison.
- **2026-12-18 18:54 ET (h103).** `submit_bench.sh` submitted: drivers 84671, generate 84672 (afterany RL round 3 update 84276), score 84673, summary 84674. Output `$SCRATCH/assembly-aware/bench/multipl-e-v1`.
- **2026-12-18 18:56 ET (h104).** Correction: OOD Jupyter on the `interactive` partition is allocated 2 CPUs (job 84664: Total CPUs 2), so it costs about 120 CPU-minutes per hour, not 1,440. The 24-CPU billing applies to the `n2c48m24` batch nodes. Earlier advice that Jupyter costs 1,440 CPU-minutes/hour was wrong.
- **2026-12-19 01:18 ET (h105).** MultiPL-E benchmark results (score 84673 cancelled by Vedant at 557/558: last problem mbpp_57_find_Max_Num had ≥37 distinct answers under serial callgrind; summary 84674 ran on 557). RL round 3 (84276) and all RL rounds finished before generate.
  - pass@1 (greedy passes MultiPL-E asserts) / any of 8 / greedy correct on large inputs: base-plain 395/447/114; base-efficient 375/441/114; dpo-safe-efficient 380/445/112; rl-r1 392/444/114; rl-r2 387/445/115; rl-r3 397/446/117.
  - Greedy executed instructions vs base-plain greedy (n compared / real wins <0.98 / ≥50% cut / losses >1.02; median ratio 1.0 for all): base-efficient 102/31/11/5; dpo-safe 100/32/10/5; rl-r1 101/33/13/6; rl-r2 102/35/13/4; rl-r3 103/34/14/6. Best of 8 vs base-plain greedy (real wins, median cut among them): base-plain 34, 39.9%; base-efficient 53, 42.7%; dpo-safe 53, 42.7%; rl-r1 54, 58.2%; rl-r2 52, 57.1%; rl-r3 52, 53.9%.
  - Reading: the efficient prompt costs 20 pass@1 (395 → 375); RL recovers it (rl-r3 397, ≥ base-plain) while keeping the prompt's efficiency wins (34 vs 31 greedy real wins, 14 vs 11 ≥50%). Efficiency gain of RL over the prompt alone is small and untested for significance. Only ~114 of 557 problems have a large-input oracle (needs ≥2 distinct passing answers agreeing, and a driver that compiles); coverage to be diagnosed.
  - Fix for next run: parallelize within a problem and drop the second (whole-program) callgrind run; request 24 CPUs.
- **2026-12-19 · Claude Code (h106).** Benchmark rescore prepared (`transfers/nyu_bench_rescore.zip`: multipl_bench.py, nyu_bench_cpu.sbatch, submit_bench_rescore.sh); not yet submitted. Changes: single distinct passing answer = its own large-input oracle ("single"; `--majority-only` restores v1); `--scores-name scores-v2`; `--reuse-counts DIR` reuses v1 in-function counts by answer sha; scoring is two-phase (tests and driver runs per problem, then all callgrind counts pooled across problems and answers, binaries kept in `OUT/work/PID` until counted); the whole-program callgrind run is dropped; summary reports coverage (driver present, driver builds, oracle kind) and splits greedy both-pass problems into leaner / slower / same code / measured tie / unmeasured. Requests 24 CPUs, falls back to 16 if sbatch refuses. Tested locally on 2 problems (majority and single oracle paths, count reuse).
  - Like-for-like with CodeNet (wins ÷ all problems): rl-r3 34/557 ≈ 6% greedy, 52/557 ≈ 9% best of 8 vs statement-dpo-efficient 12/100 best of 8 on CodeNet validation. Wins ÷ measured problems: 34/103 ≈ 33%.
- **2026-12-19 01:24 ET (h107).** Benchmark rescore v2 submitted: score 85051, summary 85052 (`$SCRATCH/assembly-aware/bench/multipl-e-v1/scores-v2`, summary `summary-scores-v2.json`, log `logs/bench-cpu-85052.out`).
- **2026-12-19 09:35 ET (h108).** Rescore v2 85051 COMPLETED (20 min), summary 85052. Coverage: 558 problems, drivers present 558, some answer passes tests 466, driver builds for a passing answer only 145, oracle majority 140, single 2, none 416, measured 138. So the bottleneck is driver compilation (~70% fail), not the oracle rule. Greedy split vs base-plain (both pass / leaner / slower / same code / measured tie / unmeasured): base-efficient 356/32/5/6/60/248; dpo-safe 357/33/5/6/57/251; rl-r1 367/33/7/8/54/260; rl-r2 363/35/5/8/55/255; rl-r3 368/34/7/9/54/258. pass@1 (558): base-plain 396, base-efficient 376, dpo-safe 381, rl-r1 393, rl-r2 388, rl-r3 398. Best of 8 real wins / median cut: base-plain 34/39.9%, base-efficient 54/47.1%, dpo-safe 54/46.2%, rl-r1 55/57.8%, rl-r2 53/56.4%, rl-r3 53/54.0%. Next: diagnose driver compile errors from `bench_review.tgz`.
- **2026-12-19 · Claude Code (h109).** Driver build failures diagnosed from Vedant's `bench_a/b.tgz`: 7,864 of ~8,000 driver build errors were "conflicting declaration": GPT-OSS drivers redeclare the target (`std::vector<long> unique(std::vector<long> l);`) and the `#define NAME (*__target_fn)` macro turns that into a clash. Other causes are small (69 syntax like `long long(x)`, 28 undeclared, 25 redefinitions). Fix in `assemble`: drop top-level prototypes of the target from the driver. Local test on 6 problems: all 5 with sound drivers now measure (17-34 distinct correct answers each); HumanEval_24 still has a driver syntax bug. Running all 558 here would take ~7.5 h on 4 cores (6 problems = 5 min), so the rescore goes to NYU: `transfers/nyu_bench_v3.zip` (multipl_bench.py, submit_bench_rescore_v3.sh) → scores-v3, reusing scores-v2 counts, 24 CPUs.
- **2026-12-19 · Claude Code (h110).** Hand review of rl-r3 vs base-plain greedy on MultiPL-E (scores-v2, 41 pairs outside ±2%: 34 wins, 7 losses).
  - Algorithmic wins: next_smallest (std::set → one pass, −98%), fib4 and jacobsthal (O(n) vector → rolling variables, −79%, −42%), split_Arr (two copy loops → std::rotate in place, −75%), remove_vowels and remove_dirty_chars (string rebuild / unordered_set → erase-remove with a bitset or inline test, −58%, −64%), next_power_of_2 (loop → bit smearing, −89%).
  - Allocation wins: right_angle_triangle (heap vector + sort → three swaps, −93%), swap_numbers (push_back → init list, −75%), Extract (reserve, −77%), validate (vector<int>(10) → int[10], −51%).
  - Caveats: next_power_of_2 smears only to >>16, so it is wrong for n > 2^32 (passes tests and driver); division_elements changed behaviour (throws on zero instead of printing and returning 0). Both counted as correct by the benchmark.
  - Losses: check_greater (short-circuit std::all_of → full max scan, +65%), maximum (extra sort, +33%), check_Consecutive (unordered_set → std::set, +46%), find_Max_Num (to_string inside the comparator, +38%), add_dict_to_tuple (extra map copy, +185%), check_monthnumb_number (+25% on a tiny function), remove_duplicates (same algorithm, +5.7%: layout noise, so the 2% threshold can flag same-algorithm pairs).
- **2026-12-19 14:55 ET (h111).** Rescore v3 submitted: score 85392, summary 85393 (`scores-v3`, log `logs/bench-cpu-85393.out`).
- **2026-12-20 12:02 ET (h112).** MultiPL-E rescore v3 (85392/85393) done. Coverage: 466 problems with a passing answer, driver builds 456, oracle majority 428 + single 9, measured 427 (was 138 in v2).
  - pass@1 / any@8 / greedy correct on large (558): base-plain 396/448/356; base-efficient 376/442/349; dpo-safe 381/446/352; rl-r1 393/445/361; rl-r2 388/446/356; rl-r3 398/447/363.
  - Greedy vs base-plain greedy (both pass / leaner / slower / same code / measured tie / unmeasured; ≥50% cuts): base-efficient 356/97/26/6/182/45, 32; dpo-safe 357/96/31/6/180/44, 31; rl-r1 367/95/30/8/180/53, 33; rl-r2 363/99/28/8/179/48, 33; rl-r3 368/101/30/9/179/48, 36. Sign test leaner vs slower: rl-r3 101:30 p≈3e-10; base-efficient 97:26 p≈1e-10.
  - Best of 8 real wins vs base-plain greedy (median cut): base-plain 106 (35.8%), base-efficient 165 (41.5%), dpo-safe 164 (42.7%), rl-r1 171 (40.9%), rl-r2 161 (41.0%), rl-r3 158 (41.6%).
  - Reading: RL round 3 = base-level accuracy (398 vs 396) plus leaner greedy code on 101 problems vs slower on 30 (27% vs 8% of both-correct problems). Efficiency is the same as the efficient prompt alone (97:26) but without its 20-problem accuracy loss. Per all problems: greedy 101/558 ≈ 18%, best of 8 158/558 ≈ 28% (CodeNet best-of-8 best was 12/100).
- **2026-12-20 (h113).** MultiPL-E v3 greedy median cut among real wins vs base-plain: base-efficient 37.5%, dpo-safe 37.4%, rl-r1 35.9%, rl-r2 35.6%, rl-r3 35.9%. RL did not deepen cuts; slightly shallower than the prompt alone. Report is final (Vedant is not updating it); these results are for Vedant only.
- **2026-12-20 (h114).** Next-step card posted (speed-weighted RL / stop and back up / both, backup first: recommended). Prepared `backup_results.sh`: lists adapters + metadata, run summaries, scores, answers, scale-test JSON (no inputs) and the MultiPL-E benchmark, prints the total size and home quota, asks before writing `~/backup-assembly-aware-DATE.tgz`. Not yet run.
- **2026-12-20 (h115).** Vedant chose "Both, backup first". `transfers/nyu_backup.zip` (backup_results.sh) sent; not yet run. Built speed-weighted RL (`transfers/nyu_rl_speed.zip`: bestof_tools/grpo_step.py, submit_rl_speed.sh); not yet submitted.
  - `grpo_step.py --reward speed`: anchored on the seed, not the group, so an all-correct group still has signal when speeds differ. broken -1, fails any test 0, correct and slower (r > 1.02) 0.25, same (0.98-1.02) 0.5, leaner 1 + min(1, log2(1/r)) (2% cut ≈ 1.03, ≥50% cut = 2). RLOO advantages, equal-reward groups skipped. Tested on a synthetic group.
  - `submit_rl_speed.sh [ROUNDS=2]`: start `rl-dynamic/round3/training/adapter`, out `$exp/rl-speed`, draw offset 24 + 8(r-1), pools `scaletest/train-v1/rl-speed-roundN`, validation `roundN/rs-rN-val` + rescore, CodeNet summary vs dpo-safe-efficient and rl-dynamic rounds 1-3. Then MultiPL-E arms rl-s1/s2-efficient added to multipl-e-v1 (generate after the last update), scores-v4 reusing scores-v3 counts, summary-scores-v4.
- **2026-12-20 12:50 ET (h116).** `submit_rl_speed.sh` submitted (2 rounds). Round 1: prepare 85788, generate 85789, score 85790, summary 85791, pool 85792, update 85793; val prepare 85794, generate 85795, score 85796, summary 85797, rescore 85798. Round 2: 85799-85809 (update 85804). CodeNet summary 85810. MultiPL-E: generate 85811, score (scores-v4) 85812, summary 85813. Backup run not yet reported.
- **2026-12-20 23:21 ET (h117).** rl-speed done. Update groups with signal: round 1 192 (1,536 samples), round 2 185 (1,474) vs 366 for rl-dynamic round 1.
  - MultiPL-E scores-v4 (measured 426; oracle majority 426, single 10). pass@1: rl-s1 400, rl-s2 393 (rl-r3 398, base-plain 396). Greedy vs base-plain (both pass / leaner / slower / tie / unmeasured; ≥50%): rl-s1 369/98/27/189/51, 35; rl-s2 368/99/21/200/46, 35; rl-r3 368/101/30/179/48, 36. Best of 8 real wins: rl-s1 159 (41.0%), rl-s2 162 (41.7%), rl-r3 158 (41.6%). Earlier arms unchanged from v3 within ±1.
  - CodeNet validation (scaletest/v1, surviving best-of-8 problems): dpo-safe-efficient 20, rl-r1 16, rl-r2 11, rs-r1 11, rs-r2 12 (rl-r3-val listed "not rescored").
  - Reading: the speed reward cut slower greedy answers (30 → 21, about a third fewer) but did not add leaner ones or deepen cuts. No real efficiency gain over rl-dynamic round 3.
  - backup_results.sh: summaries/scores now found up to depth 6 (RL round folders) and rl-speed pools included; nyu_backup.zip rebuilt.
- **2026-12-20 (h118).** Added `multipl_bench.py headroom --scores-name scores-v4`: best known = leanest large-correct answer from any arm (all greedy + samples); per arm, on problems where it beats base-plain greedy by ≥2%: how often its greedy reaches it (within 2%), how often it ties base-plain although a leaner answer exists, and the median/mean share of the best cut it captures. Reads JSON only (login node, minutes). Bundle `transfers/nyu_headroom.zip`. Not yet run. Stronger-model arm (GPT-OSS-120B) offered, not built.
- **2026-12-20 (h119).** Vedant wants a stronger-model ceiling on all 558 MultiPL-E problems (no human C++ solutions exist for MultiPL-E). Added `multipl_bench.py teacher` (arms with adapter `gptoss`: GPT-OSS-120B, reasoning high, 16,384-token budget, same efficient prompt, greedy + 8 samples at T 0.7/top-p 0.95, final channel only, saved every 50 problems so it resumes), `nyu_bench_gpu.sbatch teacher OUT NAME:gptoss:efficient` (--batch 256), and `submit_bench_teacher.sh` (teacher 10 h → scores-v5 reusing v4 counts → summary + headroom on scores-v5). Bundle `transfers/nyu_bench_teacher.zip`. Not yet submitted. Not run here (no GPU).
- **2026-12-20 23:58 ET (h120).** `submit_bench_teacher.sh` submitted: teacher 86218, score (scores-v5) 86219, summary 86220, headroom 86221. Backup run status not reported.
- **2026-12-21 00:18 ET (h121).** Teacher 86218 FAILED after 3.6 min: vLLM "No available memory for the cache blocks" (max_num_seqs 256 left no KV-cache room on 2×A100 for GPT-OSS-120B). 86219 cancelled by dependency; 86220/86221 ran on nothing. Fix: `--batch 64` (the setting the drivers phase used successfully). Resubmit with `submit_bench_teacher.sh` (config already has the gptoss arm; prepare is idempotent).
- **2026-12-21 00:18 ET (h122).** Resubmitted with --batch 64 (edited on NYU with sed): teacher 86225, score 86226, summary 86227, headroom 86228. Vedant prefers a sed/terminal edit command over a new zip for small changes.
- **2026-12-21 12:53 ET (h123).** Teacher 86225 generated all 558 GPT-OSS problems (~8.9 h, chunks 2,100-4,050 s each); the dependent jobs were reported cancelled (likely the job hit its time limit while exiting). Gave Vedant manual commands to submit score scores-v5 (reuse v4 counts) + summary + headroom.
  - Correction: the jobs were not cancelled (Vedant only suspected it); told him not to run the manual resubmit. Score 86226 should run on its own.
- **2026-12-21 12:53 ET (h124).** GPT-OSS ceiling done: teacher 86225 (8 h 59 m), score 86226 (scores-v5, 1 h 2 m), summary 86227, headroom 86228. Coverage: passing answer 481, oracle majority 445 + single 7, measured 440.
  - gptoss120b-efficient: pass@1 336/558 (lowest; any@8 455, highest), large-correct 309. Greedy vs base-plain: both pass 295 = leaner 160 / slower 59 / tie 39 / unmeasured 37; median ratio 0.725; ≥50% cut 91. Best of 8 real wins 229, median cut 64.7%. Qwen arms unchanged from v4 (±1).
  - Headroom (best known = leanest large-correct answer from any arm incl. GPT-OSS): base-plain greedy measured on 347; a ≥2%-leaner correct answer exists on 247 (71%), median best-known cut 63.6%, ≥50% on 145. Qwen arms (improvable & measured ~221-231): reach best 17-22, tie with base-plain although improvable 108-114, mean share of the best cut 26.6-29.3% (median 0). GPT-OSS: 191 improvable measured, reaches best 54, ties 11, share median 94.2%, mean 71.5%.
  - Reading: current reductions are far from the ceiling. On about half the improvable problems every Qwen variant writes base-level code; all RL variants capture the same ~28% of the available cut. GPT-OSS's low pass@1 not yet diagnosed (likely truncation at 16k tokens or no final code block).
- **2026-12-21 (h125).** Built GPT-OSS → Qwen distillation (`transfers/nyu_distill.zip`: distill_tools/distill.py, nyu_distill_teacher.sbatch, nyu_distill_train.sbatch, submit_distill.sh). Not yet submitted.
  - `distill.py setup`: copies prepared.json, plan.json, seeds/ from `rl-speed/round2/train-bestof` (efficient prompt, training split, draw offset 32) into `$exp/distill/teacher-bestof` and writes run_meta.json, so the frozen bestof score/summary and scaletest pool run unchanged (score env = that run's BESTOF_* with ADAPTER rl-speed round 1).
  - `teacher`: GPT-OSS-120B, reasoning medium, 12,288-token budget, greedy + 8 samples (T 0.7 / top-p 0.95, bestof sample seeds), final channel only, written with bestof.write_candidate; resumable per problem; 2 GPUs, 12 h limit, max_num_seqs 64.
  - `train`: per training problem, the leanest teacher program from the pool (greedy/sample only, not humans) that passes all tests and has instruction ratio < 0.98 vs the seed at full scale; target = the code in one cpp block; token cap 4,096; fresh rank-8 LoRA via sft_warmup.train (2e-5, 3 epochs, assistant-only); needs ≥20 records.
  - `submit_distill.sh`: setup → teacher → score (array 0-29) → summary → pool (train-v1, "distill") → train → CodeNet validation (efficient prompt) + rescore + summary vs dpo-safe-efficient and rs-r1/r2 → MultiPL-E arm distill-efficient, scores-v6 (reuse v5), summary, headroom.
  - Tested here: setup on a synthetic source and selection on a synthetic pool (teacher program chosen, human program ignored). Teacher and training not run here (no GPU).
- **2026-12-21 13:31 ET (h126).** Allowance: cpu 412,751 of 500,000 (~87k left), gpu 13,660 of 36,000 (~22k left). Distill run estimated at ~20-25k CPU-minutes and ≤1,800 GPU-minutes; OK to submit.
- **2026-12-21 13:32 ET (h127).** `submit_distill.sh` submitted (538 training problems set up): teacher 86486, score 86487, summary 86488, pool 86489, train 86490; val prepare 86491, generate 86492, score 86493, summary 86494, rescore 86495, CodeNet summary 86496; MultiPL-E generate 86497, score (scores-v6) 86498, summary 86499, headroom 86500.
- **2026-12-21 22:51 ET (h128).** NYU notice: course-based cluster access ends **12/23/2026**; download data by 12/22 (course data deleted soon after). The first interactive backup (HOME=$SCRATCH bash backup_results.sh) stopped before finishing. Gave Vedant an sbatch --wrap job (n2c48m24, 2 CPUs, 3 h) that runs the backup non-interactively and splits it into 1000M parts (`$SCRATCH/backup-part-*`) to download via OOD; join on the Mac with cat. A second small backup of the distill results (adapter, selection, distill-val JSON, scores-v6 summary/headroom, scaletest summary) to follow once those jobs finish.
- **2026-12-21 22:54 ET (h129).** Distill: teacher 86486 COMPLETED (5 h 46 m), score 86487 + summary 86488 done, pool 86489 done (33 m). Train 86490 FAILED in 21 s: KeyError 'text' (scaletest pool pops the program text before saving). Fix: `select` reads the text back from the teacher run's greedy/sample folder named in "from" (sha still checked). Downstream jobs 86491-86500 cancelled by dependency. `submit_distill_resume.sh` resubmits train and all tests. Bundle `transfers/nyu_distill_fix.zip`.
- **2026-12-21 22:56 ET (h130).** Distill resumed: train 87075; val prepare 87076, generate 87077, score 87078, summary 87079, rescore 87080, CodeNet summary 87081; MultiPL-E generate 87082, score 87083, summary 87084, headroom 87085.
- **2026-12-22 11:36 ET (h131).** Distill results. Train 87075 (16 m): selected 303 of 538 training problems (235 had no lean correct teacher answer), median selected instruction ratio 0.417.
  - MultiPL-E scores-v6, distill-efficient: pass@1 382/558 (base-plain 396, rl-r3 398), any@8 449, large-correct 342. Greedy vs base-plain: both pass 352 = leaner 123 / slower 20 / tie 161 / unmeasured 48; ≥50% cut 52 (rl-r3 36). Sign test 123:20 p≈1e-19. Best of 8 real wins 193 (rl-r3 158, gpt-oss 229), median cut 42.3%.
  - Headroom v6 (250 improvable of 346): distill reaches best 35 (Qwen RL/DPO 17-22), ties base-plain although improvable 83 (others 111-117), share of best cut median 25.1% / mean 39.6% (others median 0 / mean 26-29%); GPT-OSS 93.5% / 70.7%.
  - CodeNet validation (scaletest/v1): distill-val 66 tested strong-win candidates, 46 survive; best-of-8 problems surviving 17 (dpo-safe-efficient 20, rs-r1 11, rs-r2 12).
  - Reading: distillation is the first change that moves efficiency beyond the efficient prompt (≈+40% relative share of the best cut, +22 leaner, −10 slower, +16 ≥50% cuts vs rl-r3) at a cost of 16 pass@1 vs rl-r3. RL never moved these numbers.
  - Backup job 87072: tar finished (`$SCRATCH/backup-assembly-aware-20261222.tgz`, 2.9 G, 352 items, 4.7 G raw) but split failed because the old partial 20261221 file also matched the glob. Split by explicit name.
- **2026-12-22 (h132).** Backups downloaded to the Mac: main (12 × 250 MB parts, joined and gzip-checked OK), backup-extra OK, distill parts ad/ae still pending. Style-transfer analysis (`bench_tools/style_transfer.py`, on analysis.tgz: 303 CodeNet training targets + MultiPL-E greedy answers + scores-v6; regex heuristics).
  - Feature rates (% of passing greedy programs), base-plain → rl-r3 → distill (GPT-OSS; CodeNet targets): reserve 2.3 → 6.8 → 12.8 (15.2; 15.8); to_string/stringstream 6.6 → 5.8 → 1.6 (0; 1.7); set/map 10.9 → 9.5 → 6.8 (8.0; 4.0); early exit in loop 2.8 → 2.8 → 6.3 (11.6; 20.5); static_cast 5.1 → 6.5 → 13.9 (50.3; 0.7). Not transferred: C arrays (targets 32.7%, distill 0.8%), scanf/printf (I/O, n/a for functions).
  - Leaner answers vs base-plain, share with no construct change ("same constructs"): rl-r3 45%, distill 32%, GPT-OSS 39%. Distill more often: fewer loops 19% (rl-r3 15%), added bit ops 15% (9%), dropped to_string 11% (6%), dropped set/map 9% (5%).
  - Code similarity to GPT-OSS's greedy answer (difflib, median): base 0.238, rl-r3 0.285, distill 0.295, so distill does not copy the teacher's code; only 19 of 95 distill wins land within 5% of GPT-OSS's count.
  - Reading: the techniques transferred across datasets (drop string/containers, reserve, early exit, fewer loops), not the CodeNet surface style (C arrays, fast I/O) or the teacher's text.
- **2026-12-22 13:38 ET (h133).** All backups are on Vedant's Mac in efficient_ai_project: backup-assembly-aware.tgz (3.01 GB, gzip OK), backup-distill.tgz (1,287,896,151 bytes = all 5 parts), backup-extra.tgz (OK), analysis.tgz. NYU course access ends 12/23; nothing further is planned on the cluster.
