#include<cstdio>
bool flag[65536];
int main()
{
	int i,j,n;
	for(i=2;i<=32768;i++)
	{
		if(!flag[i])
			for(j=i+i;j<=65536;j+=i)
				flag[j]=1;
	}
	while(scanf("%d",&n),n)
	{
		int ans=0;
		for(i=2;i<=n/2;i++)
			if(!flag[i]&&!flag[n-i])ans++;
		printf("%d\n",ans);
	}
	return 0;
}
