"""Motivation figure: per-problem human vs Qwen2.5-Coder-14B reductions (182 matched passing pairs).
Usage: python headroom_figure.py <recheck14b/comparison.csv> <outdir>"""
import csv,sys,statistics as st
from pathlib import Path
import matplotlib; matplotlib.use('Agg')
import matplotlib.pyplot as plt
plt.rcParams.update({'font.family':'serif','font.serif':['Times New Roman','Nimbus Roman','DejaVu Serif'],'font.size':8,
  'axes.spines.top':False,'axes.spines.right':False,'axes.edgecolor':'#666','axes.linewidth':.6,'xtick.color':'#444','pdf.fonttype':42})
rows=list(csv.DictReader(open(sys.argv[1]))); OUT=Path(sys.argv[2]); OUT.mkdir(parents=True,exist_ok=True)
fig,axs=plt.subplots(1,2,figsize=(6.9,2.3),gridspec_kw={'wspace':.25})
for ax,(key,title,lab) in zip(axs,[('instruction_reduction_percent','Weighted static instruction count','instructions'),('time_reduction_percent','Measured runtime','runtime')]):
    v=sorted((float(r[key]) for r in rows),reverse=True); n=len(v)
    cols=['#257de0' if x>0 else ('#ec4647' if x<0 else '#9c9c9c') for x in v]
    ax.bar(range(n),[max(min(x,100),-100) for x in v],width=1.0,color=cols,lw=0)
    ax.axhline(0,color='#666',lw=.6); ax.yaxis.grid(True,color='#e6e6e6',lw=.6); ax.set_axisbelow(True)
    ax.set_xticks([]); ax.set_xlim(-1,n); ax.set_ylim(-100 if lab=='instructions' else -20,100)
    if min(v)<-100: ax.text(n*.82,-96,f'{sum(x<-100 for x in v)} bars clipped at $-$100%',ha='right',va='bottom',fontsize=6.5,color='#666')
    med=st.median(v); better=sum(x>0 for x in v)
    ax.axhline(med,color='#191919',lw=.8,ls='--'); ax.text(n*.98,med+4,f'median {med:.1f}%',ha='right',va='bottom',fontsize=7)
    ax.set_title(title,fontsize=8,pad=4)
    ax.set_xlabel(f'{n} problems, sorted; human better on {better} ({100*better/n:.1f}%)',color='#666',fontsize=7)
    print(key,med,better,n,min(v))
axs[0].set_ylabel('Human reduction vs.\nQwen2.5-Coder-14B (%)')
[fig.savefig(OUT/f'fig_headroom.{e}',dpi=300,bbox_inches='tight') for e in ('pdf','png')]
