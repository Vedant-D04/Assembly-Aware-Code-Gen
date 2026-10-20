# Ten-problem native-input timing and instruction tradeoff pilot

Goal: find human candidates very close to the fastest observed time that use
substantially fewer weighted instructions. The pilot reports the tradeoffs; it
does not replace your goal with "always select the absolute fastest" and does
not invent a percentage defining close or substantial.

## Upload from your Mac

```bash
rsync -avz /Users/vedantdesai/Desktop/efficient_ai_project/{pilot_native_tradeoffs.py,compare_fastest_human.py,benchmark_execution_time.py,valid_benchmark_inputs.py,step1c_weighted_asm.py,README_NATIVE_TRADEOFF_PILOT.md} desabh@jackal.luddy.indiana.edu:~/Vedant-projects/efficient_ai_project/
```

## Run on the server

Use the original Linux/GCC environment and data. No GPU/model loading is needed.

```bash
cd ~/Vedant-projects/efficient_ai_project
nohup python3 -u pilot_native_tradeoffs.py --count 10 --seed 42 --resume \
  > data/native_tradeoff_pilot.log 2>&1 < /dev/null &
tail -f data/native_tradeoff_pilot.log
```

Ten problems are reproducibly sampled from the Qwen14B baseline's passing
problems. Each uses only its first original native public input/output pair,
not the fuzzed/generated tests. This pilot checks whether those sample inputs
reveal useful timing differences; it does not establish behavior on large inputs
or general correctness for all valid inputs. The input byte count is printed.

All unique audited passing human candidates for each selected problem are
compiled and checked on that native input. There is no hidden candidate cap or
speed tolerance. Searching every human pool can take hours: although timing
uses one input instead of seven, source compilation still happens for every
candidate. The ten searches run sequentially on one allowed CPU core. Completed
candidate results are checkpointed; --resume reuses them. Input/source/helper
fingerprints and a lock protect consistency. Do not run competing CPU benchmarks
on the same core; --cpu N selects a different core allowed by your allocation.

Default measurement: 3 warmups and 10 timed executions, with output checks.
Qwen is measured first for prompt visibility in the log. Human order is shuffled
with the seed. The fastest observed human is then independently compared with
Qwen using 25 interleaved pairs on the same core. This confirmation helps assess
whether a human/Qwen difference persists beyond the candidate search. It does
not directly confirm every lower-instruction alternative against the fastest;
promising alternatives should receive their own paired confirmation afterward.

## Output

`data/native_tradeoff_pilot/summary.json` contains results for completed problems.
Each `data/native_tradeoff_pilot/pXXXXX/` directory contains:

- `summary.json`: fastest observed human, Qwen timing/count, the closest
  lower-instruction option, and progressively lower-count options ordered by
  time. No final near-fast compact baseline is automatically selected.
- `tradeoffs.csv`: every passing human candidate with its time, weighted count,
  explicit time penalty versus fastest, and instruction reduction versus fastest
  and Qwen. Failed/missing candidates are counted separately in the summary.
- `human_results/` and `llm_result.json`: full raw timing, median wall/child CPU,
  median absolute deviation, static count, and validation records.
- `paired_confirmation.json`: interleaved fastest-human/Qwen raw measurements,
  median difference, and an approximate 95% paired bootstrap interval. Direction
  is human_faster, llm_faster, or unclear when the interval includes zero.

For the human alternatives the reported quantities are:

```text
time penalty = 100 * (candidate time - fastest time) / fastest time
weighted reduction = 100 * (fastest count - candidate count) / fastest count
```

The progressively lower-count list skips later programs that provide no further
instruction reduction compared with earlier, faster listed programs. All passing
candidates remain in the CSV. This is a readable list of measured alternatives,
not a preselected tolerance or a guarantee that a small timing gap is reproducible.

For example, 19.031 ms / 187 versus 18.787 ms / 214 would be reported as about
1.30% more time and 12.62% fewer weighted instructions. You can judge that
tradeoff from the results rather than having the script assume a 10% rule.

Wall timing includes process startup, resource-limit setup, I/O, and scheduling;
CPU timing excludes parent Python work but includes child startup/setup. On small
native samples, those costs can dominate algorithm work. The bootstrap interval
describes within-run uncertainty on this input; it is not a multiple-search
adjustment or proof that the same ranking holds on other inputs or machines.
Weighted assembly count is a static heuristic and is reported separately from
execution time. Original Qwen/human baseline files and earlier benchmark reports
are not modified. No new random input generation is performed by this pilot.
