#include<cstdio>
int n,L;
long long x[200005];
int main(){
	scanf("%d%d",&L,&n);
	for(int i=1;i<=n;++i)scanf("%lld",&x[i]);
	x[++n]=L;
	long long ans=0;
	for(int i=1;i<=n;++i)
		ans+=x[i]-x[i-1];
	for(int i=1;i<=n;++i){
		long long t=ans-(x[i]-x[i-1])+(L-x[n]+x[1]);
		ans=t>ans?t:ans;
	}
	for(int i=1;i<=n;++i){
		long long t=ans-(x[i]-x[i-1])+(x[n]-x[1]);
		ans=t>ans?t:ans;
	}
	printf("%lld",ans);
	return 0;
}
