"""Report figures: (a) correctness vs reduction trade-off from Table 2, (b) paired cuts on shared wins."""
import json,sys,statistics as st
from pathlib import Path
import matplotlib; matplotlib.use('Agg')
import matplotlib.pyplot as plt
sys.path.insert(0,str(Path(__file__).parent)); import bestof
OUT=Path(sys.argv[1] if len(sys.argv)>1 else 'figs'); OUT.mkdir(parents=True,exist_ok=True)
plt.rcParams.update({'font.family':'serif','font.serif':['Times New Roman','Nimbus Roman','DejaVu Serif'],'font.size':9,'axes.spines.top':False,'axes.spines.right':False})

# (a) Table 2, best-of-8: (label, correct, wins, median reduction, task)
T=[('Standard',49,16,9.4,'S'),('Generic prompt',46,23,16.1,'S'),('Efficient prompt',46,30,32.7,'S'),
   ('Rewrite-trained DPO',44,28,18.7,'S'),('Statement-trained DPO',32,30,54.4,'S'),('Correctness DPO',51,24,14.7,'S'),('GRPO',50,15,21.5,'S'),
   ('Untrained',88,66,13.8,'R'),('Original DPO',39,34,45.1,'R'),('Correctness DPO',90,70,19.8,'R'),('GRPO',90,68,11.4,'R')]
OFF={('S','Statement-trained DPO'):(9,0),('S','Efficient prompt'):(10,0),('S','GRPO'):(8,4),('S','Rewrite-trained DPO'):(-9,2),('S','Generic prompt'):(-8,-9),('S','Correctness DPO'):(9,-3),('S','Standard'):(8,-2),
     ('R','Original DPO'):(10,0),('R','Correctness DPO'):(-13,6),('R','Untrained'):(-14,-2),('R','GRPO'):(-12,-10)}
fig,axs=plt.subplots(1,2,figsize=(6.8,2.9),sharey=True)
for ax,task,N,title in [(axs[0],'S',100,'Scratch generation (N = 100)'),(axs[1],'R',97,'Rewriting (N = 97)')]:
    for lab,c,w,red,t in T:
        if t!=task: continue
        col='#1f77b4' if 'DPO' in lab else ('#d62728' if 'GRPO' in lab else '#7f7f7f')
        ax.scatter(100*c/N,red,s=w*6,color=col,alpha=.75,edgecolor='k',lw=.5,zorder=3)
        off=OFF.get((task,lab),(6,4)); ha='right' if off[0]<0 else 'left'
        ax.annotate(f'{lab} ({w})',(100*c/N,red),xytext=off,textcoords='offset points',fontsize=7,ha=ha,va='center')
    ax.set_title(title,fontsize=9); ax.set_xlabel('Strong correctness (% of problems)'); ax.grid(alpha=.3)
axs[0].set_ylabel('Median instruction reduction\namong verified wins (%)')
axs[0].set_xlim(18,62); axs[1].set_xlim(30,100); axs[0].set_ylim(0,62)
fig.text(.5,-.02,'Marker area proportional to verified wins (in parentheses). Blue: DPO, red: GRPO, grey: untrained.',ha='center',fontsize=7)
fig.tight_layout(); [fig.savefig(OUT/f'fig_tradeoff.{e}',dpi=300,bbox_inches='tight') for e in ('pdf','png')]

# (b) paired cuts on shared best-of-8 wins
def cuts(run):
    o={}
    for p in sorted((Path(RUNS)/run/'scores').glob('*.json')):
        r=json.load(open(p)); w=[x for x in r['candidates'][1:9] if bestof.is_win(x) and bestof.passes_strong(x)]
        if w: o[r['problem_id']]=max(x['count_reduction_percent'] for x in w)
    return o
RUNS=sys.argv[2] if len(sys.argv)>2 else '/tmp/newruns'
A,B=cuts('efficient-base'),cuts('scratch-scratchdpo'); ks=sorted(set(A)&set(B),key=lambda k:B[k]-A[k])
fig,ax=plt.subplots(figsize=(3.4,3.2))
for k in ks:
    c='#1f77b4' if B[k]>A[k]+1e-9 else ('#d62728' if B[k]<A[k]-1e-9 else '#7f7f7f')
    ax.plot([0,1],[A[k],B[k]],color=c,alpha=.7,lw=1.2,marker='o',ms=3)
ma,mb=st.median(A[k] for k in ks),st.median(B[k] for k in ks)
ax.plot([0,1],[ma,mb],color='k',lw=2.5,marker='D',ms=6,zorder=5)
ax.annotate(f'median {ma:.1f}%',(0,ma),xytext=(-6,0),textcoords='offset points',ha='right',va='center',fontsize=7,fontweight='bold')
ax.annotate(f'median {mb:.1f}%',(1,mb),xytext=(6,0),textcoords='offset points',ha='left',va='center',fontsize=7,fontweight='bold')
up=sum(B[k]>A[k]+1e-9 for k in ks); dn=sum(B[k]<A[k]-1e-9 for k in ks)
ax.set_xticks([0,1],['Efficient prompt\n(untrained)','Statement-trained\nDPO']); ax.set_xlim(-.45,1.45)
ax.set_ylabel('Instruction reduction vs. typical human (%)'); ax.set_ylim(-10,92); ax.grid(axis='y',alpha=.3)
ax.set_title(f'{len(ks)} problems both solved with a verified win\nDPO larger on {up}, smaller on {dn} (sign test p = 0.008)',fontsize=8)
ax.text(1.43,-6,'blue: DPO larger, red: smaller, grey: equal',fontsize=6.5,ha='right',color='#444')
fig.tight_layout(); [fig.savefig(OUT/f'fig_paired_reduction.{e}',dpi=300,bbox_inches='tight') for e in ('pdf','png')]
print(len(ks),ma,mb,up,dn)
