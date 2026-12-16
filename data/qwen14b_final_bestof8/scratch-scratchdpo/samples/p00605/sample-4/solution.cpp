#include<cstdio>
#include<algorithm>
using namespace std;
int s[100],b[100][100];
int main()
{
	int n,k,i,j,flag,t;
	while(scanf("%d%d",&n,&k),n)
	{
		for(i=0;i<k;i++)
			scanf("%d",s+i);
		for(i=0;i<n;i++)
			for(j=0;j<k;j++)
				scanf("%d",b[i]+j);
		t=1;
		while(t)
		{
			t=0;
			for(i=0;i<n;i++)
			{
				flag=1;
				for(j=0;j<k;j++)
					if(b[i][j]>s[j])
					{
						flag=0;
						break;
					}
				if(flag)
				{
					t=1;
					for(j=0;j<k;j++)
						s[j]-=b[i][j];
					break;
				}
			}
		}
		for(i=0;i<n;i++)
			for(j=0;j<k;j++)
				if(b[i][j]>s[j])
				{
					printf("No\n");
					goto e;
				}
		printf("Yes\n");
e:;
	}
}
