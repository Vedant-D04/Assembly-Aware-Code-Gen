# NYU source bundles

These are the launch archives for the recorded experiments. They preserve the
exact launcher and bundled helper versions used for transfer to NYU. Several
experiments use directories such as `human_rewrite_sft182_tools/` whose
contents were pinned in an earlier archive. The root-level Python files
continue to track ongoing development.

Check the archives with `shasum -a 256 -c SHA256SUMS` from this directory. On NYU,
extract into the project root or an isolated copy with the inputs and
environment named by the launcher. For a replay, inspect
`python3 -m zipfile -l ARCHIVE.zip` before extracting where files already exist.

- The historical 53453 generation launcher is in `nyu_qwen14b_grpo538.zip`.
  Job 64424 uses `nyu_qwen14b_grpo538_lr1e4.zip` and its own tool directory.
- For the rewrite jobs, `nyu_sft_full_human_rewrites.zip` provides the shared
  `human_rewrite_sft182_tools/` snapshot. The current comparison uses
  `nyu_rewrite_rl_calibration.zip` followed by
  `nyu_rewrite_greedy_calibration.zip` and the existing sampled-run artifacts.
- The 167-record training runs use the ordered SFT bundles and the audited
  excerpt map. `nyu_ordered167_validation.zip` contains the matched evaluation.

The data transfer and environment guides cover the external prerequisites.
[NYU transfer](../README_NYU_TRANSFER.md) · [GRPO environment](../README_GRPO_ENVIRONMENT.md)
