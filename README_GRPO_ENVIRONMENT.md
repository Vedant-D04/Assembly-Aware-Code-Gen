# Separate GRPO training environment

This setup reuses the shared CUDA image and clones the existing personal
baseline overlay to a different file before installing TRL, PEFT and Datasets.
The original baseline overlay and `nyu_run.sh` are not modified. No model is
downloaded by setup, and no GPU is requested.

Existing baseline overlay:
`/scratch/vad6929/assembly-aware/env/overlay-15GB-500K.ext3`

Separate GRPO overlay:
`/scratch/vad6929/assembly-aware/env/overlay-grpo.ext3`

Both expose `/ext3/envs/assembly-ai` internally, but they are independent files.
Keep the source baseline overlay read-only during the copy; do not run a
baseline package installation concurrently. Copying can consume roughly the
baseline's allocated disk space (historically 6.2 GB) plus new dependencies;
the overlay retains its 15 GB capacity. Current scratch availability and
personal quota have not been verified. The copy preserves sparse regions
and uses copy-on-write if the filesystem supports it.

Proposed version pins are in `requirements_grpo_pilot.txt`. TRL 0.23.1 declares
Accelerate >=1.4.0, Transformers >=4.56.1 and Datasets >=3.0.0; the preserved
Accelerate 1.10.1/Transformers 4.57.6 meet those minimums. PEFT 0.17.1 declares
Torch >=1.13.0. These metadata checks are not a demonstrated full training run.

Sources:
- https://github.com/huggingface/trl/blob/v0.23.1/setup.cfg
- https://github.com/huggingface/peft/blob/v0.17.1/setup.py
- https://github.com/huggingface/datasets/blob/3.6.0/setup.py

Upload/extract `grpo_environment_kit.zip` into the NYU project root, then:

```bash
mkdir -p logs
sbatch --export=ALL nyu_setup_grpo.sbatch
```

Watch `logs/grpo-env-setup-JOBID.out`. The setup runs `pip check`, imports the
training stack, builds a tiny randomly initialised Qwen2 model on CPU, wraps it
in LoRA and checks a real backward pass. It checks GRPO configuration support
without constructing a full trainer or downloading a checkpoint.

Setup records are saved under `/scratch/vad6929/assembly-aware/grpo/setup/`:
before-install freeze, resolved dependency freeze, source checksums and
`cpu_smoke.json`. These are installation/import checks, not proof of GPU
training compatibility. A one-step A100 training check is still required.

Later commands use `bash nyu_grpo_run.sh [--gpu] COMMAND...`; the original
`nyu_run.sh` still runs the unchanged baseline environment. Setup takes an
exclusive advisory lock on the GRPO overlay; this new launcher takes a shared
lock for read-only use. Existing baseline jobs use a different overlay.
