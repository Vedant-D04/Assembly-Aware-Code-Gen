"""Motivation figure: histograms of how much better the best human solution is than Qwen2.5-Coder-14B.
Instructions: lowest-count human on the 313 passing problems (of 746). Runtime: fastest human on the 182 problems whose human-timing search completed.
Usage: python headroom_figure.py <data/qwen14b_baseline/comparison.csv> <recheck14b/comparison.csv> <outdir>"""
import csv,sys,statistics as st
from pathlib import Path
import numpy as np
import matplotlib; matplotlib.use('Agg')
import matplotlib.pyplot as plt
plt.rcParams.update({'font.family':'serif','font.serif':['Times New Roman','Nimbus Roman','DejaVu Serif'],'font.size':8,
  'axes.spines.top':False,'axes.spines.right':False,'axes.edgecolor':'#666','axes.linewidth':.6,'pdf.fonttype':42})
base=[r for r in csv.DictReader(open(sys.argv[1])) if r['status']=='correct']; rt=list(csv.DictReader(open(sys.argv[2]))); OUT=Path(sys.argv[3]); OUT.mkdir(parents=True,exist_ok=True)
ins=[float(r['headroom_percent']) for r in base]; tim=[float(r['time_reduction_percent']) for r in rt]
def hist(ax,v,title,xl,bins):
    c,_=np.histogram(np.clip(v,bins[0],bins[-1]-1e-9),bins=bins)
    ax.bar(bins[:-1],c,width=np.diff(bins)*.88,align='edge',color=['#ec4647' if b<0 else '#257de0' for b in bins[:-1]],lw=0)
    m=st.median(v); ax.axvline(m,color='#191919',ls='--',lw=.8); ax.text(m,max(c)*1.03,f' median {m:.1f}%',fontsize=7,va='bottom')
    ax.set_ylim(0,max(c)*1.15); ax.set_title(title,fontsize=8,pad=4); ax.set_xlabel(xl,fontsize=7.5); ax.set_ylabel('Number of problems')
    ax.yaxis.grid(True,color='#e6e6e6',lw=.6); ax.set_axisbelow(True)
fig,axs=plt.subplots(1,2,figsize=(6.9,2.3),gridspec_kw={'wspace':.32})
hist(axs[0],ins,f'Instructions: human leaner on {sum(x>0 for x in ins)} of {len(ins)} problems','Weighted instruction reduction by best human (%)',list(range(-20,101,10)))
hist(axs[1],tim,f'Runtime: human faster on {sum(x>0 for x in tim)} of {len(tim)} problems','Runtime reduction by fastest human (%)',list(range(-10,41,5)))
[fig.savefig(OUT/f'fig_headroom.{e}',dpi=300,bbox_inches='tight') for e in ('pdf','png')]
