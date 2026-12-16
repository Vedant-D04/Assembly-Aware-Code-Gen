#include<cstdio>
using namespace std;
typedef long long ll;
ll mod=1000000007;
ll f[100005];
int main()
{
	int n,m,a,b;
	ll ans=1;
	while(scanf("%d%d",&n,&m),n||m)
	{
		ans=1;
		for(int i=1;i<=n;i++)f[i]=i;
		while(m--)
		{
			scanf("%d%d",&a,&b);
			f[a]=b;
		}
		for(int i=1;i<=n;i++)
		{
			int t=i;
			while(f[t]!=t)t=f[t];
			f[i]=t;
		}
		int cnt=0;
		for(int i=1;i<=n;i++)if(f[i]==i)cnt++;
		ans=(ans*2)%mod;
		ans=(ans*(cnt-1))%mod;
		printf("%lld\n",ans);
	}
	return 0;
}
