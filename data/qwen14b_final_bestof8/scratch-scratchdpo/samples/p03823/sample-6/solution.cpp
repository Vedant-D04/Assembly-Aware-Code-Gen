#include<cstdio>
typedef long long ll;
const ll mod=1e9+7;
int n;
ll A,B,S[100001],f[100001],g[100001];
int main(){
	scanf("%d%lld%lld",&n,&A,&B);
	for (int i=1;i<=n;i++) scanf("%lld",&S[i]);
	f[0]=g[0]=1;
	for (int i=1;i<=n;i++){
		f[i]=f[i-1];
		if (i>1&&S[i]-S[i-1]>=A) f[i]=(f[i]+f[i-2])%mod;
		g[i]=g[i-1];
		if (i>1&&S[i]-S[i-1]>=B) g[i]=(g[i]+g[i-2])%mod;
	}
	ll ans=0;
	for (int i=0;i<=n;i++) ans=(ans+f[i]*g[n-i])%mod;
	printf("%lld",ans);
	return 0;
}
