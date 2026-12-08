# Execution-time comparison for one passing problem

`benchmark_execution_time.py` uses Python's standard library and the local
`step1c_weighted_asm.py` scorer. By default it requires the original baseline's
Linux/GNU GCC toolchain; no GPU or model loading is needed.

## Fresh Measurement on NYU

For a small multi-problem smoke test, upload `reproduce_nyu_sample.py` alongside
the updated benchmark and run:

```bash
python reproduce_nyu_sample.py --count 10 --seed 42
```

This samples ten complete source pairs from the historically passing Qwen14B
cohort, uses only each original sample and launches the single-problem benchmark
sequentially on one allowed CPU. It saves a new `data/nyu_reproduction/TIMESTAMP/`
directory with per-problem measurements, logs, an incrementally updated aggregate
summary and configuration/source hashes. No GPU is required. It is not a
reproduction of the full fastest-human search, nor a new all-problem correctness
evaluation. Time differences are descriptive medians, not significance claims.
The default uses 3 warmups and 25 repeats. Failure logs are retained, and failed
pairs are excluded from numerical comparison summaries. Existing runs are not
overwritten or resumed; a repeated command creates a separate experiment.

Use the existing container and extracted transfer package, then run:

```bash
python benchmark_execution_time.py --problem p00020 --new-platform
```

`--new-platform` explicitly permits the new compiler build, while preserving
the compiler flags and shared weighting protocol. Both source files are
recompiled, instruction counts are recalculated from the newly generated
assembly, and times are measured on the current machine. Historical Jackal
counts/toolchain remain separately labelled in the summary. Each run creates
a new output directory; original results are not overwritten.

The default uses only the first public test: the original dataset sample.
Do not add `--all-tests` or `--generated-valid` for the original-only study.
The human reference is selected by the original minimum weighted count,
not the fastest human on Jackal or NYU. This is a smoke test of transferred
sources and the new environment, not a new global human search or an exact
reproduction of Jackal milliseconds. Keep old/new platform reports separate.

Only the saved historically passing Qwen outputs are considered by this
benchmark. It does not regenerate Qwen outputs or establish a new overall
sample-only pass rate for all problems.

## Upload from your Mac

```bash
rsync -avz /Users/vedantdesai/Desktop/efficient_ai_project/{benchmark_execution_time.py,valid_benchmark_inputs.py,README_EXECUTION_TIME.md} desabh@jackal.luddy.indiana.edu:~/Vedant-projects/efficient_ai_project/
```

## Run on the server

```bash
cd ~/Vedant-projects/efficient_ai_project
python3 -u benchmark_execution_time.py
```

It selects an LLM solution marked correct in `data/qwen14b_baseline/` for which
both sources and the original public input exist. Among those, it picks the
largest native input file to reduce the chance of timing a trivial tiny example.
This is a deliberate case study, not an unbiased estimate across all problems.
The selected ID is printed. The human source is the exact submission recorded
as the lowest weighted instruction score for that same problem; it is not
necessarily the fastest human solution.

To select a particular passing problem:

```bash
python3 -u benchmark_execution_time.py --problem p00101 --warmups 3 --repeats 25
```

Use `--baseline data/qwen32b_baseline` for a passing 32B result. Each invocation
writes a new directory under `data/runtime_benchmarks/`, preserving earlier runs.
The original baseline sources and scores are never changed.

## Valid inputs for both static-score directions

The new generators support these two cases from the 14B baseline:

- `p02314` (coin change): human score 74, Qwen 213; human has lower static cost.
- `p02089` (AddMulSubDiv): human score 311, Qwen 229; Qwen has lower static cost.

Run both sequentially on the server:

```bash
for problem in p02314 p02089; do
    python3 -u benchmark_execution_time.py --problem "$problem" \
      --generated-valid --warmups 3 --repeats 10
done
```

Each run includes the original native input plus new valid cases. It creates a
separate report directory with saved inputs, expected outputs, and `cases.json`.
No generic token mutations are used. Generation is restricted to these two
problems because other problems require their own validators and answer oracles.
Static-cost direction is not a prediction of the runtime winner.

