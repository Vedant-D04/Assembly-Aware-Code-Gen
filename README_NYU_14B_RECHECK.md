# Recheck saved Qwen14B against human runtime references

This CPU-only run reuses saved 14B solutions; it does not download or generate
with a model and does not train the 1.5B model.

The transferred snapshot has completed Jackal fastest-human searches for 182
of the 313 historically passing 14B problems. This run compares those saved
human references with the corresponding 14B solutions on NYU. Human references
were selected on Jackal: they are not claimed to be fastest on NYU. No new
search of the entire human submission pool is performed.

Upload/extract `transfers/nyu_qwen14b_recheck_kit.zip` into the NYU repository,
then run from a normal OOD terminal with `singularity` and `sbatch` available:

```bash
cd "$HOME/projects/Assembly-Aware-Code-Gen"
python3 -m zipfile -e nyu_qwen14b_recheck_kit.zip .
mkdir -p logs
sbatch --export=ALL nyu_qwen14b_recheck.sbatch
```

Four hours is a wall-time cap, not an estimated duration. The job ends when
finished. It requests no GPU. Each pair is compiled afresh using the existing
shared compiler flags and weights (default 1, multiply 3, divide 10).
Both solutions are checked against exactly the original first sample;
generated tests are excluded. Each is warmed up 3 times and measured 25 times
in randomized paired order on one allowed CPU core. Each problem runs in a
separate child process without a loaded GPU model.

Reports are saved in a new `data/nyu_reproduction/TIMESTAMP` directory.
`summary.json` updates after each pair, with remaining count, failures, per-pair
times/counts, and how often the human has lower time, count, or both. Per-pair
raw measurements and diagnostic logs are retained. Existing results are kept.
Do not submit duplicate jobs. This runner does not resume an interrupted run;
completed results remain available if its wall-time limit is reached.

Sample passing is not a guarantee of correctness on all valid inputs.
Reported timing differences are descriptive medians, not significance-confirmed
speedups. All conclusions concern this fixed original-sample suite and saved
reference cohort. Keep these results separate from Jackal timing results and
from the 1.5B before/after training evaluation.
