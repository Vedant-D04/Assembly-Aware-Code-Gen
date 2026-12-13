exec(open('paired.py').read().split("pairs=")[0])
import statistics as st
for arm in ['greedy','bo8']:
  for a,b in [('efficient-base','scratch-scratchdpo'),('efficient-base','dpo-scratch'),('efficient-base','dpo-safe-scratch'),('val-typical-base','dpo-typical'),('val-typical-base','dpo-safe-typical')]:
    A,B=P[a][arm],P[b][arm]; ks=[k for k in A if k in B and A[k][0] and B[k][0]]
    if not ks: continue
    bigger=sum(B[k][2]>A[k][2]+1e-9 for k in ks); smaller=sum(B[k][2]<A[k][2]-1e-9 for k in ks)
    print(arm,a,'vs',b,'shared',len(ks),'median',round(st.median(A[k][2] for k in ks),1),'vs',round(st.median(B[k][2] for k in ks),1),'right bigger',bigger,'smaller',smaller,'p=%.3f'%sign(bigger,smaller))
