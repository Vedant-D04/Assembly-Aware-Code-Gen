#include<cstdio>
#include<algorithm>
using namespace std;
int n,t,x,ans=1,mod=1000000007;
int main()
{
	scanf("%d%d",&n,&t);
	for(int i=1;i<=n;++i)
	{
		scanf("%d",&x);
		if(i==1||x>=a[i-1]) ans=(ans*(x-a[i-1]+1))%mod;
		else if(x+t>=a[i-1]) ans=(ans*(x+t-a[i-1]+1))%mod;
		else ans=0;
	}
	printf("%d\n",ans);
	return 0;
}
