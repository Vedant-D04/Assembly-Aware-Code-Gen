#include<cstdio>
using namespace std;
typedef long long ll;
ll a[200005];
int main(){
	ll n,m;
	scanf("%lld%lld",&n,&m);
	for(int i=0;i<n;++i)scanf("%lld",&a[i]);
	ll s=0,ans=0;
	int cnt[1000005]={0};
	cnt[0]=1;
	for(int i=0;i<n;++i){
		s+=a[i];
		int t=(s%m+i+1)%m;
		ans+=cnt[t];
		cnt[t]++;
	}
	printf("%lld",ans);
	return 0;
}
