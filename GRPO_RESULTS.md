# GRPO experiment results

## Statement-only assembly preference training

CPU job 55795 screened all 538 training groups from assembly GRPO job
53453 and found 71 verified pairs. Both programs in a pair passed every
original example, cleared the 1.025× human-relative runtime gate after
cleanup, and had different weighted instruction counts. GPU job 55796
trained an adapter from the original 14B on all 71 pairs for two DPO
epochs with beta 0.1. It completed 36 optimizer updates. Mean training
loss was 0.6937.

| Method | Passed every original example | Compile errors |
| --- | ---: | ---: |
| Original 14B | 40/100 | 8 |
| Assembly GRPO | 42/100 | 5 |
| Assembly preference DPO | 41/100 | 9 |

After newline cleanup, DPO averaged **0.00%** weighted-count reduction
versus the original over 38 shared passes. It used **18.21% more**
weighted instructions on average versus assembly GRPO on their 39
shared passes. The runtime comparison against the original was
inconclusive on 36 of 38 problems, with one faster and one slower.
All 39 timings versus assembly GRPO were inconclusive. The DPO outputs
cleared the human-relative runtime gate on 38 of 41 passing problems,
with two inconclusive and one rejected.

This configuration showed no validation assembly benefit from DPO on
the mined pairs. The result applies to the 71-pair, two-epoch experiment.
It does not establish how a larger or different preference dataset
would perform. The evaluation used statement-only prompts and the
validation split.

NYU report:
`/scratch/vad6929/assembly-aware/grpo/assembly-preferences/pairs-55795/summary.json`.

## Reference-assisted compile repair

Job 55018 reused the first-attempt compile failures from job 54653.
Both arms gave the original frozen 14B the failed program and compiler
diagnostic. One arm also showed the audited human solution and assembly
statistics. Each arm generated one retry per selected problem.

| Subset | Compiler error alone | Compiler error + human reference |
| --- | ---: | ---: |
| Training compile failures repaired | 1/3 | 1/3 |
| Validation compile failures repaired | 3/8 | 5/8 |

The reference-assisted validation arm produced one exact copy after
normalization and one lower-count rewrite that cleared the runtime gate.
The training subset produced one eligible non-copy supervised target.
That target cleared the runtime gate and did not beat the human weighted
instruction count. No validation revision was exported for training.
These small cohorts measure repair with assistance. The job did not
update weights or evaluate generation from the problem statement alone.

### Source-specific hint and short plan

Job 55146 repeated the same 11 compile failures with frozen 14B and a
1,536-token retry budget. The guided arm added a source-specific hint
and a short planning prompt to the reference-assisted control.

| Validation outcome | Reference | Reference + hint and plan |
| --- | ---: | ---: |
| Passed all original examples | 5/8 | 5/8 |
| Compile errors | 3 | 1 |
| Failed an original example after compiling | 0 | 2 |
| Exact copies after cleanup | 1 | 0 |
| Lower count and runtime gate cleared | 1 | 2 |
| Median weighted count reduction among those wins | 2.33% | 1.85% |
| Generated tokens, including first attempts | 6,941 | 8,154 |

The guided arm used 17.48% more generated tokens on validation and
produced one additional verified assembly win. On the three training
cases, the reference arm produced one eligible correctness target and
the guided arm produced none. Neither arm produced a lower-count
training target. This small pilot tests the hint and the plan together.
The observed validation difference supports collecting more paired
examples if we pursue this approach. It does not establish a gain from
either component alone or a benefit for fine-tuned generation.

None of the 16 compile-failing outputs across first attempts and retries
reached the 1,536-token cap. The longest used 832 tokens. Recompilation
confirmed that the reference retry for p03517 reproduced the failed
source byte for byte. The p00807, p00968 and p03452 retries changed the
source while retaining the relevant compiler errors. On p00968, the
saved diagnostic tail contained C++ overload notes and omitted the
actual missing comparison operators on `Item`. The revised diagnostic
formatter prioritizes compiler errors and their source context.

