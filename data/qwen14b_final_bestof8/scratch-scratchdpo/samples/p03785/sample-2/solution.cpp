#include<cstdio>
int n,c,k,t[100000];
main(){
	scanf("%d%d%d",&n,&c,&k);
	for(int i=0;i<n;i++)scanf("%d",t+i);
	sort(t,t+n);
	int ans=1,now=t[0]+k;
	for(int i=0;i<n;i++)
		if(t[i]>now){
			ans++;
			now=t[i]+k;
		}
	printf("%d\n",ans);
}
