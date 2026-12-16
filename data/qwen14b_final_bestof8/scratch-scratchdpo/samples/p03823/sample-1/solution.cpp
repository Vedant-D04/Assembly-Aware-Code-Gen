#include<cstdio>
#include<algorithm>
using namespace std;
typedef long long ll;
const int mod=1e9+7;
int n,m,a,b;
ll f[2][1<<19];
int main()
{
	scanf("%d%d%d",&n,&a,&b);
	ll c[n];
	for (int i=0;i<n;++i) scanf("%lld",c+i);
	int sta=0;
	f[sta][0]=1;
	for (int i=0;i<n;++i)
	{
		int nxt=sta^1;
		for (int j=0;j<(1<<m);++j) f[nxt][j]=0;
		for (int j=0;j<(1<<m);++j)
			if (f[sta][j])
			{
				bool flag=true;
				for (int k=0;k<m;++k) if (j&(1<<k)) if (c[i]-c[k]<a) {flag=false;break;}
				if (flag)
				{
					f[nxt][j|(1<<m)]=f[nxt][j|(1<<m)]+f[sta][j]%mod;
					f[nxt][j]=f[nxt][j]+f[sta][j]%mod;
				}
				else
				{
					flag=true;
					for (int k=0;k<m;++k) if (j&(1<<k)) if (c[i]-c[k]<b) {flag=false;break;}
					if (flag) f[nxt][j]=f[nxt][j]+f[sta][j]%mod;
				}
			}
		sta=nxt;
	}
	ll ans=0;
	for (int i=0;i<(1<<m);++i) ans=(ans+f[sta][i])%mod;
	printf("%lld\n",ans);
	return 0;
}
