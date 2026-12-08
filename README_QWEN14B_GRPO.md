# 14B GRPO reward comparison

The original Qwen2.5-Coder-14B-Instruct passed every provided original
example on 40 of 100 validation problems. Three checkpoints from supervised
fine-tuning passed 27, 21 and 21 of the same problems. Both GRPO arms start
from the original 14B weights with fresh LoRA.

| Rollout outcome | Correctness arm | Full reward arm |
| --- | ---: | ---: |
| Compilation or example check fails | −1 | −1 |
| Examples pass but the measured wall time exceeds the dataset limit | 0 | 0 |
| Examples pass within the dataset limit | +1 | `1 + 0.5 * tanh(log(human_weighted_count / candidate_weighted_count)) - 0.1 * generated_tokens / 1536` |

The full reward combines assembly and generation length. The comparison
measures their combined effect. The token cost uses the rollout's completion
IDs with padding after EOS removed. KL uses a fixed beta of 0.02 in the
training loss of both arms.

Both arms use the same seeded 64-problem subset of the 538 audited training
problems, four rollouts per problem and one update per group. The prompt
contains the full problem statement. Test cases come from the original
dataset examples. The runtime constraint uses the problem's stated time
limit. The assembly weights are 1 by default, 3 for multiply and 10 for
divide. The job caps training completions at 1,536 tokens to limit memory
and reports how often rollouts reach that cap. BF16 LoRA, gradient
checkpointing and KL regularization are shared by both arms. Job 53120
completed both 64-update arms on one A100 40 GB. Peak allocated GPU memory
was 32.88 GiB for correctness and 31.49 GiB for the full reward.

Validation uses the same 100 problems as SFT job 51740 and reuses its
original 14B generations. Each adapter generates 100 solutions with the
same greedy decoding settings. Validation reports all-example pass counts
and paired weighted count changes among shared passes. It also replaces
supported `cout << endl` insertions with a newline in copies and reruns the
same checks. The cleaned comparison includes only pairs that still pass.
The final evaluation split remains reserved.

Upload `nyu_qwen14b_grpo_full_reward.zip` to the NYU checkout. From the host terminal,
submit with the following command.

```bash
cd "$HOME/projects/Assembly-Aware-Code-Gen" &&
python3 -m zipfile -e nyu_qwen14b_grpo_full_reward.zip . &&
mkdir -p logs &&
env -u SBATCH_EXPORT -u SBATCH_GET_USER_ENV -u SLURM_GET_USER_ENV \
  SLURM_EXPORT_ENV=ALL sbatch --export=ALL nyu_qwen14b_grpo.sbatch
```

Monitor the job with `squeue -j JOBID` and
`tail -F logs/qwen14b-grpo64-JOBID.out`. For a job with zero restarts,
adapters, reward groups and validation results are stored in
`/scratch/vad6929/assembly-aware/grpo/runs/qwen14b-fullreward64-JOBID-r0/`.
The combined results are in `summary.json` under that directory.

## Runtime evidence for the final comparison

The submitted proposal makes weighted static assembly cost the primary
optimization target and asks us to preserve correctness and competitive
execution time. Job 53120 enforced each program's dataset time limit. Its
validation report establishes no comparative runtime result for either
adapter. The full reward retained all 40 original-model passes and added
two. Its mean count reduction on the 40 shared passes was 0.69% as
generated and 0.09% after applying the same newline cleanup to both outputs.

1. **Calibrate on the saved validation outputs first.** Start with the
   original 14B and both GRPO adapters from job 53120. Compile with the same
   audited GCC version and flags. On the same NYU CPU node and pinned core,
   time each shared passing input after three warm-ups and 25 interleaved
   repeats. Verify every timed output. Repeat the measurement with the same
   binary on both sides to estimate timing noise. Record raw wall time,
   child CPU time and paired uncertainty. See
   [the execution-time protocol](README_EXECUTION_TIME.md). The CPU batch
   script `nyu_grpo_runtime_53120.sbatch` runs this calibration against the
   saved programs and audited human references. Ratios use the second
   program's time divided by the first. Values above 1 mean the second
   program took longer. Per-problem intervals are exploratory. Same-binary
   controls estimate noise for these inputs. A formal runtime-preservation
   claim still needs a margin fixed before the final evaluation.
2. **Keep competitiveness explicit in the reward design.** Retain the
   dataset time limit and full original-example correctness check. Before
   using a human-relative runtime gate, fix an acceptable slowdown margin
   against the same problem's audited human reference. Use calibration to
   check whether the benchmark can resolve that margin. Treat unresolved
   cases as inconclusive and record them. Until that rule is calibrated,
   describe the training reward as deadline-gated and measure relative
   runtime in evaluation. Benchmark larger valid inputs with independently
   checked outputs on selected problems to probe the limits of tiny samples.
3. **Compare the methods promised in the proposal.** Report correctness on
   the full held-out set and give the size of each shared passing cohort
   used for count and runtime comparisons. Include standard prompting,
   assembly-aware prompting, iterative compiler-feedback optimization,
   GRPO and the available human references. Use the same starting checkpoint
   for claims about the effect of the method. Label existing 1.5B results
   as a separate model comparison where the 14B counterpart is unavailable.
   Report generation tokens across all attempts, including refinements.
   Show which solutions got smaller and faster, smaller and slower, or had
   inconclusive timing. Claim runtime preservation only when the measured
   uncertainty supports the prespecified margin.

