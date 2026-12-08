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
