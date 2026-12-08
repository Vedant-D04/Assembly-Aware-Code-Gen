# Assembly-Aware-Code-Gen

Research project on assembly-aware C++ code generation using post-compilation
feedback. GRPO-based fine-tuning targets lower weighted static assembly
instruction counts while preserving correctness and acceptable runtime.

**Earlier baseline:** Qwen2.5-Coder-1.5B-Instruct GRPO/LoRA pilots completed on
NYU. Full validation of the 64-step adapter gave 17/100 original-sample passes
for the base model and 15/100 for the trained model. Mean weighted-count
reduction was 5.19% on the 15 matched passes; median 0%. This is a mixed
result, not an overall improvement. Final held-out evaluation remains pending.
See the [GRPO results](GRPO_RESULTS.md), [shared run log](GRPO_RUN_LOG.json)
and [project checklist](PROJECT_CHECKLIST.md). These are small-cohort results,
not a demonstrated improvement over Qwen14B or general correctness guarantees.

For the latest experiments, current NYU jobs and contributor workflow, see the [project handoff](PROJECT_HANDOFF.md).

## Model Trials and Selection

We retained **Qwen/Qwen2.5-Coder-14B-Instruct**, evaluated using 4-bit NF4
inference, to obtain enough test-passing solutions for the optimisation-headroom
study. It passed the available suite for **313 of 746 problems (41.96%)**.
The 14B checkpoint later became the starting model for generation GRPO and rewrite SFT.

Earlier experiments tried the CodeNet-tuned Qwen7B adapter, official Qwen32B,
and NVIDIA OpenCodeReasoning-Nemotron14B, as well as assembly-aware and
correctness-only prompting. Small or interrupted trials do not establish a
controlled ranking of these models. See [MODEL_SELECTION.md](MODEL_SELECTION.md)
for every model tried, the recorded evidence, and why 14B was retained.

## Results So Far

- Qwen14B: 313 passed available tests, 373 failed tests, 60 failed compilation.
- Minimum-count human comparison: median weighted static count reduction of
  72.60% versus Qwen across the 313 passing problems.
- Runtime search stopped after **182 of 313** eligible problems, evaluating
  **356,279 human candidates**. The other 131 problems are unprocessed.
- In 150 of the 182 completed problems, the fastest observed human was reliably
  faster in paired checks and used fewer weighted instructions. Within those
  150 problems, the median count reduction versus Qwen was 56.49%.
- For 170 problems with a first lower-count alternative to the fastest human,
  median slowdown was 0.62%, median count reduction versus fastest human was
  14.39%, and median count reduction versus Qwen was 60.07%. These are separate
  medians; alternatives have not received separate paired timing confirmation.

See the [full summary](reports/experiment_snapshot/SUMMARY.md),
[offline chart gallery](reports/experiment_snapshot/report.html), and
[PNG/SVG figures](reports/experiment_snapshot/figures/).

## Code Map

For a step-by-step account of the research procedure, including what each
script reads, produces and contributes to the experiment, see the
[Research Procedure and File Guide](RESEARCH_PROCEDURE.md).

| Stage | Files |
|---|---|
| Preparation | `extract_samples.py`, `extract_accepted_manifest.py`, `step1_data_prep.py`, `DATASET_GENERATION.md` |
| Compilation audit | `step1b_asm_audit.py`, `summarize_asm_audit.py` |
| Weighted assembly scoring | `step1c_weighted_asm.py` |
| 7B adapter baseline | `step2_qwen_baseline.py`, `README_QWEN_BASELINE.md` |
| Official 14B baseline | `step2_qwen14b_baseline.py`, `README_QWEN14B_BASELINE.md` |
| NYU 1.5B standard/assembly-aware baselines | `step2_qwen15b_baseline.py`, `nyu_run.sh`, `nyu_qwen15b.sbatch`, `README_QWEN15B_BASELINE.md` |
| Official 32B trial | `step2_qwen32b_baseline.py`, `README_QWEN32B_BASELINE.md` |
| Nemotron14B trial | `step2_nemotron14b_baseline.py`, `README_NEMOTRON14B_BASELINE.md` |
| Repair exploration (not an evaluated improvement) | `step3_qwen14b_repairs.py`, `README_QWEN14B_REPAIRS.md` |
| Individual runtime tests | `benchmark_execution_time.py`, `valid_benchmark_inputs.py`, `README_EXECUTION_TIME.md` |
| Fastest-human search | `compare_fastest_human.py`, `README_FASTEST_HUMAN.md` |
| Native-input tradeoff study | `pilot_native_tradeoffs.py`, `README_NATIVE_TRADEOFF_PILOT.md` |
| NYU reproduction smoke test | `reproduce_nyu_sample.py`, `test_nyu_sample.py`, `test_runtime_rebenchmark.py` |
| Figures and reporting | `create_experiment_report.py`, `test_experiment_report.py` |

## Regenerate the Report

Use an isolated Python environment with Matplotlib installed:

```bash
python3 -m pip install -r requirements_report.txt
python3 create_experiment_report.py \
  --runtime-summary data/native_tradeoff_all_summary.json \
  --output reports/experiment_snapshot
python3 -m unittest test_experiment_report.py
```

Open `reports/experiment_snapshot/report.html` directly; no GPU or server is
needed for report generation. Model evaluation requires the separate dependency
files and GPU setup documented in the model-specific READMEs. Compilation and
timing protocols target the Linux/GCC experiment environment.

## Data Included and Excluded

For migration from Jackal to NYU, use
[prepare_nyu_transfer.py](prepare_nyu_transfer.py) and follow the
[NYU transfer guide](README_NYU_TRANSFER.md). It packages indexed tests and
selected human references with checksums, not the complete CodeNet corpus.

Included: research scripts, Markdown documentation, saved local trial/baseline
results, generated solution sources and responses, the 182-problem aggregate
runtime snapshot, figures, report metrics and provenance hashes.

Not included: CodeNet itself, dataset-derived problem-statement prompts, large
preparation manifests, million-row server audit files, model weights, Python
environments and caches. The complete per-candidate runtime records remain on
the server; this repository is not a full server backup. Obtain CodeNet
separately and rebuild preparation indexes for fresh runs. Some recorded paths
refer to the original server and must be adapted on another machine.

## Interpretation

Weighted costs are default=1, multiply=3, divide=10: static heuristics, not
runtime cycles. Fewer static instructions do not guarantee faster execution.
Runtime comparisons use only native sample input per problem and include
process startup and harness overhead. The completed subset is not a random
sample of all problems. Known invalid generated tests in the earlier suite
mean its pass rate is an observed suite outcome, not definitive correctness;
valid tests are required before RL training. The smaller 1.5B model needs its
own pre-RL baseline. No reported headroom is an achieved training improvement.

## Ownership and Acknowledgements

This is Vedant Desai's research project. No open-source license is granted for
the original project material at this stage; see [LICENSE.md](LICENSE.md).
External models, data and dependencies retain their own terms and attribution;
see [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) and
[references.bib](references.bib). No model weights or original CodeNet corpus
are distributed here.
