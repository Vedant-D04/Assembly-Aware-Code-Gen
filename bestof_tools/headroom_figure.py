"""Motivation figure from the initial Qwen2.5-Coder-14B study on all 746 problems.
(a) outcomes on 746; (b) per-problem gap to the minimum-count human on the 313 passing; (c) runtime gap to the fastest human on the 182-problem runtime subset.
Usage: python headroom_figure.py <data/qwen14b_baseline/comparison.csv> <recheck14b/comparison.csv> <outdir>"""
import csv,sys,statistics as st
from pathlib import Path
import matplotlib; matplotlib.use('Agg')
import matplotlib.pyplot as plt
plt.rcParams.update({'font.family':'serif','font.serif':['Times New Roman','Nimbus Roman','DejaVu Serif'],'font.size':8,
  'axes.spines.top':False,'axes.spines.right':False,'axes.edgecolor':'#666','axes.linewidth':.6,'xtick.color':'#444','pdf.fonttype':42})
base=list(csv.DictReader(open(sys.argv[1]))); rt=list(csv.DictReader(open(sys.argv[2]))); OUT=Path(sys.argv[3]); OUT.mkdir(parents=True,exist_ok=True)
fig,axs=plt.subplots(1,3,figsize=(7.0,2.5),gridspec_kw={'wspace':.6,'width_ratios':[.9,1.3,1.3]})
# (a) outcomes
ax=axs[0]; N=len(base); cats=[('correct','Passed tests','#257de0'),('incorrect','Wrong output','#9c9c9c'),('compile_error','Compile error','#c8c8c8')]
cnt=[sum(r['status']==k for r in base) for k,_,_ in cats]
ax.barh(range(3),cnt,color=[c for *_,c in cats],height=.62,lw=0); ax.invert_yaxis()
ax.set_yticks(range(3),[l for _,l,_ in cats]); ax.tick_params(axis='y',size=0)
for i,c in enumerate(cnt): ax.text(c+8,i,f'{c} ({100*c/N:.0f}%)',va='center',fontsize=7)
ax.set_xlim(0,640); ax.xaxis.grid(True,color='#e6e6e6',lw=.6); ax.set_axisbelow(True)
ax.set_title(f'(a) Qwen2.5-Coder-14B outcomes\n(N = {N})',fontsize=8,pad=4); ax.set_xlabel('Problems',color='#666',fontsize=7)
def sorted_bars(ax,v,title,xl,ylim):
    v=sorted(v,reverse=True); n=len(v)
    ax.bar(range(n),[max(x,ylim[0]) for x in v],width=1.0,color=['#257de0' if x>0 else '#ec4647' for x in v],lw=0)
    ax.axhline(0,color='#666',lw=.6); ax.yaxis.grid(True,color='#e6e6e6',lw=.6); ax.set_axisbelow(True)
    ax.set_xticks([]); ax.set_xlim(-1,n); ax.set_ylim(*ylim)
    med=st.median(v); ax.axhline(med,color='#191919',lw=.8,ls='--'); ax.text(n*.98,med+3,f'median {med:.1f}%',ha='right',va='bottom',fontsize=7)
    b=sum(x>0 for x in v); ax.set_title(title,fontsize=8,pad=4)
    ax.set_xlabel(f'{n} {xl} problems, sorted\nhuman better on {b} ({100*b/n:.1f}%)',color='#666',fontsize=7)
    return med,b,n
print(sorted_bars(axs[1],[float(r['headroom_percent']) for r in base if r['status']=='correct'],'(b) Weighted instructions vs.\nlowest-count human','passing',(-20,100)))
print(sorted_bars(axs[2],[float(r['time_reduction_percent']) for r in rt],'(c) Runtime vs.\nfastest human','timed',(-20,100)))
axs[1].set_ylabel('Human reduction\nvs. Qwen (%)')
[fig.savefig(OUT/f'fig_headroom.{e}',dpi=300,bbox_inches='tight') for e in ('pdf','png')]
print(cnt)
