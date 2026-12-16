#include<cstdio>
#include<algorithm>
using namespace std;
int a[105],n,ans=1,mod=1000000007;
int main()
{
	scanf("%d",&n);
	for(int i=1;i<=n;i++)scanf("%d",&a[i]);
	for(int i=1;i<n;i++)
	{
		int t=min(a[i],a[i+1])-1;
		ans=(ans*(t>=0?1<<(2*t):1))%mod;
	}
	printf("%d",ans);
	return 0;
}
