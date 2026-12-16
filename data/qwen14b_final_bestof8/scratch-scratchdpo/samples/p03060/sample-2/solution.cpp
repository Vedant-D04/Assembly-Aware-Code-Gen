#include<cstdio>
int f[20][1005],n,x,y;
int main()
{
	scanf("%d",&n);
	for(int i=1;i<=n;i++)
	{
		scanf("%d%d",&x,&y);
		for(int j=1;j<=1000;j++)f[i][j]=f[i-1][j];
		for(int j=1000;j>=y;j--)f[i][j]=f[i-1][j-y]+x;
	}
	int ans=0;
	for(int i=1;i<=1000;i++)ans=f[n][i]>ans?f[n][i]:ans;
	printf("%d",ans);
	return 0;
}
