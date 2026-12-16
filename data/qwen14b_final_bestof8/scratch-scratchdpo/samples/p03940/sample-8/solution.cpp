#include<cstdio>
#include<algorithm>
using namespace std;
int n,E,T,x[100005];
long long ans;
int main()
{
	scanf("%d%d%d",&n,&E,&T);
	for(int i=1;i<=n;i++)scanf("%d",&x[i]);
	for(int i=1;i<n;i++)ans+=min(x[i+1]-x[i],T);
	ans+=E-x[n];
	printf("%lld\n",ans);
	return 0;
}
