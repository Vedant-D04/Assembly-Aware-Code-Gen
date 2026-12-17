#!/bin/bash
# Large-input tests with executed-instruction counts (valgrind) for every scored validation run.
# Chain: prepare (here, seconds) -> generate (2x A100, GPT-OSS-120B) -> build -> rescore -> summary (CPU).
# Usage (as vad6929): bash submit_scaletest.sh   (or GEN_JOB=<id> bash submit_scaletest.sh)
# CPU jobs use 16 CPUs / 16G: n2c48m24 rejects 32 CPUs or 32G+.
set -euo pipefail
cd -- "$(dirname -- "${BASH_SOURCE[0]}")"
unset SBATCH_EXPORT SBATCH_GET_USER_ENV SLURM_GET_USER_ENV SBATCH_HOLD SBATCH_DEPENDENCY
export SLURM_EXPORT_ENV=ALL
work="${SCRATCH:?}/assembly-aware"
exp="$work/sft/runs/expert-iter.UMQOh4"
out="$work/scaletest/v1"
test -d difftest_humans && test -d grpo_inputs && test -d "$work/difftest/human-agreement-v1"
test -r "$work/gptoss120b/vllm-openai-v0.15.1.sif"
runs=()
for r in scratch-base generic-base efficient-base dpo-scratch scratch-scratchdpo dpo-safe-scratch grpo-scratch \
         val-typical-base dpo-typical dpo-safe-typical grpo-typical statement-dpo-efficient; do
  if [[ -r "$exp/$r/bestof_summary.json" && -d "$exp/$r/scores" ]]; then runs+=("$exp/$r")
  else echo "skipping $r (no finished scores in $exp)" >&2; fi
done
(( ${#runs[@]} )) || { echo "no scored runs found" >&2; exit 1; }
mkdir -p logs "$out"
export PYTHONPATH="$PWD/difftest_tools:$PWD"
[[ -n "${GEN_JOB:-}" ]] || python3 scaletest_tools/scaletest.py prepare --out "$out" --dataset-root "$PWD/grpo_inputs" --runs "${runs[@]}"
k=--kill-on-invalid-dep=yes
sub() { local id; id=$(sbatch --parsable "$@"); [[ -n "$id" ]] || exit 1; echo "${id%%;*}"; }
# GEN_JOB=<id> reuses a generate job that is already queued or running.
if [[ -n "${GEN_JOB:-}" ]]; then g=$GEN_JOB; else g=$(sub nyu_scaletest_generate.sbatch "$out"); fi
b=$(sub $k --dependency=afterok:$g nyu_scaletest_cpu.sbatch build "$out")
r=$(sub $k --dependency=afterok:$b --time=08:00:00 nyu_scaletest_cpu.sbatch rescore "$out" "${runs[@]}")
s=$(sub $k --dependency=afterany:$r --time=00:20:00 --cpus-per-task=1 nyu_scaletest_cpu.sbatch summary "$out" "${runs[@]}")
echo "scaletest ($(id -un), ${#runs[@]} runs): generate $g, build $b, rescore $r, summary $s" | tee -a "$out/jobs.txt"
