#!/bin/bash
# Back up what matters before the HPC account expires (12/31): every LoRA adapter (with its metadata), every
# run's summaries and scores, the scale tests (inputs excluded: they are large and can be regenerated), and the
# MultiPL-E benchmark. Writes ~/backup-assembly-aware-DATE.tgz in $HOME (off /scratch); download it with the OOD
# file manager. Usage (as vad6929): bash backup_results.sh        (prints sizes first, then packs)
set -euo pipefail
work="${SCRATCH:?}/assembly-aware"
cd "$work"
list=$(mktemp)
{
  find sft/runs -path '*/training/adapter' -type d
  find sft/runs -path '*/training/*' -maxdepth 6 \( -name 'sft_metadata.json' -o -name 'train_log.jsonl' \
       -o -name 'groups.json' -o -name 'pairs*.json' \)
  find sft/runs -maxdepth 6 \( -name '*summary*.json' -o -name 'jobs.txt' -o -name 'prepared.json' -o -name 'plan.json' \)
  find sft/runs -maxdepth 6 -type d \( -name scores -o -name greedy -o -name samples \)
  find scaletest -maxdepth 2 \( -name '*.json' -o -name 'jobs.txt' \)
  find scaletest -maxdepth 2 -type d \( -name rescore -o -name generators -o -name 'pool*' -o -name 'rl-round*' -o -name 'rl-speed-round*' \
       -o -name 'profile-*' \)
  find bench -maxdepth 2 \( -name '*.json' -o -name 'jobs.txt' \)
  find bench -maxdepth 2 -type d \( -name gen -o -name drivers -o -name 'scores*' \)
} 2>/dev/null | sort -u > "$list"
echo "Items: $(wc -l < "$list")"
du -csh $(cat "$list") 2>/dev/null | tail -1
echo "Home quota:"; (myquota 2>/dev/null || quota -s 2>/dev/null || true) | head -8
read -r -p "Pack into \$HOME? [y/N] " ok
[[ "$ok" == y ]] || { echo "Nothing written."; exit 0; }
out="$HOME/backup-assembly-aware-$(date +%Y%m%d).tgz"
tar czf "$out" -T "$list"
ls -lh "$out"
