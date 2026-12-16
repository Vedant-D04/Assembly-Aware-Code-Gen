#include<cstdio>
using namespace std;
int n,a[55],s[55];
bool dfs(int p)
{
	int i;
	if (p==n+1) return true;
	for (i=1;i<=n;i++)
		if (!a[i]&&(p==1||s[p-1]%i==0))
		{
			a[i]=1;s[p]=i;
			if (dfs(p+1)) return true;
			a[i]=0;s[p]=0;
		}
	return false;
}
int main()
{
	int i;
	while (scanf("%d",&n),n)
	{
		for (i=1;i<=n;i++) scanf("%d",&a[i]);
		if (dfs(1))
			for (i=1;i<=n;i++) printf("%d ",s[i]);
		else printf("No");
		printf("\n");
	}
}
