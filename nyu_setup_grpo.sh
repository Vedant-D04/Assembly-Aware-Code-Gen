#!/bin/bash
# Clone the baseline overlay, then install only inside the separate GRPO copy.
set -euo pipefail
project=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)
scratch=${SCRATCH:-/scratch/$(id -un)}
work="$scratch/assembly-aware"
source_overlay="$work/env/overlay-15GB-500K.ext3"
grpo_overlay="$work/env/overlay-grpo.ext3"
image=/share/apps/images/cuda12.6.3-cudnn9.5.1-ubuntu22.04.5.sif
[[ -f "$source_overlay" && -f "$image" ]] || { echo "Existing baseline overlay or image missing" >&2; exit 1; }
mkdir -p "$work/grpo/setup" "$work/grpo/tmp" "$work/cache/pip"
# Serialise our setup and future launchers against writable overlay access.
exec 9>"$work/env/overlay-grpo.lock"
flock -n -x 9 || { echo "GRPO overlay already in use; wait for that job" >&2; exit 1; }
touch "$work/grpo/setup/INCOMPLETE"
df -h "$scratch"
if [[ ! -e "$grpo_overlay" ]]; then
    echo "Copying baseline overlay to a separate GRPO overlay; the original is not mounted writable"
    temporary_overlay=$(mktemp "$work/env/overlay-grpo-copy.XXXXXX")
    trap 'rm -f -- "$temporary_overlay"' EXIT
    cp --reflink=auto --sparse=always -- "$source_overlay" "$temporary_overlay"
    mv -T -- "$temporary_overlay" "$grpo_overlay"
    trap - EXIT
else
    echo "Reusing existing GRPO overlay; baseline overlay remains untouched"
fi

singularity exec --cleanenv \
    --bind "$scratch:$scratch" --bind "$HOME:$HOME" \
    --overlay "$grpo_overlay:rw" "$image" \
    /bin/bash -c '
        set -euo pipefail
        work=$1
        project=$2
        source /ext3/miniforge3/etc/profile.d/conda.sh
        conda activate /ext3/envs/assembly-ai
        export PYTHONNOUSERSITE=1
        export TOKENIZERS_PARALLELISM=false
        export PIP_CACHE_DIR="$work/cache/pip"
        export TMPDIR="$work/grpo/tmp"
        cd "$project"
        echo "Inside GRPO overlay (same internal env path, separate backing file)"
        df -h /ext3
        python -c "from importlib.metadata import version; assert version(\"torch\") == \"2.5.1+cu121\", \"Unexpected Torch build\""
        python -m pip freeze > "$work/grpo/setup/before-install.txt"
        python -m pip install --upgrade-strategy only-if-needed -r requirements_grpo_pilot.txt
        python -m pip check
        python -u check_grpo_environment.py --output "$work/grpo/setup/cpu_smoke.json"
        python -m pip freeze > "$work/grpo/setup/requirements-resolved.txt"
        sha256sum requirements_grpo_pilot.txt check_grpo_environment.py > "$work/grpo/setup/setup-inputs.sha256"
        df -h /ext3
    ' grpo-setup "$work" "$project"
rm -- "$work/grpo/setup/INCOMPLETE"
echo "Setup complete: $grpo_overlay"
echo "Validation: $work/grpo/setup/cpu_smoke.json"
