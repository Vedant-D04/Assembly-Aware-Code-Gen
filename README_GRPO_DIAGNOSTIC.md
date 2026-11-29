# Reward diagnostic before GRPO training

No model weights are updated. This experiment samples 4 candidates for each
of 16 deterministic training problems, then evaluates them on the host using
the audited Red Hat GCC 11.5. The three failed human references are excluded.
The two phases are separate jobs so the generation GPU can be released before
CPU benchmarking. Existing model/cache/overlay installations are reused.

Extract `grpo_diagnostic_kit.zip` in the NYU project root. The tools go into
`grpo_tools/`; new batch files and this README go into the project root.
It includes the same `grpo_reference_preflight.py` and scorer used by the
successful 16-reference check. It does not overwrite the project-root
baseline helpers, existing data or overlay. It expects `nyu_run.sh` and the
already extracted `grpo_inputs/` folder to be present.

```bash
cd "$HOME/projects/Assembly-Aware-Code-Gen"
python3 -m zipfile -e grpo_diagnostic_kit.zip .
python3 grpo_tools/grpo_diagnostic.py preflight
mkdir -p logs
sbatch --export=ALL nyu_grpo_diagnostic_gpu.sbatch
```

Once the GPU job completes, check `data/grpo_diagnostic_v1/generation_summary.json`.
It must have `recorded: 64` and `remaining: 0`. Then submit:

```bash
sbatch --export=ALL nyu_grpo_diagnostic_cpu.sbatch
```

Do not submit duplicate jobs against the same output. Generation automatically
skips completed attempts (including failures); an interrupted attempt is rerun
from its fixed per-candidate seed. This is a sampling run, so it intentionally
uses temperature 0.8/top-p 0.95 rather than the baseline's greedy generation.
Maximum new tokens: 4096. The model revision is pinned to the handoff's SHA.
Run with default settings in both phases; changed generation settings/scripts
require a separate output directory. If generation is incomplete at wall-time,
resubmit the same GPU script before evaluating.

Watch logs using `tail -n 40 logs/grpo-diagnostic-gen-JOBID.out` or
`tail -n 40 logs/grpo-diagnostic-eval-JOBID.out`. Inspect jobs with `squeue` and
`sacct`. One/two hours are job limits, not measured duration estimates.

## Outputs

`data/grpo_diagnostic_v1/` contains:

- `run_meta.json`: cohort, hashes, prompt, generation settings and model revision.
- `generation_session_*.json`: GPU, host and installed package versions.
- `generation_summary.json`: recorded/remaining attempts and generation outcomes.
- `evaluation_meta.json`: host compiler and measurement protocol.
- `evaluation_summary.json`: all candidate outcomes, passing counts per problem,
  instruction-only diagnostic scores, time ratios and group score diversity.
- `problems/PID/candidate_NN/`: prompt, raw response, extracted source,
  `generation.json`, `evaluation.json`, and raw paired `measurements.json` for
  passing candidates.

Outputs and candidate prompts belong outside Git. Human source/sample hashes
and all three split lists are checked before either phase. Every passing
candidate is timed in random paired order with its human reference (3 warmups,
25 measured repetitions), on one CPU core. Both outputs are checked on every
repetition. Timing covers process startup, Python launch overhead, I/O and
scheduling; the bootstrap interval is within-run uncertainty, not proof of
equivalent runtimes or generalisation to larger inputs.

Sample passing is limited evidence of correctness. Generated tests listed in
the old index are never used. Compile errors and incorrect sample outputs are
retained, along with truncated and invalid responses. OOM/context/compile-timeout
outcomes remain separate from ordinary correctness failures.

The displayed score `1 + 0.5*tanh(log(I_human/I_candidate))` is an
instruction-only diagnostic for passing outputs, with -1 for definite output
or compilation failures. It deliberately omits the unresolved runtime gate.
Neither KL nor length penalties are applied in this experiment. These are not
final GRPO rewards and there is no optimizer or training implementation here.

Next: review sample-pass and group diversity, instruction changes and time
ratios. Calibrate a runtime allowance and inconclusive-timing policy, choose
the KL coefficient/training stack, and only then launch the training pilot.
