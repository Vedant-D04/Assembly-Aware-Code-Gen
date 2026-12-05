# Human-solution optimization run log

Last updated 2026-12-05 from NYU Slurm and evaluation output. Job states below reflect the last output reported here.

## Dataset construction

The teacher rewrites accepted CodeNet C++ training programs to reduce weighted static assembly instruction count. The verifier checks every original example, rebuilds and scores the candidate after the existing newline cleanup, and accepts it only if the weighted count decreases and the upper bound of its paired 95% wall-time ratio interval is at most 1.025. The ratio is candidate time divided by seed time. Original examples are a limited correctness check. The runtime gate allows up to 2.5% slowdown and does not establish a speedup.

CPU screen **57462** read all **538** eligible training problems. It found **411** with a passing, higher-count human seed in the shortlist, and **127** without one. The median starting count was **68.05% higher** than the fastest human reference. The batch runner matched **15** attempts to the earlier Groq pilot by seed and prompt, leaving **396** new attempts across eight batches. The proposed fastest-seed pass for the other 127 has no batch results yet. These runs use training problems for dataset construction, with no student training or held-out evaluation in this stage.

## Teacher results

The teacher is GPT-OSS-120B through Groq or the official MXFP4 checkpoint through vLLM on two NYU A100 40 GB GPUs. Both use medium reasoning and a 6,144-token completion budget. Acceptance uses the same NYU verifier. Provider and serving configuration can affect the generated program.

| Run | Attempts | Verified pairs | Median count reduction on verified pairs | Verified pairs at or below fastest human reference count |
| --- | ---: | ---: | ---: | ---: |
| Groq higher-count rewrite pilot, 57382 | 15 | 8 | 25.10% | 5 |
| Groq fastest-seed rewrite pilot, 57405 and continuation | 15 | 4 | 18.19% | 4 |
| Groq higher-count Batch 1 | 50 | 22 | 55.10% | 8 |
| Groq higher-count Batch 2 | 50 | 25 | 32.06% | 7 |
| NYU five-program pilot, 58291 and 58292 | 5 | 2 | 46.62% | 0 |
| NYU higher-count Batch 4, 58306 and 58307 | 50 | 25 | 34.57% | 9 |

The **55 verified Groq higher-count pairs** are the eight pilot wins plus Batches 1 and 2. Reductions in the table are measured against each run's starting programs. The fastest-seed pilot and NYU pilot stay separate from that total. The NYU pilot's other three rewrites had two original-example failures and one count increase. Its GPU job took 12m 54s including startup, and CPU verification took 20s.

The NYU CPU build and GPU smoke jobs **58246** and **58247** prepared the container and verified sequential local inference on the longest screened prompt (21,615 input tokens) at the full completion budget. The actual smoke rewrite produced 5,050 tokens in 305.5 seconds. For the shared pilot seed **p00788**, Groq passed all examples and lowered the count from 736 to 107, an 85.46% reduction. Its runtime ratio interval was [0.9865, 1.0133]. The NYU rewrite failed an original example. This is one matched problem.

## Full batch outcomes and follow-up

| Slurm job | Work | Last reported state |
| --- | --- | --- |
| 58295 | Groq overnight batches | Cancelled by Slurm under UID 0 after 33m 19s. Batch 2 verified and Batch 3 logged 2/50 responses. |
| 58306 | NYU Batch 4 GPU generation | Completed in 1h 9m 44s with 50/50 responses. |
| 58307 | NYU Batch 4 CPU verification | Completed in 1m 50s with 25 verified pairs. |
| 58330 | Groq Batch 5 generation and verification | Cancelled by Slurm under UID 0 after 39m 19s with 35/50 responses logged. |

NYU Batch 4 generated 75,748 tokens. Besides the 25 verified pairs, it had 19 count increases, four original-example failures, one compile error, and one truncated response. The completed higher-count Groq and NYU runs now account for **80 verified training pairs across distinct seeds** (55 Groq and 25 NYU). Final CPU verification results for Groq Batches 3 and 5 are pending.

Each implementation checkpoints generation by problem. An interrupted run can skip saved responses on restart. The Groq logs confirmed a daily token quota and retry delays. A Slurm cancellation can interrupt that wait independently of the API.

Groq outputs are under `$SCRATCH/assembly-aware/grpo/human-optimization-training/higher-count-screen-57462/batch-N/`. NYU Batch 4 outputs are under `$SCRATCH/assembly-aware/gptoss120b/screen-57462/batch-4/`. Verified pairs are saved in `verified_pairs.json` with aggregate and per-problem results in `rewrite_summary.json`.

If Groq reaches Batch 4 after NYU generation ends, compare the two backends on the same 50 seeds. Report all-seed pass and verified-pair rates, paired weighted-count changes and runtime intervals, plus total generation time. Where both produce a verified pair, keep the lower-count rewrite for that seed and record its source backend.
