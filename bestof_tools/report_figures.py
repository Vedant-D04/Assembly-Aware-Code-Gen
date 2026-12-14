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

# (b) per-problem difference on shared wins: 2x2 (rows: vs efficient prompt, vs untrained; cols: greedy, best-of-8)
from math import comb
def sign(a,b):
    n=a+b; k=min(a,b); return min(1,2*sum(comb(n,i) for i in range(k+1))/2**n) if n else 1
def find(run):
    for base in [RUNS,Path('/tmp/port')]:
        if (base/run/'scores').is_dir(): return base/run
    raise SystemExit('missing run '+run)
def cuts(run,arm):
    o={}
    for p in sorted((find(run)/'scores').glob('*.json')):
        r=json.load(open(p)); c=r['candidates']; rows=c[:1] if arm=='greedy' else c[1:9]
        w=[x for x in rows if bestof.is_win(x) and bestof.passes_strong(x)]
        if w: o[r['problem_id']]=max(x['count_reduction_percent'] for x in w)
    return o
PANELS=[('scratch-scratchdpo','efficient-base','greedy','Scratch, greedy','prompt'),
        ('scratch-scratchdpo','efficient-base','bo8','Scratch, best of 8','prompt'),
        ('dpo-typical','val-typical-base','greedy','Rewriting, greedy','untrained'),
        ('dpo-typical','val-typical-base','bo8','Rewriting, best of 8','untrained')]
fig,axs=plt.subplots(2,2,figsize=(6.9,4.9),sharey=True,gridspec_kw={'wspace':.08,'hspace':.75})
for ax,(DPO,base,arm,title,bname) in zip(axs.flat,PANELS):
        A,B=cuts(base,arm),cuts(DPO,arm)
        ks=sorted(set(A)&set(B),key=lambda k:B[k]-A[k],reverse=True); d=[B[k]-A[k] for k in ks]
        up=sum(x>1e-9 for x in d); dn=sum(x<-1e-9 for x in d); eq=len(d)-up-dn
        cols=['#257de0' if x>1e-9 else ('#ec4647' if x<-1e-9 else '#9c9c9c') for x in d]
        ax.bar(range(len(d)),[x if abs(x)>1e-9 else 0 for x in d],width=.72,color=cols,lw=0)
        for k,x in enumerate(d):
            if abs(x)<=1e-9: ax.plot([k-.3,k+.3],[0,0],color='#9c9c9c',lw=2.2,solid_capstyle='butt')
        ax.axhline(0,color='#666',lw=.6); ax.yaxis.grid(True,color=GRID,lw=.6); ax.set_axisbelow(True)
        ax.spines['left'].set_visible(True); ax.tick_params(axis='y',size=2); ax.set_xticks([]); ax.set_xlim(-.8,max(len(d),10)-.2)
        ma,mb=st.median(A[k] for k in ks),st.median(B[k] for k in ks)
        vs='efficient prompt' if bname=='prompt' else 'untrained'
        ax.set_title(f'{title}\n{"Statement DPO vs. eff. prompt" if DPO=="scratch-scratchdpo" else "Original DPO vs. untrained"}',fontsize=7.5,pad=4)
        ax.set_xlabel(f'{len(ks)} problems won by both\n(wins: {bname} {len(A)}, DPO {len(B)})',color=TXT2,fontsize=6.8)
        pt='p < 0.001' if sign(up,dn)<.001 else f'p = {sign(up,dn):.3f}'
        ax.text(.97,.97,f'larger {up}, smaller {dn}, equal {eq}\nmedian {ma:.1f}% $\\rightarrow$ {mb:.1f}%\n{pt}',
                transform=ax.transAxes,ha='right',va='top',fontsize=6.5,color='#191919',linespacing=1.35)
        print(arm,DPO,base,len(ks),len(A),len(B),up,dn,eq,round(ma,1),round(mb,1),sign(up,dn))
[a.set_ylabel('Reduction difference (pp)\nDPO $-$ baseline') for a in axs[:,0]]
[fig.savefig(OUT/f'fig_paired_reduction.{e}',dpi=300,bbox_inches='tight') for e in ('pdf','png')]
