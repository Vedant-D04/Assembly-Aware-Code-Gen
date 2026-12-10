"""Per-problem real wins: verified humans vs model arms on the same seeds. Usage (from bestof_tools/):
   python3 head_to_head.py HUMANS_PARENT label=BESTOF_RUN [label=BESTOF_RUN ...]"""
import json, sys, glob, statistics
sys.path.insert(0, '.')
import dpo
runs = dict(a.split('=', 1) for a in sys.argv[2:])  # label=bestof_run
humans = {json.load(open(f))['problem_id']: json.load(open(f)) for f in glob.glob(sys.argv[1] + '/humans/*.json')}
def best(cands):
    w = [c for c in cands if dpo.is_real_win(c)]
    return min((c['weighted_count'] for c in w), default=None)
rows = []
for pid, h in sorted(humans.items()):
    row = {'pid': pid, 'seed': h['seed_count'], 'human': best(h['candidates'])}
    for label, run in runs.items():
        s = json.load(open(f'{run}/scores/{pid}.json'))['candidates']
        row[f'{label}_greedy'], row[f'{label}_bo8'] = best(s[:1]), best(s[1:])
    rows.append(row)
cols = [k for k in rows[0] if k not in ('pid', 'seed')]
print('pid      seed  ' + '  '.join(f'{c:>12}' for c in cols))
for r in rows:
    if any(r[c] is not None for c in cols):
        print(f"{r['pid']} {r['seed']:6.0f}  " + '  '.join(f"{'-' if r[c] is None else int(r[c]):>12}" for c in cols))
print()
H = {r['pid'] for r in rows if r['human'] is not None}
print(f'problems {len(rows)}; human real win on {len(H)}')
for c in cols[1:]:
    M = {r['pid'] for r in rows if r[c] is not None}
    both = M & H
    beat = sum(1 for r in rows if r['pid'] in both and r[c] <= r['human'])
    red = [100 * (r['seed'] - r[c]) / r['seed'] for r in rows if r[c] is not None]
    print(f"{c:>14}: wins {len(M):3d} | where a human win exists {len(both):3d}/{len(H)} | matches or beats the human's count {beat:3d} | wins with no human win {len(M - H):3d} | median reduction {statistics.median(red) if red else 0:.1f}%")
