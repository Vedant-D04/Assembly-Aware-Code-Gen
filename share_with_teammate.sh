#!/bin/bash
# Give one teammate read-write access to this project's scratch tree, so they can run test jobs on their own CPU
# allowance against our files, and make a shared copy of the code for them to submit from.
# Run as vad6929, preferably from an OOD login shell (not Jupyter). Usage: bash share_with_teammate.sh NETID_OR_NUMERIC_UID
set -euo pipefail
cd -- "$(dirname -- "${BASH_SOURCE[0]}")"
t="${1:?Pass the teammate NetID}"
me=$(id -un)
[[ "$t" =~ ^[0-9]+$ ]] || id "$t" >/dev/null  # a numeric UID works even when the name does not resolve here
root="/scratch/$me"
w="$root/assembly-aware"
setfacl -m "u:$t:x" "$root"
echo "Granting $t read-write on $w (this can take a few minutes)"
setfacl -R -m "u:$t:rwX,u:$me:rwX" "$w"
# Default entries on every directory, so files created later by either user stay readable by both.
find "$w" -type d -exec setfacl -d -m "u:$t:rwX,u:$me:rwX,u::rwX,g::---,o::---" {} +
echo "Copying the code to $w/code-shared"
mkdir -p "$w/code-shared"
rsync -a --exclude logs/ --exclude .git/ --exclude __pycache__/ ./ "$w/code-shared/"
mkdir -p "$w/code-shared/logs"
setfacl -R -m "u:$t:rwX,u:$me:rwX" "$w/code-shared"
find "$w/code-shared" -type d -exec setfacl -d -m "u:$t:rwX,u:$me:rwX,u::rwX,g::---,o::---" {} +
getfacl -p "$w/sft/runs/expert-iter.UMQOh4" | grep "user:$t"
echo "Done. $t should now run: export SCRATCH=$root; cd $w/code-shared && bash submit_tests.sh RL_JOB DPO_JOB"
