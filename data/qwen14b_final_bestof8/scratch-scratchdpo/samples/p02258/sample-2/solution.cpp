#include <cstdio>
using namespace std;
typedef long long ll;

int main(){
	ll n,x,minx=0x7fffffffffffffffLL,maxp=-1LL;
	scanf("%lld",&n);
	for(int i=0;i<n;i++){
		scanf("%lld",&x);
		maxp=max(maxp,x-minx);
		minx=min(minx,x);
	}
	printf("%lld\n",maxp);
	return 0;
}
