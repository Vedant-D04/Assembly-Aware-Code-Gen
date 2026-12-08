# Stronger correctness tests from agreeing human solutions

Status: prepared, not yet submitted (2026-12-08, Claude Code).

Original CodeNet examples are a weak correctness check. The p03131 rewrite passed all of them and is still wrong. This
tool adds generated tests whose expected outputs come from agreement between several independently accepted human
solutions. No test generator has to be correct for this to work.

## How it works

1. **select (Mac).** For each of the 647 training and validation problems, pick 6 accepted CodeNet C++ submissions at
   random (seed 42, code size up to 20 kB). The evaluation split is never touched. The output is
   `transfers/difftest_humans.zip`, which holds 3,882 sources plus `humans.json` with their SHA-256 hashes.
2. **build (NYU CPU, host GCC, outside Singularity).**
   - Compile each human with `g++ -std=c++17 -O3`. Keep only the humans that pass every audited original example
     in `original-examples-v2`.
   - Make 150 mutated inputs per problem from the original example inputs. Integers are nudged, resampled from the
     range seen at that position, or set to small boundary values. Letters and grid symbols are perturbed. Numbers
     that look like line or token counts and all separators are left alone.
   - Keep an input only when at least 3 humans all run cleanly and print the same output. Output comparison
     normalises whitespace and allows 1e-6 relative error on decimal tokens.
   - Inputs that break the problem's constraints usually make humans crash, time out or disagree, so they are
     dropped. Problems with several valid answers produce no agreement and therefore no tests; they are reported as
     `no_agreed_inputs` and are never guessed.
3. **rescore (NYU CPU).** Rerun saved candidate programs on the originals plus the generated tests. The report
   counts original-example passes that fail the new tests (`false_passes_original_only`). When `--prior` is given,
   it also lists earlier verified wins that the new tests reject.

Runs can be resumed. Each problem writes `problems/pXXXXX/result.json`, and a resubmitted build skips finished
problems. A rerun into the same folder with different settings is refused.

## Local check before shipping

The check ran on the container with GCC 13, against the statement examples rather than the audited suite.

- **12 problems, first version.** 9 got tests. The 3 that got none used comma-separated or mixed letter and digit
  inputs. Mutation was fixed to split numbers, letters and symbols inside tokens.
- **40 problems.** All 40 got tests, with a median of 76 tests per problem.
- **p03131 signed-shift rewrite** (wrong when `K < A - 1` and `B - A > 2`).
  - It passes all 3 original examples.
  - It fails generated input `1 3 12`, where it prints the wrong answer and the humans agree on `2`.
  - A corrected version and a human seed pass all 113 generated tests.
  - Given a prior that marked it as a verified win, the rescore lists it under `prior_verified_wins_failing_generated`.
- **Unit tests.** `test_difftest.py` covers output comparison, deterministic mutation, protected count tokens,
  separators and problem-ID parsing.

## NYU commands

Upload `nyu_difftest.zip` into `~/projects/Assembly-Aware-Code-Gen`, then in an ordinary host terminal:

```bash
cd "$HOME/projects/Assembly-Aware-Code-Gen"
python3 -m zipfile -e nyu_difftest.zip .
bash submit_difftest.sh
```

This submits a 16-CPU build on `n2c48m24`, then a dependent 1-CPU rescore. Output goes to
`$SCRATCH/assembly-aware/difftest/human-agreement-v1/`, and `jobs.txt` there records both job IDs.

```bash
out="$SCRATCH/assembly-aware/difftest/human-agreement-v1"
cat "$out/jobs.txt"
squeue -u "$(id -un)" -o "%.10i %.20j %.10T %.10M %R"
tail -n 30 logs/difftest-build-*.out logs/difftest-rescore-*.out
```

Results to send back:

- `$out/manifest.json`: the `status_counts`, `by_split` and `rejected_inputs` blocks.
- `$out/rescore-calibration-samples.json`: the `summary` block.
- `$out/rescore-greedy-check.*.json`: the `summary` block.

To rescore other saved programs later, for example the ordered-167 validation outputs:

```bash
python3 -u difftest_tools/difftest.py rescore --tests "$out" \
  --candidates RUN_DIR --glob '**/solution.cpp' --output "$out/rescore-NAME.json"
```

## Limits

- Mutated inputs come from the small original examples, so they test edge cases and logic, not performance at
  maximum constraints.
- Agreement filters out most invalid inputs, but not all. Humans can agree on an input that breaks a constraint (for
  example `K = 0` when `K ≥ 1`), and a candidate that differs only there would be marked wrong. Report the first
  failing input with any claim, and look at a sample by hand before using these tests as an RL reward.
- Humans are compiled with `-O3` like the scorer. Undefined behaviour can still make humans disagree, and those inputs
  are dropped.
