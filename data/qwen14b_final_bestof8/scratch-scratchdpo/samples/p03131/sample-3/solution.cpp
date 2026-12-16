#include <cstdio>
#include <algorithm>

typedef long long ll;

int main(){
	ll k,a,b;
	scanf("%lld%lld%lld",&k,&a,&b);
	if(a>=b){
		printf("%lld\n",k+1);
		return 0;
	}
	ll ans=0;
	ans+=(k/(a+1))*b;
	k-=(k/(a+1))*(a+1);
	ll t=a*b-a;
	ll tmp=std::min(k,t);
	ans+=tmp;
	k-=tmp;
	ans+=k+1;
	printf("%lld\n",ans);
	return 0;
}
