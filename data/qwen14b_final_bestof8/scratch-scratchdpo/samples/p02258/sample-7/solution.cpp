#include <cstdio>
using namespace std;
typedef long long ll;
ll x[200010],mi=1e9+7;
int main(){
	int n;
	scanf("%d",&n);
	for(int i=0;i<n;++i){
		scanf("%lld",&x[i]);
		mi=min(mi,x[i]);
		x[i]-=mi;
	}
	ll ans=-1;
	for(int i=1;i<n;++i)
		ans=max(ans,x[i]-x[i-1]);
	printf("%lld\n",ans);
	return 0;
}
