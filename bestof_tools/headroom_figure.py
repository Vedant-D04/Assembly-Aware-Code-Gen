"""Motivation figures on the 182 problems whose fastest-human search completed; the SAME fastest human solution per problem
is compared with Qwen2.5-Coder-14B on weighted instructions and on runtime.
A: fig_headroom (two histograms). C: fig_headroom_bands (stacked share bars).
Usage: python headroom_figure.py <recheck14b/comparison.csv> <outdir>"""
import csv,sys,statistics as st
from pathlib import Path
import numpy as np
import matplotlib; matplotlib.use('Agg')
import matplotlib.pyplot as plt
from matplotlib.patches import Patch
plt.rcParams.update({'font.family':'serif','font.serif':['Times New Roman','Nimbus Roman','DejaVu Serif'],'font.size':8,
  'axes.spines.top':False,'axes.spines.right':False,'axes.edgecolor':'#666','axes.linewidth':.6,'pdf.fonttype':42})
rt=list(csv.DictReader(open(sys.argv[1]))); OUT=Path(sys.argv[2]); OUT.mkdir(parents=True,exist_ok=True)
ins=[float(r['instruction_reduction_percent']) for r in rt]; tim=[float(r['time_reduction_percent']) for r in rt]; N=len(rt)
both=sum(float(r['instruction_reduction_percent'])>0 and float(r['time_reduction_percent'])>0 for r in rt)
BLUE,RED='#257de0','#ec4647'
# ---- A: histograms
def hist(ax,v,title,xl,bins):
    c,_=np.histogram(np.clip(v,bins[0],bins[-1]-1e-9),bins=bins)
    ax.bar(bins[:-1],c,width=np.diff(bins)*.88,align='edge',color=[RED if b<0 else BLUE for b in bins[:-1]],lw=0)
    m=st.median(v); ax.axvline(m,color='#191919',ls='--',lw=.8); ax.text(m,max(c)*1.03,f' median {m:.1f}%',fontsize=7,va='bottom')
    ax.set_ylim(0,max(c)*1.15); ax.set_title(title,fontsize=8,pad=4); ax.set_xlabel(xl,fontsize=7.5)
    ax.yaxis.grid(True,color='#e6e6e6',lw=.6); ax.set_axisbelow(True)
fig,AX=plt.subplots(2,2,figsize=(6.9,4.7),gridspec_kw={'wspace':.42,'hspace':.75}); af,axs,ad=AX[0][0],[AX[0][1],AX[1][0]],AX[1][1]
F=[('All problems',746,'#c8c8c8'),('Qwen solved',313,'#9c9c9c'),('Timed (subset)',N,'#191919')]
af.barh(range(3),[f[1] for f in F],color=[f[2] for f in F],height=.6,lw=0); af.invert_yaxis()
af.set_yticks(range(3),[f[0] for f in F]); af.tick_params(axis='y',size=0); af.set_xticks([]); af.spines['bottom'].set_visible(False)
for i,f in enumerate(F): af.text(f[1]+15,i,str(f[1]),va='center',fontsize=7.5)
af.set_xlim(0,900); af.set_title('(a) Problem subsets (Qwen2.5-Coder-14B)',fontsize=8,pad=4)
hist(axs[0],ins,f'(b) Weighted instructions: human leaner on {sum(x>0 for x in ins)} of {N}','Reduction by human solution (%)',list(range(-100,101,10)))
hist(axs[1],tim,f'(c) Runtime: human faster on {sum(x>0 for x in tim)} of {N}','Reduction by human solution (%)',list(range(-10,41,5)))
axs[0].set_ylabel('Number of problems'); axs[1].set_ylabel('Number of problems'); axs[0].text(-98,axs[0].get_ylim()[1]*.55,'$\\leq -$100%\nclipped',fontsize=6,color='#666')
fig.legend(handles=[Patch(color=BLUE,label='Human solution better than Qwen2.5-Coder-14B'),Patch(color=RED,label='Qwen2.5-Coder-14B better')],
           loc='upper center',ncol=2,frameon=False,bbox_to_anchor=(.5,.99),fontsize=7.5,handlelength=1.2)
