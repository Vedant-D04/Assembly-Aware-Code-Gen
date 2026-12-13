import json,sys
from pathlib import Path
from math import comb
sys.path.insert(0,'/home/user/Assembly-Aware-Code-Gen/bestof_tools')
import bestof
R={}  # run folders: /tmp/port (earlier 4 runs) and /tmp/newruns (the 7 new runs); edit paths as needed
for base in ['/tmp/port','/tmp/newruns']:
    for d in Path(base).iterdir():
        if (d/'scores').is_dir(): R[d.name]=d
def per(run):
    out={}
    for p in sorted((R[run]/'scores').glob('*.json')):
        rec=json.load(open(p)); c=rec['candidates']
        for arm,rows in (('greedy',c[:1]),('bo8',c[1:9])):
            w=[r for r in rows if bestof.is_win(r) and bestof.passes_strong(r)]
            ok=[r for r in rows if bestof.passes_strong(r)]
            out.setdefault(arm,{})[rec['problem_id']]=(bool(w), bool(ok), max([r['count_reduction_percent'] for r in w],default=None))
    return out
P={r:per(r) for r in R}
def sign(a,b):
    n=a+b; k=min(a,b)
    return min(1,2*sum(comb(n,i) for i in range(k+1))/2**n) if n else 1
pairs=[('scratch-base','generic-base'),('scratch-base','efficient-base'),('scratch-base','dpo-scratch'),('scratch-base','scratch-scratchdpo'),('scratch-base','dpo-safe-scratch'),('scratch-base','grpo-scratch'),
('efficient-base','dpo-scratch'),('efficient-base','scratch-scratchdpo'),('generic-base','dpo-scratch'),('generic-base','scratch-scratchdpo'),
('val-typical-base','dpo-typical'),('val-typical-base','dpo-safe-typical'),('val-typical-base','grpo-typical'),('dpo-typical','dpo-safe-typical')]
for arm in ['greedy','bo8']:
  print('==',arm)
  for i in [0,1]:  # 0 wins,1 correct
    lab=['wins','correct'][i]
    for a,b in pairs:
        A,B=P[a][arm],P[b][arm]; ks=set(A)&set(B)
        onlyA=sum(A[k][i] and not B[k][i] for k in ks); onlyB=sum(B[k][i] and not A[k][i] for k in ks)
        both=sum(A[k][i] and B[k][i] for k in ks)
        print(f'{lab:7s} {a:17s} {sum(A[k][i] for k in ks):3d} vs {b:18s} {sum(B[k][i] for k in ks):3d} | both {both:3d} only-left {onlyA:3d} only-right {onlyB:3d} p={sign(onlyA,onlyB):.3f}')
import statistics as st
print('== medians')
for r in ['scratch-base','dpo-scratch','val-typical-base','dpo-typical']:
    print(r,[ (arm, round(st.median([v[2] for v in P[r][arm].values() if v[0]]),1)) for arm in ['greedy','bo8']])
