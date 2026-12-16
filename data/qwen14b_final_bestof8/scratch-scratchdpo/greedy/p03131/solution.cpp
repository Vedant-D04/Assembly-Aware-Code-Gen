#include<cstdio>
int main(){
	long long k,a,b;
	scanf("%lld%lld%lld",&k,&a,&b);
	if(a>=b){
		printf("%lld\n",k+1);
		return 0;
	}
	long long ans=k+1;
	for(long long i=1;i<=k;++i){
		ans=(ans-1)/a*b+1;
	}
	printf("%lld\n",ans);
	return 0;
}
