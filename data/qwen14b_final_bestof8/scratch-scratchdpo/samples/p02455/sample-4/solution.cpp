#include<cstdio>
int n,m,a[1000005],b[1000005],p=0;
int main()
{
	scanf("%d",&n);
	for(int i=1;i<=n;i++)
	{
		scanf("%d%d",&m,&a[i]);
		if(m==0)
		{
			int flag=1;
			for(int j=1;j<=p;j++)
				if(a[i]==b[j])
				{
					flag=0;
					break;
				}
			if(flag)
			{
				p++;
				b[p]=a[i];
			}
			printf("%d\n",p);
		}
		else
		{
			int ans=0;
			for(int j=1;j<=p;j++)
				if(a[i]==b[j])
				{
					ans=1;
					break;
				}
			printf("%d\n",ans);
		}
	}
	return 0;
}
