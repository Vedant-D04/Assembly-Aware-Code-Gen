#include<cstdio>
#include<cstring>
int n;
char s[37];
long long dp[19][19];
int main()
{
	scanf("%d%s",&n,s+1);
	dp[0][0]=1;
	for(int i=1;i<=n;++i)
	{
		memset(dp[i],0,sizeof(dp[i]));
		for(int j=0;j<i;++j)
			if(s[i]==s[n*2-i+1])
				dp[i][j]=dp[i-1][j]+dp[i-1][j+1];
			else
				dp[i][j]=dp[i-1][j];
	}
	printf("%lld",dp[n][0]);
	return 0;
}
