# Research Procedure and File Guide

This guide explains what each file contributed to the research, in the order
the experiments developed. It distinguishes exploratory trials, the retained
baseline, generated evidence and planned work.

## 1. Inspect CodeNet and Prepare Problems

**Research question:** Which problems and accepted human submissions can we
compile, test and compare?

| File | Role in the procedure | Main inputs / outputs |
|---|---|---|
| [extract_samples.py](extract_samples.py) | Early inspection utility: copies a small selection of accepted C++ submissions, statements, metadata and native samples for two hard-coded example problems. It is exploratory, not a required step before every later run. | Reads CodeNet; writes `codenet_samples/` and `codenet_samples.csv`. |
| [step1_data_prep.py](step1_data_prep.py) | Builds the usable problem cohort: cleans statements, filters problems, validates candidate human solutions, constructs prompts, generates extra tests and assigns project splits. Records preliminary human instruction/token baselines from its candidate pool. | Reads CodeNet; writes `data/data_prep_index.jsonl`, preparation metadata, rejection records and generated test files. |
| [extract_accepted_manifest.py](extract_accepted_manifest.py) | Expands the human candidate pool by finding accepted C++ submissions for the prepared problems whose source files exist locally. This is metadata filtering, not a new correctness check. | Reads the preparation index and CodeNet metadata; writes `data/accepted_manifest.jsonl`. |
| [DATASET_GENERATION.md](DATASET_GENERATION.md) | Documents the preparation and test-generation setup. | Reference documentation, not an executable stage. |

**Important limitation:** generated tests were later found to violate problem
constraints in some cases. Historical pass/fail figures describe that suite,
not proven correctness on every valid input. The suite must be validated before
it is used for RL rewards. The large index, manifest and CodeNet corpus are
excluded from Git and must be obtained or rebuilt separately.

## 2. Audit Human Solutions and Measure Static Assembly Cost

**Research question:** Among human submissions that pass our tests, how much
variation is there in compiled instruction count for the same problem?

| File | Role in the procedure | Main inputs / outputs |
|---|---|---|
| [step1b_asm_audit.py](step1b_asm_audit.py) | Compiles the accepted-human manifest, runs the available tests and records correctness and unweighted static assembly counts. It establishes which humans qualify for later comparisons. | Reads the manifest and prepared tests; writes `data/asm_audit.jsonl`. |
| [summarize_asm_audit.py](summarize_asm_audit.py) | Summarises the original unweighted audit by problem and compares it with preparation baselines. This is an earlier analysis tool, not the scorer for the final weighted comparison. | Reads the audit and preparation index; prints statistics and can write a per-problem CSV. |
| [step1c_weighted_asm.py](step1c_weighted_asm.py) | Recompiles previously passing humans and assigns opcode weights: default 1, multiplication 3 and division 10. Produces per-problem mean/minimum comparisons. Later model and runtime scripts import its shared compiler flags and assembly scorer. | Reads the correct audit rows; writes weighted audit JSONL, metadata and summary CSV. It does not rerun correctness tests. |

The completed weighted human audit contained **1,212,794 unique submissions
across 746 problems**. Million-row audit streams are server-side artifacts, not
included in this repository.

Weighted instruction count is a static heuristic, not dynamic instructions
executed, CPU cycles, binary size or elapsed time.

## 3. Try Model Baselines and Retain Qwen14B

**Research question:** Does a pretrained coding model leave instruction-cost
headroom on problems where it produces test-passing code?

