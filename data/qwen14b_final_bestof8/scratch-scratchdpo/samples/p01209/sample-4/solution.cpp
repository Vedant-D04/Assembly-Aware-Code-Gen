#include <cstdio>
int main()
{
	int n,m;
	while(scanf("%d %d",&n,&m)!=EOF&&n+m)
	{
		int ans=0;
		for(int i=n;i>=2;i--)
			ans+=m/i;
		printf("%d\n",ans);
	}
}
