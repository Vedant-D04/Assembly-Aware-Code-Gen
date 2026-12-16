#include<stdio.h>
#include<algorithm>
using namespace std;
long long n,c,k,t[100005];
int main()
{
	scanf("%lld%lld%lld",&n,&c,&k);
	for(long long i=1;i<=n;i++)
		scanf("%lld",&t[i]);
	sort(t+1,t+n+1);
	long long ans=1; t[n+1]=1e9+1;
	for(long long i=1,j=1;i<=n;i++)
		if(t[i]-t[j]>k)
			ans++,j=i;
	printf("%lld",ans);
}