For coin change, six generated cases cover a non-greedy example, medium size,
the maximum target 50,000, and one/dense/sparse sets of up to 20 distinct coin
denominations. Every set includes 1 and stays within the denomination limit.
Expected answers use a Python breadth-first shortest-path search.

For AddMulSubDiv, seven generated cases cover mixed-sign values and queries,
negative division truncating toward zero, 200,000 array elements, 200,000 queries,
a balanced 20,000-by-20,000 workload, and permitted 64-bit output bounds. Every
query parameter, array size, and initial element is checked against the actual
statement. Exact Python integer simulation checks every intermediate value for
each distinct original array value, rejecting any signed-64-bit overflow. This
also computes expected answers independently of both compiled solutions.

The sizes and repeated-value distributions are intentional performance case
studies, not a representative distribution of all valid inputs. Repeated
elements allow independent answer computation without an expensive N-by-Q
Python simulation; the full N elements still go into both C++ programs.

**A solution that passed the original suite can fail a new valid input.** In
particular, the saved p02089 Qwen source uses 32-bit `int` for L/R even though
the statement allows 64-bit bounds. This generator deliberately covers that
constraint. Both programs are independently checked before timing each case.
Wrong answers, crashes, or timeouts are saved under `failures` in `summary.json`,
with expected/actual output when available. Those inputs get no timing ratio.
The script proceeds to other cases; failed repeated measurements discard all
timings for that case. Original baseline pass/fail records remain untouched.

## Method

Both programs are compiled to assembly with the original baseline flags
(`-std=c++17 -O3 -fno-asynchronous-unwind-tables`) and linked from that assembly.
Compiler version, target, flags, and problem-index hash must match the baseline.
Compilation time is excluded from the runtime measurements.

The default uses only the original native public input, avoiding the known
malformed generated tests. Use `--all-tests` explicitly to include the available
generated public/private tests; invalid inputs can make that comparison misleading.
Actual input/expected-output hashes and source hashes are recorded in the report.
This measures these specific inputs, not general performance over all valid inputs.

The script pins itself and child programs to one allowed CPU core (the first
allowed core by default, or `--cpu N`). It performs three discarded warmups per
program/input, then 25 recorded runs of each. Human and LLM run order is shuffled
within every pair using a fixed seed. Each timed execution is a fresh process.
Every output, including initial validation, warmups, and repeated runs, is checked
against the same expected result. A mismatch, timeout, or crash invalidates that
case's timing comparison; compilation failure aborts the run.
CPU/memory limits match the original evaluator; they are not security isolation.

## Results

`measurements.csv` contains raw per-run wall time and child-process CPU time in
milliseconds. `summary.json` contains medians and median absolute deviations
(MAD), source/input/compiler/machine metadata, and per-input wall/CPU time ratios.

- Wall time includes program startup, I/O, process launching, resource-limit
  setup, scheduling delays, and the program's computation. It excludes source
  compilation and the parent-side output verification after execution.
- Child CPU time is the child user plus system CPU time reported by the OS;
  it excludes the parent Python harness, but still includes process startup and
  child-side resource-limit setup, not solely time inside C++ main.
- LLM/human wall-time ratio above 1 means human was faster in this measurement;
  below 1 means LLM was faster. With multiple tests the ratio uses the sum of
  per-test median wall times, not a mean of speedup percentages.
- Static assembly-cost savings need not imply runtime savings. Code can execute
  more or fewer loop iterations, use library routines, or have different memory
  behavior despite a smaller static instruction count.

For millisecond-scale or shorter programs, startup costs and scheduling noise
may dominate. Warmups and repeated medians reduce variability but do not remove
it. The script flags sub-millisecond child CPU observations. Avoid treating small
timing differences as strong evidence of algorithmic speedups. CPU affinity does
not reserve that core; other jobs can still contend for it. Use a quiet server
period or an allocated core and inspect variability in the report.
