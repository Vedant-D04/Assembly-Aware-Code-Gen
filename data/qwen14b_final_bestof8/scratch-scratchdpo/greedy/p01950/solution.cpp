#include<cstdio>
#include<cstring>
#include<algorithm>
using namespace std;
int n,m,a,b,ans=0,flag=0;
int f[100005],g[100005];
int main()
{
	scanf("%d%d",&n,&m);
	for(int i=1;i<=m;i++)
	{
		scanf("%d%d",&a,&b);
		f[a]=b;
		g[b]=a;
	}
	int x=1;
	while(1)
	{
		if(x==n)
		{
			printf("%d",ans);
			return 0;
		}
		if(f[x]==0)
		{
			printf("-1");
			return 0;
		}
		x=f[x];
		ans++;
	}
	return 0;
}
