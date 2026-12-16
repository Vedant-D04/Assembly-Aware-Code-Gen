#include<cstdio>
int main(){
	int n;
	long long e,t;
	scanf("%d %lld %lld",&n,&e,&t);
	long long ans=0;
	for(int i=1;i<=n;++i){
		long long x;
		scanf("%lld",&x);
		ans+=t+e-x;
		e=x;
	}
	printf("%lld\n",ans);
	return 0;
}
