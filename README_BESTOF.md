# Step 2: greedy vs best-of-8 (adapter 62577, validation split)

Status: **prepared, not submitted.**

Question: on the 100 held-out validation problems, how many problems does adapter 62577 solve correctly
(and with a verified count reduction) with one greedy answer versus the best of 8 sampled answers, when
correctness is judged on the human-agreement tests as well as the original examples?

## Jobs

| Phase | Where | Resources | What it does |
| --- | --- | --- | --- |
| prepare | `n2c48m24` | 1 CPU, 8G, 1h | Copies the audited validation seeds (`seeds-56067/validation`), checks each count with host GCC, builds the prompt options exactly as the RL calibration did (full assembly first, then excerpts). |
| generate | `c24m170-a100-2` | 2×A100, 8 CPUs, 120G, 3h | vLLM 0.15.1 image, tensor parallel 2, LoRA 62577. Uses the first prompt option within 3,072 tokens. Writes 1 greedy and 8 sampled answers per problem (temperature 0.7, top-p 0.95, the model's repetition penalty, 4,096 new tokens, same per-draw seeds as the HF runs). Resumes per 25-problem chunk. |
| score | `n2c48m24` array 0-9 | 1 pinned CPU, 8G, 6h each | Frozen verifier (`verify_candidate`: originals, weighted count, runtime gate), then the human-agreement tests for every answer that passes the originals. Generated tests the seed itself fails are left out for that problem. One file per problem in `scores/`, so a rerun resumes. |
| summary | `n2c48m24` | 1 CPU, 4G, 15m | Writes `bestof_summary.json`. |

Expected GPU use: about 1 hour of wall time on 2 GPUs (900 answers), 6 GPU-hours at most.

## Submit (NYU)

```bash
cd ~/projects/Assembly-Aware-Code-Gen
python3 -m zipfile -e nyu_bestof8.zip .
bash submit_bestof.sh
```

The submit script prints the run directory and the four job IDs and saves them to `jobs.txt` beside the run.

## Read the result

`$work/sft/runs/bestof8-62577.*/run/bestof_summary.json`. Arms: `greedy`, `best_of_1/2/4/8`, `greedy_plus_8`.
Per arm: `correct_on_originals`, `verified_wins`, `correct_on_strong_tests`, `strong_wins` and median best
reduction. A strong win is a verified win whose program also passes the human-agreement tests.
`per_candidate.*.originals_but_fail_strong` counts false passes that the stronger tests caught.

## Caveat

The earlier greedy and sample runs used Hugging Face `generate`; this one uses vLLM with the same model,
adapter, prompts, sampling settings and seeds. Greedy answers can differ slightly between engines, so compare
arms within this run, not against the 16-problem HF calibration.

# Step 3: train on the model's own wins

Status: **prepared, not submitted.** `bash submit_rs_step3.sh` checks imports, then chains 9 jobs:

1. Best-of-8 with 62577 on the 538 training problems (prepare, generate on 2×A100 up to 10h, score as a 30-task CPU array, summary).
2. `nyu_rs_train.sbatch` → `bestof_tools/train_rs.py` (1×A100, up to 12h). For each problem, keep the best real win: a verified win that also passes the human-agreement tests, with a runtime bound ≤1.01 and prompt plus answer within 4,096 tokens. Train a fresh LoRA from the base model on those plus the 167 records of 62577, with the same recipe (2e-5, 3 epochs, rank 8). Writes `sft/selection.json`, `sft/dataset.json` and `sft/training/adapter`.
3. Greedy vs best-of-8 with the new adapter on the 100 validation problems, with the same prompts and scoring as run L4BKru. The summary also has `arms_seed_count_50_plus`, which leaves out tiny seeds that are usually already near-minimal.

Compare `val-bestof/bestof_summary.json` with L4BKru: greedy 32/28/9 and best-of-8 76/70/26 (originals / strong tests / real wins).

# Step 4: preference training (DPO) from the step 3 adapter

Why: step 3 raised greedy correctness (strong-correct 28 → 42 of 97) but not wins (9 → 9). 29 of the 42 correct
greedy answers raise the weighted count. SFT on wins never shows the model what a more expensive rewrite looks like.

Status: **prepared, not submitted.** On NYU, unzip `nyu_dpo_step4.zip` into the project folder. It also creates
`dpo_humans/`, which holds the lowest weighted-count accepted human per training and validation problem, taken from
`data/qwen14b_baseline/comparison.csv`. It has no evaluation problems. Then run
`bash submit_dpo.sh $SCRATCH/assembly-aware/sft/runs/rs-step3.AsybIm`. That checks imports and submits:

1. `nyu_dpo_humans.sbatch` (CPU array 0-19) checks each human candidate against that problem's seed in the training
   best-of-8 run. The candidates are the lowest-count human plus the 6 difftest humans. The checks are the same as
   for a model sample: originals, weighted count, runtime gate, human-agreement tests. Output goes to `humans/<pid>.json`.
2. Validation ceiling (CPU array 0-4, then `nyu_dpo_ceiling.sbatch`): the same check on the step 3 validation run.
   `val-ceiling/ceiling.json` compares problems with a verified human win against the model's greedy and best-of-8
   wins. These validation humans are never used for training.
3. `nyu_dpo_train.sbatch` (1×A100, up to 6h) builds `pairs.json`.
   - The chosen answer is the cheapest real win (runtime bound ≤1.01, passes the human-agreement tests), taken from the
     model's samples or the verified humans.
   - Rejected answers are up to 2 strong-correct samples that raised the count (direction) and 1 failing sample
     (correctness).
   - Both answers are written as one cpp code block, and prompt plus answer must fit within 4,096 tokens.
   - It then continues the step 3 LoRA with DPO (β 0.1) plus the chosen answer's mean NLL (α 1.0), at lr 5e-6 for
     2 epochs, accumulating 8 pairs per step. The reference is the step 3 adapter before any update.
   - Chosen and rejected run as separate single-sequence passes, so memory matches the SFT runs.
   - `training/train_log.jsonl` logs DPO loss, pair accuracy, margin and chosen NLL.
4. Validation best-of-8 with the new adapter in `val-bestof/`, using the same prompts, seeds and scoring as L4BKru
   and step 3.

The bar to clear: greedy strong wins above 9 (step 3), with greedy strong-correct staying near 42.

## Step 4b: on-policy DPO round 2

Round 1 cut count-raising greedy answers from 31 to 14, but 31 greedy answers now keep the count unchanged (plus 4
exact copies). `bash submit_dpo_round2.sh $SCRATCH/assembly-aware/sft/runs/dpo-step4.H8iMaG` samples best-of-8 on the
training problems with the round 1 adapter. It then builds pairs from those on-policy samples, reusing round 1's human
checks, which used the same seeds. Pairs add one `unchanged` rejected answer per problem: a correct answer that leaves
the weighted count unchanged or copies the seed (`--unchanged-pairs 1`). It continues the round 1 adapter for 1 epoch,
with that adapter as the reference, and finally runs validation best-of-8.

## Step 5: GRPO-style update with a human-gap reward (prepared)

`bash submit_grpo_step.sh ROUND1 ROUND2 [SUMMARY_JOB]` runs one on-policy update of the round 1 DPO adapter.
It uses the training best-of-8 that round 2 sampled with that same adapter, so no new generation is needed.
- Rewards:
  - A real win scores 0.5 + 0.5 × min(gap closed, 1.5). The gap is measured to the best verified human, or to the
    seed's count when no human won.
  - Lower count with the runtime gate not cleared scores 0.1.
  - Raised count scores 0.
  - Unchanged count, a seed copy, or a wrong answer scores −0.1.
- Training:
  - The advantage is the reward minus the group mean.
  - The update uses a sequence-level PPO-clipped ratio against the starting adapter, lr 2e-6, 16 samples per step,
    one pass.
- After training it runs the same validation best-of-8 as before. Code: `bestof_tools/grpo_step.py`,
  `nyu_grpo_step.sbatch`.
