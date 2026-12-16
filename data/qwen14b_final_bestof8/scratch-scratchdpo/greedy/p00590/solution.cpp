#include<cstdio>
using namespace std;
int n,m,a[10005],b[10005];
int main()
{
	while(scanf("%d",&n)!=EOF)
	{
		m=0;
		for(int i=2;i<=n;i++)
		{
			int flag=1;
			for(int j=2;j*j<=i;j++)
				if(i%j==0)
				{
					flag=0;
					break;
				}
			if(flag)
			{
				a[m]=i;
				b[m++]=n-i+1;
			}
		}
		int ans=0;
		for(int i=0;i<m;i++)
			if(a[i]==b[i])
				ans++;
			else if(a[i]<b[i])
				ans+=2;
		printf("%d\n",ans);
	}
	return 0;
}