| File | Role in the procedure | Main inputs / outputs |
|---|---|---|
| [step2_qwen_baseline.py](step2_qwen_baseline.py) | Evaluates the CodeNet-tuned Qwen7B LoRA adapter. The early work explored assembly-aware and correctness-only prompts; the saved local pilot has 3/10 passing. | Loads the base plus adapter, prepared statements/tests and human weighted baselines; saves source, response, test results and comparisons. |
| [step2_qwen14b_baseline.py](step2_qwen14b_baseline.py) | Retained full baseline: evaluates official Qwen2.5-Coder-14B-Instruct without the adapter. Generates one solution per problem, compiles and tests it, then calculates weighted cost only if every test passes. | Full run saved under `data/qwen14b_baseline/`: 313 passing, 373 test failures and 60 compilation failures across 746 problems. |
| [step2_qwen15b_baseline.py](step2_qwen15b_baseline.py) | Prepared NYU evaluator for Qwen2.5-Coder-1.5B-Instruct, with separate standard/assembly-aware prompt modes, native-only sample checks, freshly rescored human references and resumable per-problem outputs. No 1.5B GPU results are claimed until run on NYU. | Saves separate runs under `data/qwen15b_standard/` and `data/qwen15b_assembly_aware/`. |
| [step2_qwen32b_baseline.py](step2_qwen32b_baseline.py) | Separate official Qwen32B trial using a two-GPU loading configuration. It explores a larger model without overwriting 14B results. | Script and run instructions are included; the complete trial result directory is not present locally. |
| [step2_nemotron14b_baseline.py](step2_nemotron14b_baseline.py) | Separate NVIDIA OpenCodeReasoning-Nemotron14B trial, with generation/extraction handling for that model. It was not retained for the main study. | Script and documentation are included; no complete local numerical result artifact is available. |
| [MODEL_SELECTION.md](MODEL_SELECTION.md) | Records all model trials, why 14B was retained, and which evidence comes from saved artifacts versus the research discussion. | Research decision record, not a controlled leaderboard. |

We retained 14B to obtain a substantial cohort of test-passing solutions for
headroom analysis. It is **not** the planned training target. Planned GRPO
training uses a Qwen2.5-Coder-1.5B model, which needs its own pre-RL evaluation.

### Model Documentation and Environments

| File | Purpose |
|---|---|
| [README_QWEN_BASELINE.md](README_QWEN_BASELINE.md) | Setup, sample/full commands, outputs and attribution for the 7B adapter experiment. |
| [README_QWEN14B_BASELINE.md](README_QWEN14B_BASELINE.md) | GPU selection, precision choices, full evaluation and interpretation for the retained 14B model. |
| [README_QWEN15B_BASELINE.md](README_QWEN15B_BASELINE.md) | Native-only 1.5B preflight, prompt arms, batch submission, output meanings and resume rules. |
| [nyu_run.sh](nyu_run.sh) | Opens the existing NYU container/overlay read-only, activates `assembly-ai`, sets external caches and forwards GPU visibility when requested. |
| [nyu_qwen15b.sbatch](nyu_qwen15b.sbatch) | Submits a separate one-A100 baseline job using the course account; defaults to a standard-prompt ten-problem trial with resume. |
| [test_qwen15b_baseline.py](test_qwen15b_baseline.py) | GPU-free fixture tests of native-test exclusion, cohort/split handling, reporting, output protection, preflight and mocked generation/resume behaviour. |
| [README_QWEN32B_BASELINE.md](README_QWEN32B_BASELINE.md) | Setup and separate-output procedure for the two-GPU 32B trial. |
| [README_NEMOTRON14B_BASELINE.md](README_NEMOTRON14B_BASELINE.md) | Setup, generation settings and attribution for the NVIDIA trial. |
| [requirements_qwen_baseline.txt](requirements_qwen_baseline.txt) | Python dependencies for the adapter baseline. |
| [requirements_qwen14b_baseline.txt](requirements_qwen14b_baseline.txt) | Python dependencies for official-model baseline evaluation; consult the respective trial README for other models. |

## 4. Explore Compilation Repairs Separately

| File | Role in the procedure | Main inputs / outputs |
|---|---|---|
| [step3_qwen14b_repairs.py](step3_qwen14b_repairs.py) | Inspects original compilation failures and proposes conservative source repairs in a separate directory. It can prepare proposals or evaluate repaired candidates. | Reads saved 14B failures; writes repair plans, diffs, proposed source and reports under `data/qwen14b_repairs/`. |
| [README_QWEN14B_REPAIRS.md](README_QWEN14B_REPAIRS.md) | Explains the prepare-only and evaluation workflows and preservation of original results. | Documentation for an exploratory branch of the study. |

Repair proposals were prepared, but the reported **313/746 baseline remains
the original unrepaired result**. This repository does not claim a validated
post-repair correctness improvement.

## 5. Compare Runtime on Individual Problems

**Research question:** Does a lower static count correspond to faster execution,
and how does that depend on the input?

