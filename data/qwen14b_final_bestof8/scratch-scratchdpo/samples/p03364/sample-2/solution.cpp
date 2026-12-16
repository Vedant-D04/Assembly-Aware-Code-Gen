#include<cstdio>
int n,t=0;
char a[310][310];
main()
{
	scanf("%d",&n);
	for(int i=1;i<=n;i++)
		scanf("%s",a[i]+1);
	for(int i=0;i<n;i++)
		for(int j=0;j<n;j++)
		{
			int ok=1;
			for(int x=1;x<=n;x++)
				for(int y=1;y<=n;y++)
					if(a[(x+i-1)%n+1][(y+j-1)%n+1]!=a[(y+j-1)%n+1][(x+i-1)%n+1])
					{
						ok=0;
						break;
					}
			if(ok)t++;
		}
	printf("%d",t);
}
