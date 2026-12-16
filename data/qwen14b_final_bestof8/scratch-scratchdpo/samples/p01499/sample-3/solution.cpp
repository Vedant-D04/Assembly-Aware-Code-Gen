#include<cstdio>
int n,m,a,b,ans=1,tot;
__int64 f[100001];
int main()
{
	scanf("%d%d",&n,&m);
	for(int i=1;i<=n;i++)
	{
		scanf("%d",&a);
		if(i==1) b=a;
		else
		{
			if(a>=b)
				tot+=(a-b+1);
			else
			{
				f[tot]++;
				if(tot>m) tot=m;
				ans=ans*f[tot]%1000000007;
				b=a;
				tot=1;
			}
		}
	}
	f[tot]++;
	if(tot>m) tot=m;
	ans=ans*f[tot]%1000000007;
	printf("%d",ans);
	return 0;
}
