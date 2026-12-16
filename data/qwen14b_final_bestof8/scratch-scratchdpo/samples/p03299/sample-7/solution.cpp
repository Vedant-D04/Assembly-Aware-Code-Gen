#include<cstdio>
using namespace std;
typedef long long ll;
const int maxn=105,maxm=2e5+5,mod=1e9+7;
int n,m,a[maxn],b[maxn];
ll f[maxm];
int main(){
	scanf("%d",&n);
	for(int i=1;i<=n;i++)scanf("%d",&a[i]);
	m=a[1];
	for(int i=2;i<=n;i++)m=min(m,a[i]);
	for(int i=1;i<=n;i++)b[i]=a[i]-m+1;
	f[0]=f[1]=1;
	for(int i=2;i<=m;i++){
		f[i]=(f[i-1]+f[i-2])%mod;
	}
	ll ans=1;
	for(int i=1;i<=n;i++){
		ans=ans*f[b[i]]%mod;
	}
	printf("%lld\n",ans);
	return 0;
}