### Minimal compiler repair

Job 55213 gave the frozen 14B the recovered root diagnostics and asked
for the smallest compile repair on four recurring failures. The model
changed all four sources. Two revisions compiled but failed the original
examples (p00807 and p03452), and two still failed compilation (p00968 and
p03517). None passed the original examples, so there was no verified
instruction-count result. The earlier guided retry passed p00968 on this
same four-problem subset. These cases were selected for recurring
compilation failures and do not estimate repair rates over the full split.

## 14B compiler feedback and revision GRPO

Training and generation job 54653 completed 64 optimizer updates on
256 sampled revisions. The adapter changed and peak allocated GPU memory
was 32.08 GiB. Of the 256 revisions, 148 passed and qualified for a positive
reward, two passed but missed the runtime gate, 90 failed an original
example, eight failed to compile, four had runtime errors, and four timed
out. At least one revision qualified for reward on 38 of 64 problems.
Rewards differed within 31 of 64 four-revision groups.

CPU evaluation job 54654 compared the same 100 validation problems.
All revision conditions started from the same frozen original 14B answer
and had one revision opportunity. Token totals cover all 100 problems and
include both attempts where applicable.

| Condition | Passed every original example | Compile errors | Invalid output | Total generated tokens |
| --- | ---: | ---: | ---: | ---: |
| Original 14B first attempt | 40/100 | 8 | 0 | 28,968 |
| Retry without evaluator feedback | 38/100 | 8 | 0 | 57,181 |
| Compiler feedback | 44/100 | 6 | 1 | 61,154 |
| Compiler feedback + revision GRPO | 43/100 | 6 | 1 | 61,134 |

Compiler feedback retained all 38 retry passes and gained six. Its
cleanup-adjusted mean weighted-count reduction versus retry was 0.32% on
the paired comparison. Adding GRPO retained 43 of the 44 feedback-only
passes and gained none. Its cleanup-adjusted weighted count was **2.59%
higher** on average versus feedback alone. Of the 43 paired runtime
comparisons, 42 were inconclusive and one favored feedback alone. The two
feedback conditions spent nearly the same generation budget. Feedback
alone used 2.11× the one-shot output tokens.

The evidence favors compiler feedback alone for this one-revision
configuration. The 64-update revision adapter provided no measured
benefit over the frozen model given the same feedback. This single pilot
used the validation split. Some original examples were exposed as failure
feedback, so pass rates measure success on the supplied examples. The
frozen one-shot held-out results below are a separate experiment.

NYU report:
`/scratch/vad6929/assembly-aware/grpo/feedback/qwen14b-54653/evaluation-54654/summary.json`.

### Revision reward diagnostic

Of 64 training groups, 31 had distinct scalar rewards, 15 contained two
reward-eligible revisions with different assembly counts, and two mixed
reward-eligible and ineligible revisions. Across 52 eligible revision
pairs with different counts, the median scalar reward gap due to the
assembly term was 0.00806. The token penalty reversed or tied none of
those rankings. This replay checks ranking changes on the sampled pairs.
It leaves open whether the penalty affected later generations. GRPO
normalizes rewards within groups, so the absolute gap alone does not
measure the update strength. The scarcity of diverse passing groups is
the more direct constraint on assembly supervision in this run.

### Selective feedback replay

On the same 100 validation problems, a correctness check kept the 40
passing first answers and consulted a saved revision only for the 60
failed first answers. The replay charged generation tokens for the first
answer and for a revision when used.

| Method | Always revise passes | Selective passes | Failures rescued | Always revise tokens | Selective tokens | Tokens saved |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Plain retry | 38/100 | 41/100 | 1 | 57,181 | 49,012 | 14.29% |
| Compiler feedback | 44/100 | 47/100 | 7 | 61,154 | 52,614 | 13.96% |
| Compiler feedback + GRPO | 43/100 | 46/100 | 6 | 61,134 | 52,570 | 14.01% |

