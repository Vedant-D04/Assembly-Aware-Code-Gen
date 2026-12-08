# Full Qwen2.5-Coder-14B supervised fine-tuning

The 14B model passed all original examples on at least one attempt for 12 of
20 problems in the four-sample comparison. The 1.5B model did so on 5 of 20
before SFT and 2 of 20 after SFT. This run tests whether SFT improves
the 14B model's own validation pass rate.

- Base model: `Qwen/Qwen2.5-Coder-14B-Instruct` at `aedcc2d42b622764e023cf882b6652e646b95671`.
- Training: all 538 eligible training problems, with one audited accepted C++
  solution per problem. Three epochs give 1,614 exposures and 405 optimizer
  updates with the existing batch and accumulation settings.
- Model input and loss: full problem statement, full human solution as
  the supervised target, assistant-only cross entropy, no truncation.
- Hardware: one A100 40 GB with BF16 LoRA and gradient checkpointing. The
  14B checkpoint has run inference on that GPU. Its SFT memory use is
  unverified.
- Validation: the original 14B checkpoint and each epoch checkpoint generate
  one solution per problem on the same 100 validation problems. Validation
  requires passing every available original example. The held-out evaluation
  split stays reserved.

Upload `nyu_qwen14b_sft.zip` to the NYU project directory and submit from a
host terminal. The job reuses the existing GRPO overlay and audit inputs.

```bash
cd "$HOME/projects/Assembly-Aware-Code-Gen" &&
python3 -m zipfile -e nyu_qwen14b_sft.zip . &&
mkdir -p logs &&
env -u SBATCH_EXPORT -u SBATCH_GET_USER_ENV -u SLURM_GET_USER_ENV \
  SLURM_EXPORT_ENV=ALL sbatch --export=ALL nyu_qwen14b_sft.sbatch
```

Replace `JOBID` with the returned number.

```bash
squeue -j JOBID
tail -F "$HOME/projects/Assembly-Aware-Code-Gen/logs/qwen14b-sft538-JOBID.out"
```

For a job with zero restarts, checkpoints and training coverage are under
`/scratch/vad6929/assembly-aware/sft/runs/qwen14b-human538-JOBID-r0/training/`.
The validation comparison is at
`validation_checkpoints/sft_comparison_summary.json` beneath that run directory.
Use validation pass rate to decide whether an SFT checkpoint is a better
starting point for subsequent GRPO.
