#include <cstdio>
using namespace std;
#define MOD 1000000007
int n,h[105],s[105];
long long f[105][105];
int main()
{
	scanf("%d",&n);
	for(int i=1;i<=n;i++)scanf("%d",&h[i]);
	h[++n]=0;
	for(int i=1;i<=n;i++)s[i]=s[i-1]+(h[i]<h[i-1]?h[i-1]-h[i]:0);
	for(int i=1;i<=n;i++)
	{
		if(!h[i])f[i][0]=1;else f[i][1]=1;
		for(int j=2;j<=h[i];j++)
			f[i][j]=(f[i][j-1]*2)%MOD;
	}
	long long ans=f[n][h[n]];
	for(int i=n-1;i;i--)
		ans=(ans*f[i][h[i]])%MOD;
	for(int i=1;i<n;i++)
		ans=(ans*((MOD+1)/2))%MOD;
	printf("%lld\n",ans);
	return 0;
}
