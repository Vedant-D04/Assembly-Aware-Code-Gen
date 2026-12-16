#include<cstdio>
#include<algorithm>
using namespace std;
int n,m,a[100005],f[100005];
int find(int x)
{
	if(f[x]==x)return x;
	return f[x]=find(f[x]);
}
int main()
{
	scanf("%d%d",&n,&m);
	for(int i=0;i<n;i++)
	{
		scanf("%d",&a[i]);
		f[i]=i;
	}
	for(int i=1;i<=m;i++)
	{
		int x,y;
		scanf("%d%d",&x,&y);
		f[find(x)]=find(y);
	}
	int cnt=0;
	long long ans=0;
	for(int i=0;i<n;i++)
	{
		if(f[i]==i)
		{
			cnt++;
			ans+=a[i];
		}
	}
	if(cnt>1)printf("Impossible\n");
	else printf("%lld\n",ans);
	return 0;
}
