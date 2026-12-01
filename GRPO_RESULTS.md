# GRPO experiment results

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
