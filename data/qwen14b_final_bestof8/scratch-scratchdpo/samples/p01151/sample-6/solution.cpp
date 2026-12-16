#include<cstdio>
#include<algorithm>
using namespace std;
int n,a[55],b[55],tot,f[15],sum;
void dfs(int pos)
{
	if(pos==n+1)
	{
		tot++;
		for(int i=1;i<=n;i++) b[i]=a[f[i]];
		return;
	}
	int t;
	for(t=1;t<=13;t++)
	{
		if(f[t]>=4) continue;
		if(f[t]+1>sum/t) continue;
		if(sum%(t)==0) break;
	}
	if(t>13) return;
	f[t]++;
	sum+=t;
	dfs(pos+1);
	f[t]--;
	sum-=t;
	for(t=t+1;t<=13;t++)
	{
		if(f[t]>=4) continue;
		if(f[t]+1>sum/t) continue;
		if(sum%(t)!=0) continue;
		f[t]++;
		sum+=t;
		dfs(pos+1);
		f[t]--;
		sum-=t;
	}
}
int main()
{
	while(scanf("%d",&n),n)
	{
		tot=0;
		for(int i=1;i<=n;i++) scanf("%d",&a[i]);
		sort(a+1,a+n+1);
		for(int i=1;i<=13;i++) f[i]=0;
		dfs(1);
		if(!tot) printf("No\n");
		else
			for(int i=1;i<=n;i++) printf("%d ",b[i]);
	}
}
