# Qwen 1.5B comparative analysis

Common original-sample-correct cohort: **11** problems.
Human references minimize weighted static assembly score; they are not necessarily fastest.

| Method | Selected | Completed | Correct | Correct / completed |
|---|---:|---:|---:|---:|
| standard | 100 | 100 | 20 | 20.0% |
| assembly_aware | 100 | 100 | 13 | 13.0% |
| iterative | 100 | 100 | 25 | 25.0% |

## Assembly and generation cost

Assembly statistics use the common original-sample-correct cohort. Token medians use all completed problems.
Iterative costs include iteration zero (the standard call); do not add them to standard totals.

| Method | Median static score | Median reduction vs standard (%) | Median generated tokens |
|---|---:|---:|---:|
| standard | 94.00 | 0.00 | 337.50 |
| assembly_aware | 125.00 | 0.00 | 366.00 |
| iterative | 94.00 | 0.00 | 1251.50 |

## Iteration budgets

Scores below are medians among public-correct solutions at each budget; cohorts can differ.

| Budget | Available | Public correct | Median public-correct score | Median generated tokens |
|---:|---:|---:|---:|---:|
| 0 | 100 | 20 | 165.00 | 337.50 |
| 1 | 100 | 23 | 247.00 | 631.50 |
| 2 | 100 | 25 | 179.00 | 929.50 |
| 3 | 100 | 25 | 179.00 | 1251.50 |

## Runtime

Common successful benchmarks across available methods: **11** of 11 selected.

| Method | Successful | Failed | Common-cohort median wall ms |
|---|---:|---:|---:|
| standard | 11 | 0 | 4.46 |
| assembly_aware | 11 | 0 | 4.40 |
| iterative | 11 | 0 | 4.41 |

Pairwise-vs-standard cohorts and per-method correct-only counts are separately labelled in `analysis.json`; their cohorts can differ.
See `analysis.json` and `per_problem.csv` for counts, exclusions, matched reductions and costs.
Iteration budgets use public tests only; intermediate held-out correctness was not evaluated.
Runtime results, if present, are separately executed and are not directly paired timing experiments.
Native samples may be unrepresentative and process startup or scheduling may dominate.
Existing generated correctness tests have known validity concerns.

## Availability
- Dataset split_manifest_sha256: verified
- Dataset original_index_sha256: verified
- Dataset human_references_sha256: verified
- Dataset audit_metadata_sha256: verified
- Dataset tests_sha256: verified

## Plots
- [correctness.png](correctness.png)
- [assembly_reduction.png](assembly_reduction.png)
- [generated_tokens.png](generated_tokens.png)
- [runtime.png](runtime.png)
- [assembly_vs_runtime.png](assembly_vs_runtime.png)
- [iteration_assembly.png](iteration_assembly.png)
- [iteration_tokens.png](iteration_tokens.png)
