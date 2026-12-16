#include<cstdio>
int n,e,t;
long long x[100005],ans=0;
int main(){
	scanf("%d%d%d",&n,&e,&t);
	for(int i=1;i<=n;i++){
		scanf("%lld",&x[i]);
		ans+=t+x[i]-x[i-1];
	}
	ans+=e-x[n];
	printf("%lld",ans);
	return 0;
}