| File | Role in the procedure | Main inputs / outputs |
|---|---|---|
| [benchmark_execution_time.py](benchmark_execution_time.py) | Times one saved passing Qwen solution and its matched human reference on identical inputs. Uses warmups and repeated measurements, checks output correctness and records wall/child CPU times. Also provides shared execution helpers to later benchmarks. | Reads source and tests; writes `measurements.csv`, `summary.json` and input artifacts under a runtime benchmark directory. |
| [valid_benchmark_inputs.py](valid_benchmark_inputs.py) | Provides problem-specific size/edge-case generators and expected-output logic for **p02314 and p02089 only**. Used to explore workloads beyond the native sample. | Creates constrained inputs and expected results; not a general generator for all problems. |
| [README_EXECUTION_TIME.md](README_EXECUTION_TIME.md) | Describes warmups, repetitions, valid generated inputs, timing outputs and measurement limitations. | Runtime experiment guide. |
| [reproduce_nyu_sample.py](reproduce_nyu_sample.py) | Runs a seeded small sample of saved Qwen14B/minimum-count-human pairs on NYU, recompiling and recounting both sources and timing only original samples. It does not regenerate model outputs or repeat fastest-human searches. | Writes fresh per-problem reports, logs, configuration hashes and an aggregate summary under `data/nyu_reproduction/`. |
| [test_runtime_rebenchmark.py](test_runtime_rebenchmark.py), [test_nyu_sample.py](test_nyu_sample.py) | Check explicit new-platform handling, fresh scoring/provenance, original-only test selection, failure handling and batch dispatch using synthetic fixtures. | Local verification tests; actual NYU timing still requires a compute-node run. |

Measured wall time includes process startup, harness overhead and I/O, not just
the algorithm's inner loop. Runtime artifacts from these individual server
experiments are not all present in the local checkout.

## 6. Search Humans by Runtime, Then Inspect Count Tradeoffs

**Research question:** Can human code be close to the fastest observed runtime
while also using substantially fewer instructions than Qwen?

| File | Role in the procedure | Main inputs / outputs |
|---|---|---|
| [compare_fastest_human.py](compare_fastest_human.py) | Benchmarks audited passing humans for p02314 or p02089 on a fixed native-plus-valid-generated suite. Selects the fastest observed by summed per-input median wall times, then compares it with Qwen. | Writes human rankings, individual measurements, `fastest_human.cpp` and a summary. Imports execution helpers and the shared assembly scorer. |
| [README_FASTEST_HUMAN.md](README_FASTEST_HUMAN.md) | Documents the single-problem fastest-human search and its interpretation. | Guide to the larger valid-suite search. |
| [pilot_native_tradeoffs.py](pilot_native_tradeoffs.py) | Extends the search across passing Qwen problems using **only the native input**. Ranks humans by time and identifies successively lower-count options. Separately confirms fastest-human versus Qwen timing using paired measurements. Despite its name, it also runs the larger cohort. | Reads the original audit and saved Qwen outputs; writes per-candidate results, per-problem summaries, confirmations and an aggregate summary. |
| [README_NATIVE_TRADEOFF_PILOT.md](README_NATIVE_TRADEOFF_PILOT.md) | Explains native-input sampling, resume behaviour, tradeoff outputs and paired checks. | Guide to the multi-problem study. |

The native-input search was stopped after **182 of 313 eligible problems**.
The remaining 131 were not evaluated. A lower-count alternative is the first
count improvement encountered after the fastest human in the runtime ranking;
it is not necessarily the largest count reduction possible. Alternatives did
not receive the separate paired confirmation given to the fastest humans.

## 7. Produce Figures and Summaries

| File | Role in the procedure | Main inputs / outputs |
|---|---|---|
| [create_experiment_report.py](create_experiment_report.py) | Combines saved per-problem Qwen results with the aggregate runtime snapshot; checks consistency, calculates summary metrics and generates six charts with reading guides. Does not regenerate code, run benchmarks or train a model. | Writes `reports/experiment_snapshot/` with Markdown/HTML reports, PNG/SVG charts, metrics and provenance hashes. |
| [test_experiment_report.py](test_experiment_report.py) | Checks percentage direction, medians, savings-range bins, consistency with source results and basic nonblank-image output. | Four report verification tests; these do not validate the benchmark methodology or model correctness. |
| [requirements_report.txt](requirements_report.txt) | Records the Matplotlib dependency for offline report regeneration. | No GPU or model weights required. |