All three strategies preserved the same first-attempt passes on p03075,
p03733 and p03995 by skipping revision. Selective compiler feedback
achieved the highest pass count in this replay. It saved 8,540 generated
tokens versus always using feedback and used 1.82× the original one-shot
generation tokens. The replay measures selection and generation cost on
saved validation outputs. A first answer that passed the supplied examples
was kept regardless of whether its revision used fewer instructions. The
analysis measures no new runtime or instruction-count gain.

NYU replay:
`/scratch/vad6929/assembly-aware/grpo/feedback/qwen14b-54653/selective-feedback-replay.json`.

## 14B one-shot held-out evaluation

Jobs 53452 and 53453 trained independent LoRA adapters from the original
Qwen2.5-Coder-14B-Instruct for 538 updates each. Both used the same original
examples, 1.025× human-runtime gate, generation-token penalty, and KL
coefficient of 0.02. The assembly arm also used a graded reward for lower
cleanup-adjusted weighted instruction counts. Jobs 54338 and 54339 generated
and evaluated one answer per model on the 100 reserved problems.

| Model | Passed all original examples | Compile errors |
| --- | ---: | ---: |
| Original 14B | 35/100 | 7 |
| GRPO control | 35/100 | 4 |
| Assembly-reward GRPO | 39/100 | 4 |

The assembly arm retained 34 original-model passes, gained five and lost
one. Its average weighted count reduction versus the original was 20.93%
on 34 shared passes before cleanup and 12.86% on the cleanup comparison.
The control averaged 9.15% fewer weighted instructions than the original
after cleanup. On the 29 problems all three passed before and after
cleanup, the assembly arm averaged 11.47% fewer weighted instructions
than the original and 1.07% fewer than the control. Against the control it
had seven lower counts, fourteen ties and eight higher counts, with a median
reduction of zero. Across the assembly and control pair's own passing
cohort, the assembly arm averaged 2.06% more instructions after cleanup.
The assembly reward's incremental count advantage varies by cohort.

All 34 paired timings against the original model were inconclusive on the
original examples. Against the audited human references, 28 of the 39
assembly outputs cleared the 1.025× gate and 11 were inconclusive. These
measurements leave the runtime effect unresolved.

### Source review of the six changed pass outcomes

The review used the saved 54338 bundle and verified the source checksums.
The counterexamples below follow from source inspection. The official
results use the provided original examples.

| Problem | Outcome | Source finding |
| --- | --- | --- |
| p00353 | Both adapters gained a pass | The original output was −500 when the shopper could already afford the book. Both adapters returned zero. |
| p01202 | Both adapters gained a sample pass | The assembly code's second panel state stays blank. It accepts `LUR`, whose first and third positions require the same foot even though L and R require different feet. |
| p01646 | Both adapters lost a pass | Both compared ordinary English strings. The task asks whether some letter order fits the dictionary. |
| p03141 | Assembly-only sample pass | The assembly code accumulates each player's points but still sorts by A−B. With dishes (2, 1) and (10, 10), it returns −8 where optimal play gives 9. Sorting by A+B follows the game's objective. |
| p03503 | Assembly-only gain | The original lacked the header declaring `INT_MIN`. The assembly code correctly counts overlapping periods and then looks up each shop's profit. The control can index outside its profit table. |
| p03829 | Both adapters gained a sample pass | Both use the per-gap minimum of walking and teleporting. The assembly code multiplies two `int` values before accumulation and can overflow on valid inputs. |

The net difference of four original-example passes reflects several kinds
of code changes. The source review establishes a compile-and-logic fix on
p03503 and identifies sample-only gains. It cannot establish a general
correctness benefit or attribute the observed gains to the assembly term.

## Full training with all original examples — job 48213

Recorded 2026-12-01 from user-pasted NYU output. Job completed in 7h06m52s,
exit 0. All 538 eligible training problems were covered: 538 optimizer updates,
2,152 scored candidates, no missing training IDs, adapter changed, no completion
warning. Each reward required passing all certified original examples.