## Full 538-problem comparison

Job 53439 replayed the human-relative runtime gate on 137 passing training
rollouts. It accepted 132, rejected four and found one inconclusive. Of the
26 groups with distinct cleanup-adjusted counts, 25 retained that signal.

Both arms train for one epoch with four rollouts per problem from the same
original 14B checkpoint. Both give failures −1. A passing candidate earns
zero if the lower bound of its paired 95% timing interval exceeds 1.025
times the audited human reference's runtime. An inconclusive interval falls
back to the dataset deadline. Both arms charge 0.1 times completion tokens
divided by 1,536 and use KL beta 0.02. The assembly arm adds
`0.5 * tanh(log(human_weighted_count / candidate_weighted_count))` to the
passing reward. It uses cleanup-adjusted counts from both programs when the
edited copies pass all originals and both raw counts otherwise. Timing uses
the original programs. The evaluator supplies a scalar reward and the model
sees the problem statement.

Each arm requests its own A100 job and performs 538 updates. The CPU
evaluation reuses the original model's outputs from job 51740 and compares
the arms on the same 100 validation problems. It reports raw and cleaned
weighted counts, pass rates, generated tokens, and paired execution times.
The held-out evaluation split stays reserved. Step checkpoints are saved
every 100 updates. Restarting from an interrupted run has not been verified.

## Compiler feedback with one revision

The [held-out report](GRPO_RESULTS.md) records the frozen one-shot results
and the six changed pass outcomes. The new experiment uses the training
and validation splits.

For each problem, the original 14B generates one frozen first attempt.
All conditions revise that same answer once. The retry control sees the
problem statement and previous answer. The feedback condition also gets a
compiler diagnostic, a failing original example, or an assembly count and
runtime-gate result. The feedback-plus-GRPO condition uses the same
feedback prompt with a new LoRA adapter trained on 64 training problems.
GRPO updates the revision policy using four sampled revisions per problem.

Each attempt has a 1,536-token cap. Reports count the tokens from both
attempts. The reward uses the combined 3,072-token budget, with the same
1.025× runtime gate, cleanup-adjusted weighted count, 0.1 token coefficient
and 0.02 KL coefficient as the main comparison. For any training problem,
first-attempt cost is fixed across its four revisions, so only differences
in revision length affect their ranking.

The CPU evaluation checks the original examples on all 100 validation
problems and reports conditional instruction-count and paired runtime
comparisons. Some examples are visible to the revision policy in compiler
feedback, so these results measure performance on the supplied examples.
The source-review counterexamples are illustrative and excluded from this
training and evaluation protocol.

### Reference-assisted repair diagnostic

The diagnostic reuses only first attempts that failed compilation in job
54653. Both arms get the same statement, failed code and compiler
diagnostic. The assisted arm also receives an audited human solution and
its cleanup-adjusted weighted count, multiply count and divide count.
Each arm generates one retry from the original 14B with a 1,536-token cap.
Both retries are compiled and checked against the original examples.
Reports show the training and validation subsets separately, count copies
after newline cleanup, and identify revisions that reduce the count and
clear the human-relative runtime gate.

Statement-only supervised targets are exported from the training subset
when an assisted revision passes, clears the timing gate and differs from
the cleaned human source beyond surrounding whitespace. This is a simple
copy check. Near-copies can remain. The export labels whether each target
beats the human assembly count. It leaves validation repairs out.
This diagnostic generates data and performs no training or held-out
evaluation.

The design takes cues from [CodeRL](https://github.com/salesforce/CodeRL),
which records failure types and compiler diagnostics for generated
programs, and [RLTF](https://arxiv.org/html/2307.04349), which studies
fine-grained test feedback. [RLEF](https://proceedings.mlr.press/v267/gehring25a.html)
uses a feedback loop with separately held-out reward tests.
[Compiler-R1](https://github.com/Mind4Compiler/Compiler-R1) uses a separate
supervised stage and compiler-derived optimization rewards for LLVM
pass selection. Our diagnostic adapts these ideas to C++ generation
and weighted GCC assembly counts.

### Statement-only preference training

The workflow screens all 538 training groups from job 53453 and mines at
most one pair per problem. Both programs in a pair must pass every original
example, clear the 1.025× runtime gate, and retain distinct weighted counts
after the same newline cleanup. The CPU job recompiles and retimes the
cleaned versions before exporting a pair. It picks the cheapest and most
expensive eligible candidates. The pair count is determined by the data.

The dependent GPU job uses all verified pairs for two LoRA DPO epochs
starting from the frozen base 14B as reference. Each prompt shows only the
problem statement. The two answers are drawn from verified sampled code.
This offline training uses DPO beta 0.1. The earlier GRPO KL setting does
not carry over. After training, one-shot generation on 100 validation
problems is compared with the original 14B and assembly GRPO. The final
held-out split is excluded from this workflow.

The guided repair follow-up repeats the same compile-failure cohort with
the reference-assisted prompt as the control. Its second arm also suggests
one possible source-level edit and requests a two-sentence plan before the
C++ code. Source hints point to a relevant line when a recognizable
operation is present. They are suggestions to check, and an emitted
instruction is only attributed to a source line when that attribution is
available. Both arms use the original 14B and the same 1,536-token cap.
The plan counts against that cap. The evaluator checks the fenced program
and reports passing outputs, copies, and the size of any lower-count
rewrite that clears the runtime gate. This run keeps weights frozen.
