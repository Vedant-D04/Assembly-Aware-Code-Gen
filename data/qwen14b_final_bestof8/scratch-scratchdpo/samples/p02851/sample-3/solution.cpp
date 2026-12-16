#include<cstdio>
#define mod 1000000007
typedef long long ll;
ll n,m,a[200010],f[200010],s[200010];
int main(){
scanf("%lld%lld",&n,&m);
for(ll i=1;i<=n;i++)
	scanf("%lld",&a[i]),a[i]=(a[i]+s[i-1])%m,s[i]=s[i-1]+a[i];
f[0]=1;
ll ans=0;
for(ll i=1;i<=n;i++){
	ll t=a[i]-i;
	if(t<0)t+=m;
	ans=(ans+f[t])%mod;
	f[t]=(f[t]+1)%mod;
}
printf("%lld\n",ans);
return 0;
}