Validation uses the same 100 held-out validation problems for every checkpoint.
The final evaluation split remains unused.

| Model | Pass all originals /100 | Matched passing problems | Mean count reduction vs base | Median count reduction vs base |
|---|---:|---:|---:|---:|
| Base 1.5B | 10 | — | — | — |
| Step 200 | 10 | 9 | 4.78% | 0.00% |
| Step 400 | 9 | 8 | 16.92% | 7.45% |
| Final, step 538 | 9 | 8 | 33.55% | 35.62% |

Count reductions apply **only to problems both the base and that checkpoint
pass on every original example**. They are not savings across all 100 problems.
The final median means the middle reduction among those eight paired problems
is 35.62%; it does not describe a typical arbitrary generated solution.
The subsequently uploaded source-review bundle confirms all eight matched
pairs have lower counts (none unchanged or higher). All eight remove `endl`;
seven retain the same computational algorithm. One also removes a redundant
palindrome check. See [the actual source review](GRPO_FULL538_CODE_REVIEW.md).
The subsequent NYU compiler ablation reproduces the trained count by removing
`endl` from the base code on **seven of eight** problems. On p02836 the cleaned
base costs 292 and trained costs 278: 14 additional weighted instructions saved,
or 4.79%. Mean residual reduction versus the cleaned base is **0.60%** across
eight pairs; median **0%**. Every ablation variant passed the verified original
examples. Results are user-pasted NYU output; official model outputs and pass
counts remain unchanged. This comparison does not imply byte-identical output
or runtime improvements.

Thus the original 33.55% mean reduction versus raw base output remains the
recorded metric, but almost all observed savings are reproduced by a simple
output cleanup. It should not be presented as broad algorithmic improvement
or as a benefit beyond that deterministic baseline. The one additional source
simplification is p02836's redundant palindrome-check removal.

Step 200 gains p03060 and loses p03086, preserving the total pass count while
changing which problems pass. Step 400 and final both gain p03060 and lose
p00001 and p03543. Their matched cohort is the same eight problems. Final
compilation errors decrease from 32 to 27, but additional compilable solutions
do not translate into a higher total pass count.

This is a conditional static-efficiency signal dominated in source-change
pattern by output cleanup, with a correctness tradeoff. It is not an overall
improvement or a runtime speedup claim. The review identifies a wrong-output
index regression and a missing-header compilation regression; no repaired
results replace the official model outputs.
Do not substitute the historical 14B evaluation, with different tests and
cohorts, for a controlled comparison.

Remote artifacts:
`/scratch/vad6929/assembly-aware/grpo/runs/full538-48213-r0/validation_checkpoints/checkpoint_summary.json`.
Full raw artifacts remain remote; the local record is transcribed from console
output, not independently reproduced.

## Historical pilots and protocol correction

**Correctness protocol correction:** historical pilot runs below checked only the first
original example, despite supplying the full statement to the model. Future
training now requires an audited suite of all recoverable original examples.
See [the corrected protocol](README_GRPO_ORIGINAL_EXAMPLES.md). NYU job 47449
completed the CPU audit: 738 reference suites ready, 9 needing review, and 538
eligible training problems. Rechecking all original validation examples gave
base 10/100 and the legacy trained model 9/100 passes (user-pasted results).
The [full 538-problem training experiment](README_GRPO_FULL_TRAINING.md) has
now completed as job 48213; its all-example results are reported above.
Historical numerical results have not been relabelled as all-example results.

Updated 2026-11-29. Full validation of the 64-step checkpoint gave 17/100
original-sample passes for the base model and 15/100 for the trained model.
Mean instruction reduction was 5.19% on the 15 matched passing problems;
the median was 0%. This is a mixed result, not an overall improvement: fewer
samples passed after training. Earlier 20-problem pilot results are retained
below and are not substituted for the larger comparison.

