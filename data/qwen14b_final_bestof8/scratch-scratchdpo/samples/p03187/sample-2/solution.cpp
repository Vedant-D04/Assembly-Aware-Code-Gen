#include <cstdio>
#include <algorithm>
int x[200010];
int main()
{
	int n,L;
	scanf("%d%d",&L,&n);
	for(int i=1;i<=n;++i)scanf("%d",&x[i]);
	x[n+1]=L;
	std::sort(x+1,x+n+1);
	long long ans=x[1];
	for(int i=1;i<=n;++i)
		ans+=x[i+1]-x[i];
	printf("%lld\n",ans);
	return 0;
}
