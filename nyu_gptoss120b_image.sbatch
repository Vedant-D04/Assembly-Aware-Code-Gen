#!/bin/bash
#SBATCH --job-name=gptoss120b-image
#SBATCH --account=csci_ga_3033-2026fa
#SBATCH --partition=n2c48m24
#SBATCH --cpus-per-task=8
#SBATCH --mem=24G
#SBATCH --time=03:00:00
#SBATCH --output=logs/gptoss120b-image-%j.out
set -euo pipefail
umask 077

work="${SCRATCH:-/scratch/$(id -un)}/assembly-aware/gptoss120b"
export SINGULARITY_CACHEDIR="$work/cache/singularity"
mkdir -p "$SINGULARITY_CACHEDIR" "$work/tmp"
exec 9>"$work/image.lock"
flock -n 9 || { echo "Another job is preparing the same image"; exit 1; }

image="$work/vllm-openai-v0.15.1.sif"
if [[ -s "$image" ]]; then
    echo "Reusing $image"
    exit 0
fi

temp_root="${SLURM_TMPDIR:-/tmp}"
if [[ ! -d "$temp_root" || ! -w "$temp_root" ]]; then
    temp_root="$work/tmp"
fi
available=$(df -PB1 "$temp_root" | awk 'NR == 2 {print $4}')
if (( available < 30 * 1024 * 1024 * 1024 )); then
    temp_root="$work/tmp"
fi
export SINGULARITY_TMPDIR
SINGULARITY_TMPDIR=$(mktemp -d "$temp_root/gptoss120b-image.XXXXXX")
staging="$work/vllm-openai-v0.15.1-cpu-$SLURM_JOB_ID.sif"
trap 'rm -f -- "$staging"; rm -rf -- "$SINGULARITY_TMPDIR"' EXIT
echo "Container build workspace: $SINGULARITY_TMPDIR"
df -h "$SINGULARITY_TMPDIR" "$work"
singularity pull "$staging" docker://vllm/vllm-openai:v0.15.1
singularity inspect "$staging" >/dev/null
mv -- "$staging" "$image"
echo "Container ready: $image"
