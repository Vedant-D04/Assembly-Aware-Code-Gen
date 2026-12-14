"""Motivation figure (simple bars) from the initial Qwen2.5-Coder-14B study.
Instructions: lowest-count human vs model on the 313 passing problems of 746. Runtime: fastest human vs model on the 182 timed problems.
Usage: python headroom_figure.py <data/qwen14b_baseline/comparison.csv> <recheck14b/comparison.csv> <outdir>"""
import csv,sys,statistics as st
from pathlib import Path
import matplotlib; matplotlib.use('Agg')
import matplotlib.pyplot as plt
plt.rcParams.update({'font.family':'serif','font.serif':['Times New Roman','Nimbus Roman','DejaVu Serif'],'font.size':8,
  'axes.spines.top':False,'axes.spines.right':False,'axes.edgecolor':'#666','axes.linewidth':.6,'pdf.fonttype':42})
base=list(csv.DictReader(open(sys.argv[1]))); rt=list(csv.DictReader(open(sys.argv[2]))); OUT=Path(sys.argv[3]); OUT.mkdir(parents=True,exist_ok=True)
ok=[r for r in base if r['status']=='correct']
qi,hi=st.median(float(r['weighted_instruction_count']) for r in ok),st.median(float(r['human_best_weighted_count']) for r in ok)
qt,ht=st.median(float(r['qwen_time_ms']) for r in rt),st.median(float(r['human_time_ms']) for r in rt)
bi=sum(float(r['headroom_percent'])>0 for r in ok); bt=sum(float(r['time_reduction_percent'])>0 for r in rt)
fig,axs=plt.subplots(2,1,figsize=(4.6,2.0),gridspec_kw={'hspace':1.1})
for ax,(q,h,unit,fmt,title) in zip(axs,[(qi,hi,'weighted instructions (median)','{:.0f}',f'Instruction count: human code better on {bi} of {len(ok)} problems'),
                                        (qt,ht,'ms (median)','{:.2f}',f'Runtime: human code faster on {bt} of {len(rt)} problems')]):
    ax.barh([0,1],[q,h],height=.62,color=['#9c9c9c','#257de0'],lw=0); ax.invert_yaxis()
    ax.set_yticks([0,1],['Qwen2.5-Coder-14B','Best human']); ax.tick_params(axis='y',size=0)
    for i,v in enumerate([q,h]): ax.text(v+q*.015,i,fmt.format(v)+' '+unit,va='center',fontsize=7.5)
    ax.set_xlim(0,q*1.45); ax.set_xticks([]); ax.spines['bottom'].set_visible(False)
    ax.set_title(title+f' (median: {100*(q-h)/q:.0f}% less)' if False else title,fontsize=8,pad=4,loc='left')
print(qi,hi,qt,ht,bi,bt)
[fig.savefig(OUT/f'fig_headroom.{e}',dpi=300,bbox_inches='tight') for e in ('pdf','png')]
