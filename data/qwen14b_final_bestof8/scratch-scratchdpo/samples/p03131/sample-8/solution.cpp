#include<cstdio>
using namespace std;
typedef long long ll;
int main(){
	ll k,a,b;
	scanf("%lld%lld%lld",&k,&a,&b);
	ll ans=k;
	ll x=1;
	for(ll i=1;i<=k;i++){
		if(i*x+a<=k){
			ans=max(ans,k-(i*x+a)+i*b+b);
		}
		else break;
		x*=2;
	}
	printf("%lld\n",ans);
	return 0;
}
