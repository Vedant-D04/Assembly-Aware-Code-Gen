#include<stdio.h>
int n,c,k,t[100005],i,ans,l,r,mid;
int main(){
	scanf("%d%d%d",&n,&c,&k);
	for(i=1;i<=n;++i)scanf("%d",t+i);
	sort(t+1,t+n+1);
	l=1;r=n;ans=0;
	while(l<=r){
		mid=(l+r)/2;
		i=1;ans=0;
		while(i<=n){
			ans++;
			int last=t[i]+k;
			int pos=upper_bound(t+i+1,t+n+1,last)-t-1;
			i=pos+1;
		}
		if(ans>mid)r=mid-1;else l=mid+1;
	}
	printf("%d\n",l);
	return 0;
}
