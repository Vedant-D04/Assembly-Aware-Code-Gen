# Qwen14B compilation failure analysis and results after repair

Original 746-problem result: 313 correct (41.96%), 373 compiled but failed one
or more tests, and 60 compilation failures. Compilation failures account for
60/433 = 13.86% of unsuccessful attempts, so they are not the majority of failures.

`step3_qwen14b_repairs.py` inspects the saved baseline and prepares conservative
repairs for 51 of the 60 compilation failures. Thirty-two candidates need only
standard-library headers. Other changes supply recursive-lambda/forward
declarations, disambiguate names, fix an explicit mixed-integer min/max call,
use aggregate initialization valid in C++17, fix misplaced parentheses, or use
a string container for row-wise string input. Some involve typing/declarations,
not merely punctuation; review the exact diffs before interpreting results.

Nine cases are left unresolved because they need new algorithmic helpers,
missing state, or ambiguous data-flow changes. No model is called, no new
algorithm is written, and original problem sources/results are never modified.
Compiling after repair is not counted as correctness without passing all tests.

## Upload from your Mac

```bash
rsync -avz /Users/vedantdesai/Desktop/efficient_ai_project/{step3_qwen14b_repairs.py,README_QWEN14B_REPAIRS.md} desabh@jackal.luddy.indiana.edu:~/Vedant-projects/efficient_ai_project/
```

The original `step2_qwen14b_baseline.py`, `step1c_weighted_asm.py`, full
`data/qwen14b_baseline/`, prepared problem index, and test files must remain
available on the server. No GPU or model dependencies are required. The evaluator
imports model libraries only in its own main function, which is not called.

## Prepare and review, without running programs

```bash
python3 step3_qwen14b_repairs.py --prepare-only
```

This writes `data/qwen14b_repairs/summary.json`, `compilation_failures.csv`, and
one `plan.json` per compilation failure. Candidates also get separate repaired
`solution.cpp` files and `repair.diff`. The generated sources are copies.
The original 313 passing solutions and 373 test failures are not regenerated.

## Compile and retest on the server

```bash
nohup python3 -u step3_qwen14b_repairs.py --workers 4 \
  > data/qwen14b_repairs_run.log 2>&1 < /dev/null &
tail -f data/qwen14b_repairs_run.log
```

This uses four CPU workers. Every changed candidate is compiled and tested with
the original evaluator and resource limits. Original GCC version, target,
flags, problem index, test-file hashes, and scoring function must match. The
weighted score is calculated only if every test passes. Failed retests also
remain recorded. Completed repair results are skipped on rerun, and an output
lock prevents concurrent runs. Hashes prevent stale results being mixed with
changed repair code or baseline inputs; use a different --output for a new
repair experiment. Generated program resource limits are not security isolation.

## Interpret the report

- `original_status_counts`: the untouched baseline breakdown.
- `test_failure_problem_counts_overlapping`: how many originally compiled
  failures have wrong answers, runtime errors, or timeouts. A problem can appear
  in multiple categories; these counts must not be added together.
- `repair_candidates`: copies with proposed mechanical changes, not proven fixes.
- `repair_attempts_completed`: candidates with committed retest results.
- `compile_errors_resolved`: candidates that compile and link after repair,
  including those whose logic still fails tests.
- `new_correct_after_repair`: repaired candidates that pass the entire suite.
- `correct_total_after_tested_repairs` and its percentage: original 313 correct
  plus these new passing cases, with all 746 original attempts as denominator.
- `original_correct_efficiency` and `after_repair_correct_efficiency`: headroom
  statistics among passing programs before and after the tested repairs.

Only committed test results count toward improvement. Keep this experiment
labeled "results after mechanical repair"; it is not the model's original
one-attempt performance or an RL result. Even if all 60 compilation failures
became correct, the ceiling from these repairs alone is 373/746 = 50.00%.
The known malformed generated tests remain an evaluation limitation and should
be corrected before reward-based training; this comparison intentionally keeps
the original suite to avoid mixing a test-suite change with a repair change.

Local checks on macOS can check syntax for portable-header sources, but only
the original Linux/GCC server can establish comparable compilation, test, and
weighted-instruction results. This script does not claim a repair succeeds
until its retest is recorded.