Machine-readable records: [GRPO_RUN_LOG.json](GRPO_RUN_LOG.json).
Results were transcribed from NYU console outputs shared in the project chat.
Full raw artifacts remain at the recorded HPC paths; they have not been
downloaded or independently reanalysed in this Git checkout.

## Shared settings

| Setting | Value |
|---|---|
| Starting model | Qwen/Qwen2.5-Coder-1.5B-Instruct |
| Revision | `2e1fd397ee46e1388853d2af2c993145b0f1098a` |
| Precision | BF16 |
| Splits | 547 training / 100 validation / 100 final evaluation |
| Eligible human-relative training | 544; exclude p02431, p02437, p02802 because their audited references failed |
| Pilot cohorts | 16 training problems; fixed 20-problem validation subset; seed 42 |
| Compiler | Red Hat GCC 11.5.0, target `x86_64-redhat-linux` |
| Flags | `-std=c++17 -O3 -fno-asynchronous-unwind-tables` |
| Weights | default 1, multiply 3, divide 10 |
| LoRA | rank 8, alpha 16, zero dropout; attention and MLP projections |
| Training | learning rate 1e-5, constant schedule, batch 1, accumulation 4 |
| Rollouts | 4 candidates per prompt; temperature 0.8, top-p 0.95; up to 4096 new tokens |
| Validation | One greedy solution per problem, same 4096-token cap |
| Algorithm | TRL GRPOTrainer, DAPO loss reduction, group reward scaling |
| KL | beta 0.02 against the frozen starting policy |
| Explicit token penalty | None; token use is logged |

Each pilot starts from the original model with a fresh adapter, not from the
smoke adapter. The 64-step run changes duration and checkpoint interval while
retaining the other settings and cohort definitions.

```text
Reward = -1 for compilation failure, invalid output, wrong sample, crash or timeout
Reward =  0 for a sample-passing run measured above the dataset time limit
Reward =  1 + 0.5 * tanh(log(I_human / I_candidate)) for an eligible sample pass
```

Runtime is constrained by the dataset's stated limit. This does not require
speedup or prove human-relative runtime nonregression. Human references were
selected for weighted count, not fastest runtime. Infrastructure faults abort
training. KL belongs to the trainer loss, not a second scalar-reward penalty.

## Completed runs

| Run | Job | Result |
|---|---|---|
| 64-candidate diagnostic | 43361 generation; 43452 evaluation | 17/64 sample passes; 8/16 problems had a pass; 8/16 groups had differing diagnostic scores |
| Separate environment | 43469 | Dependency checks, imports and tiny CPU LoRA backward passed |
| One-step GPU smoke | 43475 | Adapter parameters changed; peak allocated GPU memory 4.06 GiB |
| 16-step pilot | 43498 | 5/20 base passes, 4/20 trained passes; zero instruction reduction on 4 matched passing problems |
| 64-step pilot | 43513 | 5/20 base passes, 5/20 trained passes; mean reduction 12.82%, median 0% on 5 matched passing problems |
| Full validation of 64-step adapter | 47157 | 17/100 base passes, 15/100 trained passes; mean reduction 5.19%, median 0% on 15 matched passing problems; no new training |

The smoke training loop took 37.95 seconds, excluding other job startup and
teardown costs. Job 43474 was held after environment retrieval failed and
cancelled before resubmission. Successful submission clears `SBATCH_EXPORT`,
`SBATCH_GET_USER_ENV`, `SLURM_GET_USER_ENV`, and sets `SLURM_EXPORT_ENV=ALL`
with `sbatch --export=ALL`, following the working LIBERO submission pattern.
The projects retain separate environments and overlays.

## Sixteen step pilot

Validation passes changed from 5/20 to 4/20. The four shared passing problems
had unchanged weighted counts. Total generated validation tokens changed from
6,846 to 6,753, despite no explicit token penalty.

The lost sample pass was p03932. Generated tokens remained 437, but the trained
program changed which grid rows it summed and printed 17 instead of 21. The
original passed this sample; general correctness was not established.

