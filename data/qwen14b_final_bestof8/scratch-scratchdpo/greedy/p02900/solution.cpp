#include<cstdio>
#include<algorithm>
using namespace std;
typedef long long ll;
ll a,b;
int main(){
	scanf("%lld%lld",&a,&b);
	ll g=__gcd(a,b);
	int ans=0;
	for(ll i=2;i*i<=g;i++){
		if(g%i==0){
			ans++;
			while(g%i==0)g/=i;
		}
	}
	if(g>1)ans++;
	printf("%d\n",ans+1);
	return 0;
}
