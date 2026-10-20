# Fastest observed human solution vs. Qwen

Default problem: `p02314` (coin change), which the Qwen14B baseline passed.
This is a CPU-only experiment; no model or GPU is loaded. It benchmarks every
unique submission for that problem marked `correct` in `data/asm_audit.jsonl`.
It does NOT select by the weighted instruction score or CodeNet timing metadata.

## Upload from your Mac

```bash
rsync -avz /Users/vedantdesai/Desktop/efficient_ai_project/{compare_fastest_human.py,benchmark_execution_time.py,valid_benchmark_inputs.py,step1c_weighted_asm.py,README_FASTEST_HUMAN.md} desabh@jackal.luddy.indiana.edu:~/Vedant-projects/efficient_ai_project/
```

## Run on the original server

```bash
cd ~/Vedant-projects/efficient_ai_project
nohup python3 -u compare_fastest_human.py --problem p02314 --resume \
  > data/fastest_human_p02314.log 2>&1 < /dev/null &
tail -f data/fastest_human_p02314.log
```

Default: 3 warmups, 10 measured runs per program/input. It prints the number of
human candidates before starting. Compilation and timing are sequential to
avoid competing benchmark workers. Searching all candidates may take a long
time. Ctrl+C stops a foreground run; committed candidate results are reused
with --resume. Do not change dependencies/helpers, repeats, tests, or source
files during a resumed experiment; hashes prevent mixed results.

For a quick pipeline smoke test, use `--limit 5 --output data/fastest_human_smoke`.
That selects only five candidate IDs and must NOT be reported as the fastest
solution from the full human pool. The full command above has no candidate limit.
Use --repeats 25 for more repeated measurements in a separate output directory.

## Exact comparison

1. Read the original audit, keep previously passing human submissions for this
   problem, and deduplicate by submission ID. Missing sources are counted.
2. Use the native public input plus the six constraint-checked coin-change
   cases with independently computed expected answers. Both programs receive
   identical inputs, compiler flags, limits, warmups, repetitions, and CPU core.
3. Compile each candidate with the original GCC version, target, and flags.
   Reject candidates that fail a valid case, crash, time out, or fail compilation.
4. Rank qualifying candidates by the **sum of per-input median wall times**.
   This explicitly gives one execution of each selected input equal weight;
   another input distribution or aggregation can produce a different winner.
   No 10% threshold, code-size preference, or instruction-count tie-break is used.
   An exact timing tie is resolved by submission ID for reproducibility.
5. Independently benchmark the saved Qwen source under the same protocol and
   compare its time and weighted static instruction count with the selected
   human winner. The assembly score is recalculated using the same scorer and
   weights from the baseline metadata, after validation succeeds.

Candidates (including the LLM) run in a seeded shuffled order. The process and
children are pinned to one allowed CPU core. Other server jobs may still contend
for that core; use a quiet/allocated core if possible (--cpu N). Compiler time
is excluded. Wall time includes startup, resource-limit setup, input/output,
and scheduling; child CPU time is recorded too. Per-input medians, MAD, and raw
timings allow inspection of variability. No CPU/disk/GPU offloading is involved.

The fastest of many noisy measurements can benefit from measurement noise.
Describe it as the **fastest observed qualifying human solution on this fixed
suite**, not the globally fastest solution. Confirm promising speedups with
repeat experiments and separate held-out valid inputs before making broad claims.
The script is a one-problem comparison, not an RL training pipeline.

## Output

`data/fastest_human_p02314/` contains:

- `summary.json`: search completeness, candidate/failure counts, fastest human
  ID, LLM validation status, runtime comparison, and weighted instruction gaps.
- `human_ranking.csv`: measured runtime ranks and instruction counts, plus
  rejected/missing candidates without a valid rank.
- `fastest_human.cpp`: a copy of the current fastest measured candidate.
- `human_results/*.json` and `llm_result.json`: individual results with per-input
  raw wall/child-CPU measurements and failures. Original source files stay intact.
- `inputs/`: independently generated valid inputs and expected outputs.
- `run_meta.json`: compiler, flags, weights, machine/core, input/source/helper
  fingerprints, seed, and measurement settings.

Partial reports can exist while the run is active. Only when `search_complete`
is true have all selected human candidates been attempted; check missing-source
and failure counts too. A full search is limited to the previously audited passing
pool, not every possible correct human program or a proven global optimum.

The runtime ratio is `LLM time / human time`; above 1 means human was faster.
The instruction gap is `LLM weighted count - fastest human weighted count`.
Negative means the LLM has a lower weighted score even if it runs slower.
Weighted percentage gap uses the LLM score as denominator. Report the two axes
separately; the selected fastest human need not have the lowest instruction count.

`--problem p02089` is also supported with its own valid generator and output
directory. Its saved LLM solution is known to fail the generated 64-bit-bound
case; the script will report that failure and will not claim a valid whole-suite
runtime comparison for it. Default p02314 is the intended starting case.