Training produced 64 candidates: 24 sample passes, 18 compilation errors,
19 sample failures and 3 runtime errors. Seven groups had no passes and
identical rewards; five mixed passing/failing candidates; four had all candidates
pass, with reward ranges of approximately 0.04 to 0.21. Nine groups therefore
had task-reward variation. Seven had zero relative task advantage; KL is separate.

Passing rewards ranged from 0.5031 to 0.7298 (median 0.5588). Candidate/human
instruction ratios ranged from 1.83 to 17.92 (median 4.0). Logged KL ranged from
0 to 0.000308 (median 0.000183). These observations do not identify a single
cause of the unchanged efficiency results or lost sample pass.

## Sixty four step pilot

| Problem | Base count | Trained count | Reduction |
|---|---:|---:|---:|
| p02256 | 91 | 65 | 28.57% |
| p02258 | 183 | 118 | 35.52% |
| p03501 | 56 | 56 | 0.00% |
| p03631 | 75 | 75 | 0.00% |
| p03932 | 446 | 446 | 0.00% |

Two of five matched passing problems improved, three were unchanged and none
had a higher weighted count. Both models passed the same five of 20 samples.
The mean per-problem reduction was 12.8181%; the median was 0%. The median is
zero because three problems had no reduction. This is not an average over all
20 problems and does not imply a 12.82% runtime or inference-cost reduction.

The run completed 64 optimizer steps and reported changed adapter parameters.
Runtime results, token totals and code-level explanations of the two gains
are still pending in this record. Two single-seed runs do not establish
duration as the sole cause of their different outcomes.

## Full validation of the sixty four step checkpoint

Job 47157 completed all 200 attempts: one base and one trained generation on
each of the 100 validation problems. It reused the fixed 64-step adapter and
did not perform further training or use the final evaluation split.

| Metric | Base | Trained |
|---|---:|---:|
| Original-sample passes | 17/100 | 15/100 |
| Compilation errors | 32 | 30 |
| Sample failures | 45 | 48 |
| Timeouts | 2 | 3 |
| Runtime errors | 4 | 4 |
| Generated tokens | 34,775 | 34,801 |

The shared passing cohort contains 15 problems: every trained sample pass was
also a base pass, implying two lost passes and no new passes. The two lost
cases were p03054 (wrong output) and p03086 (compilation error). On those 15
matched passes, mean per-problem weighted-count reduction was 5.1925%, median
0%. This conditional efficiency statistic excludes the lost passes and cannot
be presented as an overall gain across 100 problems. Four had fewer weighted
instructions, eleven were unchanged, and none had a higher weighted count.
Generated tokens increased by 26; this run does not demonstrate token savings.

These results support investigating instruction-count improvements, but do not
show preserved validation correctness or a broad improvement. They also do not
identify why the two sample passes were lost. The untrained baseline for this
controlled comparison is 17/100; do not silently substitute the separate
handoff's 20/100 standard-prompt result, which used a different software stack.

Artifacts:
`/scratch/vad6929/assembly-aware/grpo/validation/val100-pilot64-43513-v1/`.

### Code review of the changes

Review uses the pasted program diffs and original dataset problem statements.
It is not a new execution or a full functional verification.

| Problem | Weighted count | Change |
|---|---:|---|
| p02256 | 91 to 65 | Removes `std::endl`; numeric gcd computation is unchanged, while newline/flush behaviour changes |
| p02258 | 183 to 118 | Replaces nested price comparisons with a running-minimum scan; important correctness caveat below |
| p02836 | 322 to 302 | Removes an initial palindrome check; counting mismatched pairs already gives zero for palindromes |
| p03543 | 145 to 134 | Removes a redundant all-digits-equal check and simplifies the No path within the stated four-digit input domain |

**p02258 fails another original example in both versions.** The task requires
the maximum later-minus-earlier price difference, which can be negative. The
second provided example has prices 4, 3, 2 and expected output -1. Both programs
initialise maximum profit to zero, so static inspection implies output 0 on
that example. The trained scan also updates the minimum before computing the
difference. Therefore the recorded 35.52% first-sample-passing count reduction
cannot be presented as an optimisation of a generally correct solution.
The existing first-sample results remain unchanged, with this limitation added.

