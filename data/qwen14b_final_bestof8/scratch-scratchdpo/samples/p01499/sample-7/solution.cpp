#include<cstdio>
using namespace std;
typedef long long ll;
int n,t,d[100005];
ll dp[100005][10005],sum[100005];
int main()
{
	scanf("%d%d",&n,&t);
	for(int i=1;i<=n;i++)scanf("%d",&d[i]);
	dp[1][0]=1;
	for(int i=2;i<=n;i++)
	{
		for(int j=0;j<=t;j++)
		{
			if(d[i]>d[i-1])
				sum[j]+=dp[i-1][j];
			else if(d[i]+t>=d[i-1])
				sum[j+t-d[i]+d[i-1]]+=dp[i-1][j];
			else break;
		}
		for(int j=0;j<=t;j++)
			dp[i][j]=sum[j]%1000000007,sum[j]=0;
	}
	ll ans=0;
	for(int i=0;i<=t;i++)ans=(ans+dp[n][i])%1000000007;
	printf("%lld\n",ans);
}