## 8. Understand the Saved Files

### Migration to NYU

| File | Purpose |
|---|---|
| [prepare_nyu_transfer.py](prepare_nyu_transfer.py) | Packages the prepared index, indexed test files, selected human sources and available Qwen outputs on Jackal; verifies checksums and supports non-overwriting extraction on NYU. It does not validate tests or rerun experiments. |
| [README_NYU_TRANSFER.md](README_NYU_TRANSFER.md) | Explains Jackal packaging, Mac download, OOD upload, verification and extraction. |
| [test_nyu_transfer.py](test_nyu_transfer.py) | Synthetic tests for inventory, roundtrip extraction, conflicting files, checksum failures, unsafe paths and command-line packaging. |

Repeated per-problem files are explained by their role below rather than listing
each of the thousands of paths separately.

| File or family | Meaning |
|---|---|
| `data/data_prep_meta.json` | Preparation settings and cohort metadata; the large problem index itself is excluded. |
| `data/qwen_baseline/summary.json` | Saved 7B adapter pilot outcomes, not a full 746-problem evaluation. |
| `data/qwen14b_baseline/summary.json` | Aggregate original 14B correctness and weighted-count results. |
| `data/*/run_meta.json` | Recorded model revisions, experiment configuration, compiler/environment details and input hashes for the relevant run. |
| `data/*/comparison.csv` | Problem-by-problem statuses and human/LLM static scores; comparisons are conditional on test passing. |
| `data/*/problems/pXXXXX/result.json` | One generated solution's test statuses, model token counts and eligible instruction-score comparison. |
| `data/*/problems/pXXXXX/solution.cpp` | Saved generated source; in the repairs directory it is the separate proposed repaired source. |
| `data/*/problems/pXXXXX/raw_response.txt` | Original model response before source extraction, retained for diagnosis. |
| `data/qwen14b_repairs/summary.json`, `repair_meta.json`, `compilation_failures.csv` | Summary and provenance of the repair exploration, not additions to the original baseline's passing count. |
| `data/qwen14b_repairs/problems/pXXXXX/plan.json`, `repair.diff` | Proposed edits and their recorded rationale/diff. |
| `data/native_tradeoff_all_summary.json` | Copied aggregate server snapshot for the 182 completed runtime searches. It is not the complete per-candidate measurement archive. |
| `reports/experiment_snapshot/SUMMARY.md` | Human-readable findings, explanations, figures and limitations. |
| `reports/experiment_snapshot/report.html` | Offline chart gallery and readable result takeaways. |
| `reports/experiment_snapshot/figures/*.png`, `*.svg` | Raster and vector copies of the six charts, respectively. |
| `reports/experiment_snapshot/metrics.json` | Derived aggregate figures used in the report. |
| `reports/experiment_snapshot/per_problem.json` | Simplified per-problem runtime/count values used for plotting. |
| `reports/experiment_snapshot/baseline_summary.json`, `baseline_metadata.json`, `runtime_summary.json` | Snapshots of the inputs used to generate that report. |
| `reports/experiment_snapshot/provenance.json` | Original input paths and SHA-256 hashes for traceability; not a substitute for missing raw data. |

## 9. Repository and Research Attribution

| File | Purpose |
|---|---|
| [README.md](README.md) | Project overview, retained results, code map and entry point. |
| [.gitignore](.gitignore) | Keeps downloaded datasets, statement prompts, model weights, environments, large audit streams, caches and credentials out of Git. |
| [LICENSE.md](LICENSE.md) | Reserves rights in original project material; no open-source grant has been selected. Does not relicense external resources. |
| [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) | Acknowledges external models, CodeNet and software, and records licensing/redistribution boundaries. |
| [references.bib](references.bib) | Research citations for Qwen2.5-Coder and Project CodeNet. |

## What Is Not Implemented Yet

No file currently implements the planned GRPO training loop, joint reward or
token-length penalty. There is no trained 1.5B checkpoint or measured post-RL
improvement. The current evidence establishes observed optimisation headroom
and measurement tradeoffs; valid training/evaluation suites and a separate
1.5B baseline are prerequisites for the next phase.