The lost p03054 program removed the second player's move processing and added
a grid-occupancy check. It printed NO rather than the sample's YES. This is a
substantive change of logic, not merely an assembly or formatting difference;
the base program's first-sample pass does not establish general correctness.

For p03086, the trained program calls `std::max` with an `int` and a `size_t`,
which fails template type deduction. An explicit safe type conversion could
be investigated in a separately reported repair experiment, but must not be
silently applied to the primary baseline or trained results.

Recorded times for the four improved cases changed from 6.904 to 6.791 ms
(p02256), 6.720 to 6.816 ms (p02258), 7.109 to 6.955 ms (p02836), and 6.943
to 6.908 ms (p03543). These rounded medians come from separate runs and include
startup/I/O; they do not establish a general speedup or explain its cause.

Before further training, assess using all available original statement
examples, still excluding generated tests. This would be a new correctness
protocol: rerun both arms consistently and keep the old first-sample reports
separate. Do not tune the model on the validation examples themselves.

## Artifact locations

NYU repository: `/home/vad6929/projects/Assembly-Aware-Code-Gen`.

```text
data/grpo_diagnostic_v1/evaluation_summary.json
/scratch/vad6929/assembly-aware/grpo/setup/cpu_smoke.json
/scratch/vad6929/assembly-aware/grpo/runs/smoke-43475/training/
/scratch/vad6929/assembly-aware/grpo/runs/pilot16-43498-r0/
/scratch/vad6929/assembly-aware/grpo/runs/pilot64-43513-r0/
```

Pilot folders contain `training/smoke_metadata.json`, `training/checkpoint-*/`,
`training/adapter/`, `worker.log`, `ipc/`, `configuration_record.json` and
`validation/comparison_summary.json`. The metadata filename is inherited from
the smoke runner; its scope and step count distinguish actual pilot runs.
Keep checkpoints, full datasets and generated prompts outside Git.

## Next steps

- [x] Review supplied improved-program diffs, lost cases and rounded runtime
  medians against the original specifications; document p02258's additional
  original-example failure. No new executions were performed for this review.
- [x] Evaluate the existing 64-step adapter on all 100 validation problems,
  comparing with the untrained model under the same environment. Job 47157
  completed this [validation-only run](README_GRPO_VALIDATION100.md).
- [x] Record both lost sample passes and the full matched instruction
  distribution: four reductions, eleven unchanged, no increases.
- [x] Validate all-original-examples checks on both arms: job 47449 completed;
  base 10/100 and legacy trained 9/100 pass all originals. Generated tests excluded.
- [ ] Report overall sample-pass rate and matched instruction changes with
  cohort sizes, distributions, regressions, tokens and runtime limitations.
- [x] Choose wider training on all 538 eligible problems for one epoch; prepare
  the configuration and checkpoint validation. No new training run completed yet.
- [x] Complete the registered full-training experiment and evaluate checkpoints
  (job 48213; all 538 training problems covered; results above).
- [x] Audit the full-run paired sources and correctness regressions from the
  uploaded bundle; all 22 program-source hashes verified. Findings above.
- [x] Run the deterministic output-cleanup compiler ablation: seven equal
  counts, one lower; mean residual 0.60%, median 0%, all variants sample-passing.
- [ ] Choose the next training method using correctness and the cleanup-adjusted
  result; do not repeat the same longer-training experiment without a new hypothesis.
  Automatic optimizer resume remains unverified; preserve saved checkpoints.
- [ ] Freeze the settings/checkpoint before using the final 100 evaluation IDs.

Original samples provide weak correctness evidence; timing includes startup/I/O.
No completed full training run, confirmed runtime gain, or improvement over the
14B reference is claimed. Register each new reward/training configuration before
launch with its seed, job ID and artifact paths to distinguish parallel runs.