# (d) inference-time strategies with Qwen2.5-Coder-1.5B on 100 validation problems; numbers from report Table 1 (teammate's runs)
S=[('Assembly-aware prompt',-24.51,7,99694),('Iterative refinement',3.25,9,528219)]
ad.barh(range(2),[x[1] for x in S],color=[RED if x[1]<0 else BLUE for x in S],height=.45,lw=0); ad.invert_yaxis(); ad.set_ylim(1.6,-.6)
ad.axvline(0,color='#666',lw=.6); ad.set_yticks(range(2),[f'{x[0]}\n{x[2]} programs, {x[3]/90772:.1f}x tokens' for x in S]); ad.tick_params(axis='y',size=0)
for i,x in enumerate(S):
    ad.text(x[1]+(2 if x[1]>0 else -2),i,f'{x[1]:+.1f}%',va='center',ha='left' if x[1]>0 else 'right',fontsize=7.5)
ad.set_xlim(-40,35); ad.set_xlabel('Mean instruction reduction vs. standard prompt (%)\nmatched passing programs; positive = fewer instructions',fontsize=7); ad.xaxis.grid(True,color='#e6e6e6',lw=.6); ad.set_axisbelow(True)
ad.set_title('(d) Prompting and refinement, Qwen2.5-Coder-1.5B',fontsize=8,pad=4)
fig.text(.5,.47,f'(b) and (c) use the same fastest human solution for each of the {N} timed problems, a subset of the 313 Qwen solved. Both faster and leaner on {both} of {N}.',ha='center',fontsize=7,color='#444')
[fig.savefig(OUT/f'fig_headroom.{e}',dpi=300,bbox_inches='tight') for e in ('pdf','png')]
# ---- C: stacked share bars
E=[-1e9,0,10,25,50,1e9]; labs=['Qwen better','Human 0-10% better','10-25%','25-50%','50%+']; cols=[RED,'#c6dcf7','#84b9f3','#3f8fe6','#1a5fb0']
fig,ax=plt.subplots(figsize=(6.9,1.55))
for y,(v,name) in enumerate([(ins,'Weighted instructions'),(tim,'Runtime')]):
    left=0
    for k,(a,b) in enumerate(zip(E[:-1],E[1:])):
        n=sum(a<=x<b for x in v) if k else sum(x<0 for x in v)
        if k==1: n=sum(0<=x<10 for x in v)
        w=100*n/N; ax.barh(y,w,left=left,color=cols[k],height=.62,lw=0,edgecolor='white',label=labs[k] if y==0 else None)
        if w>5: ax.text(left+w/2,y,f'{w:.0f}%',ha='center',va='center',fontsize=7,color='white' if k in (0,3,4) else '#191919')
        left+=w
    m=st.median(v); ax.text(101,y,f'median {m:.1f}%',va='center',fontsize=7)
ax.set_yticks([0,1],['Weighted instructions','Runtime']); ax.invert_yaxis(); ax.set_xlim(0,100); ax.tick_params(axis='y',size=0)
ax.set_xlabel(f'Share of problems (%). Both rows: the same fastest human solution for each of {N} timed problems\n(746 problems $\\rightarrow$ 313 solved by Qwen2.5-Coder-14B $\\rightarrow$ {N} with completed runtime search)',fontsize=7)
ax.legend(ncol=5,fontsize=6.8,frameon=False,loc='upper center',bbox_to_anchor=(.5,1.42),handlelength=1.2)
[fig.savefig(OUT/f'fig_headroom_bands.{e}',dpi=300,bbox_inches='tight') for e in ('pdf','png')]
print(N,both,st.median(ins),st.median(tim),sum(x>0 for x in ins),sum(x>0 for x in tim),sum(x<-100 for x in ins))
