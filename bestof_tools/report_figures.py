"""Report figures. (a) Table 2 best-of-8 as three aligned bar panels; (b) per-problem reduction difference on shared wins.
Usage: python report_figures.py <outdir> <dir holding efficient-base/ and scratch-scratchdpo/ run folders>"""
import json,sys,statistics as st
from pathlib import Path
import matplotlib; matplotlib.use('Agg')
import matplotlib.pyplot as plt
from matplotlib.patches import Patch
sys.path.insert(0,str(Path(__file__).parent)); import bestof
OUT=Path(sys.argv[1] if len(sys.argv)>1 else 'figs'); OUT.mkdir(parents=True,exist_ok=True)
RUNS=Path(sys.argv[2] if len(sys.argv)>2 else '/tmp/newruns')
plt.rcParams.update({'font.family':'serif','font.serif':['Times New Roman','Nimbus Roman','DejaVu Serif'],'font.size':8,
  'axes.spines.top':False,'axes.spines.right':False,'axes.spines.left':False,'axes.edgecolor':'#666','axes.linewidth':.6,
  'xtick.color':'#444','ytick.color':'#191919','xtick.major.width':.6,'ytick.major.size':0,'pdf.fonttype':42})
TXT2='#666666'; GRID='#e6e6e6'
COL={'U':'#9c9c9c','D':'#257de0','G':'#f47230'}
# (a) Table 2 best-of-8: label, family, correct, N, wins, median reduction
S=[('Standard prompt','U',49,100,16,9.4),('Generic prompt','U',46,100,23,16.1),('Efficient prompt','U',46,100,30,32.7),
   ('Rewrite-trained DPO','D',44,100,28,18.7),('Statement-trained DPO','D',32,100,30,54.4),('Correctness-oriented DPO','D',51,100,24,14.7),('GRPO','G',50,100,15,21.5)]
R=[('Untrained','U',88,97,66,13.8),('Original DPO','D',39,97,34,45.1),('Correctness-oriented DPO','D',90,97,70,19.8),('GRPO','G',90,97,68,11.4)]
rows=[('Scratch generation (N = 100)',None)]+[(r,'S') for r in S]+[('Rewriting (N = 97)',None)]+[(r,'R') for r in R]
ys=[];y=0
for r,t in rows: ys.append(y); y-= (1.25 if t is None else 1.0)
fig,axs=plt.subplots(1,3,figsize=(6.9,3.3),sharey=True,gridspec_kw={'wspace':.12})
panels=[('Strongly correct problems',lambda r:r[2],'{:d}',100),('Verified wins',lambda r:r[4],'{:d}',80),('Median instruction reduction\namong wins (%)',lambda r:r[5],'{:.1f}',62)]
for ax,(title,f,fmt,xmax) in zip(axs,panels):
    for (r,t),yy in zip(rows,ys):
        if t is None: continue
        v=f(r); ax.barh(yy,v,height=.68,color=COL[r[1]],edgecolor='white',lw=0)
        ax.text(v+xmax*.015,yy,fmt.format(v),va='center',fontsize=6.8,color='#191919')
    ax.set_xlim(0,xmax*1.1); ax.set_title(title,fontsize=8,pad=4)
    ax.xaxis.grid(True,color=GRID,lw=.6); ax.set_axisbelow(True)
axs[0].set_yticks([yy for (r,t),yy in zip(rows,ys)],[('' if t is None else r[0]) for r,t in rows])
for (r,t),yy in zip(rows,ys):
    if t is None: axs[0].text(-0.02,yy,r,transform=axs[0].get_yaxis_transform(),ha='right',va='center',fontsize=8,fontweight='bold')
axs[0].set_ylim(ys[-1]-.7,ys[0]+.6)
fig.legend(handles=[Patch(color=COL['U'],label='Untrained (prompting only)'),Patch(color=COL['D'],label='DPO'),Patch(color=COL['G'],label='GRPO')],
           loc='upper center',ncol=3,frameon=False,bbox_to_anchor=(.55,1.04),fontsize=7.5,handlelength=1.2)
[fig.savefig(OUT/f'fig_bestof8_overview.{e}',dpi=300,bbox_inches='tight') for e in ('pdf','png')]

# (b) per-problem difference on shared best-of-8 wins
def cuts(run):
    o={}
    for p in sorted((RUNS/run/'scores').glob('*.json')):
        r=json.load(open(p)); w=[x for x in r['candidates'][1:9] if bestof.is_win(x) and bestof.passes_strong(x)]
        if w: o[r['problem_id']]=max(x['count_reduction_percent'] for x in w)
    return o
A,B=cuts('efficient-base'),cuts('scratch-scratchdpo'); ks=sorted(set(A)&set(B),key=lambda k:B[k]-A[k],reverse=True)
d=[B[k]-A[k] for k in ks]; up=sum(x>1e-9 for x in d); dn=sum(x<-1e-9 for x in d)
fig,ax=plt.subplots(figsize=(3.4,2.4))
cols=['#257de0' if x>1e-9 else ('#ec4647' if x<-1e-9 else '#9c9c9c') for x in d]
ax.bar(range(len(d)),[x if abs(x)>1e-9 else 0 for x in d],width=.72,color=cols,lw=0)
for i,x in enumerate(d):
    if abs(x)<=1e-9: ax.plot([i-.3,i+.3],[0,0],color='#9c9c9c',lw=2.2,solid_capstyle='butt')
ax.axhline(0,color='#666',lw=.6); ax.yaxis.grid(True,color=GRID,lw=.6); ax.set_axisbelow(True)
ax.spines['left'].set_visible(True); ax.tick_params(axis='y',size=2)
ax.set_xticks([]); ax.set_xlim(-.8,len(d)-.2)
ax.set_xlabel(f'{len(ks)} problems won by both runs (each run won 30), sorted',color=TXT2)
ax.set_ylabel('Reduction difference (pp)\nDPO $-$ efficient prompt')
ma,mb=st.median(A[k] for k in ks),st.median(B[k] for k in ks)
ax.text(.97,.95,f'DPO larger: {up}   smaller: {dn}   equal: {len(d)-up-dn}\nMedian reduction {ma:.1f}% $\\rightarrow$ {mb:.1f}%\nSign test p = 0.008',
        transform=ax.transAxes,ha='right',va='top',fontsize=7,color='#191919',linespacing=1.4)
[fig.savefig(OUT/f'fig_paired_reduction.{e}',dpi=300,bbox_inches='tight') for e in ('pdf','png')]
print(len(ks),round(ma,1),round(mb,1),up,dn)
