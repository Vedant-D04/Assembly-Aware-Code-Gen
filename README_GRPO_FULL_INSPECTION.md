# Review full-run instruction savings and correctness regressions

The next step after job 48213 is to inspect the final checkpoint's eight matched
passing pairs, two lost passes (p00001, p03543) and new pass (p03060). Counts alone
do not show whether a change is a robust simplification, a different algorithm,
a formatting/library change or a sample-specific mistake.

Upload `inspect_grpo_full_run.py` into the NYU repository root. In the ordinary
host terminal, run:

```bash
cd "$HOME/projects/Assembly-Aware-Code-Gen"
python3 inspect_grpo_full_run.py \
  --run /scratch/vad6929/assembly-aware/grpo/runs/full538-48213-r0 \
  --dataset-root grpo_inputs \
  --example-suite /scratch/vad6929/assembly-aware/grpo/original-examples-v2/manifest.json \
  --output /scratch/vad6929/assembly-aware/grpo/reviews/full538-48213-final
```

No Slurm submission, GPU, model loading, compilation or new execution is
needed. The script uses only Python's standard library and reads saved data.
It writes a new review directory and zip; it never edits source runs or repairs
generated programs. Existing report paths are refused rather than overwritten.

The command prints the eight paired weighted counts and token counts, plus how
many pairs improved, stayed equal or worsened. It checks the recomputed means
and medians against saved statistics, verifies generated-source hashes and
includes failed-example input/output details and compiler diagnostics.

Download this output and attach it in the research chat for actual code review:

`/scratch/vad6929/assembly-aware/grpo/reviews/full538-48213-final.zip`

Contents include `inspection_summary.json`, `final/matched_counts.csv`,
`final/DETAILS.txt`, full base/trained sources and diffs, relevant statements,
generation/evaluation records and failed original example files. This data
package should stay out of Git; scripts and reviewed findings belong in Git.

To inspect all three checkpoints instead, use a new output directory and add:

```bash
--checkpoints step200 step400 final
```

Review the actual changes before choosing the next reward setting or training
method. Passing all original examples is still weaker than correctness on
unseen inputs. No runtime speedup follows from these static instruction counts.
