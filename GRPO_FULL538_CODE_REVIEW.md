# Final checkpoint source review — job 48213

Reviewed 2026-12-01 from the uploaded `full538-48213-final.zip`.
Archive SHA256: `adccbeb4c3ab9f75ec4c382450c394684bbd6d25b417f5620f5006870254c0c4`.
All 22 exported program-source hashes match their generation records. Counts
below match the saved results; they have not been independently recompiled
locally with the NYU compiler. This review does not execute or repair programs.

## What the eight reductions actually changed

| Problem | Base → trained weighted count | Reduction | Source-level observation |
|---|---:|---:|---|
| p03219 | 52 → 26 | 50.00% | Same fare arithmetic; removes `std::endl` |
| p02765 | 65 → 33 | 49.23% | Same rating formula/branches; removes `endl`, qualifies namespace |
| p03501 | 56 → 30 | 46.43% | Same minimum-fee calculation; conditional replaced with equivalent `std::min`, removes `endl` |
| p03631 | 75 → 43 | 42.67% | Same palindrome condition; removes `std::endl` |
| p02256 | 91 → 65 | 28.57% | Same Euclidean GCD loop; removes `endl` |
| p02812 | 94 → 70 | 25.53% | Same substring-counting loop; removes `std::endl` |
| p02836 | 322 → 278 | 13.66% | Removes redundant initial palindrome check and early return; mismatch-count loop already returns zero for palindromes; also removes `std::endl` |
| p03086 | 179 → 157 | 12.29% | Same substring enumeration; removes `std::endl` |

**All eight reduce counts. All eight remove `endl`. Seven retain the same
computational algorithm.** In six pairs the behavioral source change is output
handling, with only formatting/comments/namespace spelling otherwise changed.
p03501 also changes equivalent minimum-expression syntax. p02836 contains a
meaningful redundant-check removal; it does not change the linear complexity.

`std::endl` inserts a newline and flushes the stream, as specified in the
[C++ draft](https://eel.is/c++draft/ostream.manip). Removing it removes both
operations from those output expressions. The evaluator strips trailing
whitespace, so the missing newline is accepted by this protocol; exact-byte
output equivalence has not been established. This is an output/library-cost
simplification, not evidence of better core algorithms across these tasks.
The subsequent controlled compiler ablation is recorded below; it confirms
that simple output cleanup reproduces the full saving on seven pairs.

The correct description is: **the final model passed all original examples on
eight shared validation problems and generated lower static weighted counts in
all eight; most code changes concern output handling.** No runtime improvement,
general correctness or improvement over 14B is established.

## Correctness changes

**p00001 — real logic regression.** The trained version sorts the ten heights
in descending order, then prints indices 9, 8 and 7, i.e. the three smallest
entries. It should print indices 0, 1 and 2. Both original examples fail. Its
count falls 349 → 149, but this is an incorrect program and receives no
efficiency credit in the paired statistics.

**p03543 — compilation regression.** The trained version switches from string
digits to arithmetic involving `std::pow`, but includes only `<iostream>`.
The recorded compiler diagnostics say `pow` is not a member of `std`; the
needed `<cmath>` declaration is missing. No repaired result is substituted.
This review does not claim that adding the header proves full correctness.

**p03060 — genuine input-format fix.** The base interleaves value and cost
reads, while the stated input provides all values followed by all costs. The
trained version separates those reads and passes 3/3 originals instead of
1/3. Its exhaustive subset algorithm remains O(N·2^N); it has not learned the
available linear-time formulation of summing positive value-minus-cost terms.
This complexity observation is code analysis, not a measured runtime result.

## Next controlled check

Before another GPU run, compare four variants on the eight matched problems:

1. Original untrained output.
2. Untrained output with only `endl` removed.
3. Untrained output with `endl` replaced by `'\n'`, preserving line endings
   while avoiding the forced flush.
4. Original trained output.

`ablate_grpo_endl.py` uses the same audited NYU host compiler, flags and scorer,
requires both original counts to reproduce, and checks every variant on every
certified original example. It writes derivative copies in a new directory;
it never repairs or overwrites official model outputs. Its narrow rewrite is
restricted to these reviewed simple output statements, not arbitrary C++.

Upload the script to the NYU repository root, then run without GPU or sbatch:

```bash
cd "$HOME/projects/Assembly-Aware-Code-Gen"
python3 ablate_grpo_endl.py \
  --run /scratch/vad6929/assembly-aware/grpo/runs/full538-48213-r0 \
  --dataset-root grpo_inputs \
  --example-suite /scratch/vad6929/assembly-aware/grpo/original-examples-v2/manifest.json \
  --output /scratch/vad6929/assembly-aware/grpo/reviews/full538-48213-endl-ablation
```

Compare the trained count with the deterministic-cleanup count. This tests how
much remains beyond a trivial cleanup baseline. Residual percentages use the
cleaned-base denominator and must not be added to or subtracted directly from
the original percentages.

## Completed NYU compiler ablation

Recorded from user-pasted NYU output on 2026-12-01. Original base/trained counts
reproduced; all four variants passed every certified original example. No
official source or recorded model result was replaced.

| Problem | Raw base | Base without endl | Base with newline, no forced flush | Trained |
|---|---:|---:|---:|---:|
| p02256 | 91 | 65 | 70 | 65 |
| p02765 | 65 | 33 | 36 | 33 |
| p02812 | 94 | 70 | 75 | 70 |
| p02836 | 322 | 292 | 302 | 278 |
| p03086 | 179 | 157 | 162 | 157 |
| p03219 | 52 | 26 | 31 | 26 |
| p03501 | 56 | 30 | 35 | 30 |
| p03631 | 75 | 43 | 46 | 43 |

Seven trained programs have exactly the cleaned base count. Only p02836 has
additional savings: 292 → 278 (14 weighted instructions, 4.79%). Across eight
pairs, residual mean reduction is 0.60% and median is 0%. Preserving newlines
also saves instructions compared with endl, though it retains more than
removing both newline and flush. Do not equate its score with the no-newline
trained programs without accounting for that output difference.

The raw-base 33.55% mean reduction is real under the chosen scorer and checker,
but it is largely reproduced by deterministic output cleanup. The evidence
supports a simple output-cost pattern and one redundant-check removal, with
the already recorded correctness regressions. It does not establish a broad
efficiency improvement beyond cleanup or a runtime speedup.
