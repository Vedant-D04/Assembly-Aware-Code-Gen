#include <stdio.h>
#include <algorithm>
using namespace std;
int n,m,a[105],b[105];
bool cmp(int x,int y){return x>y;}
int main()
{
	while(scanf("%d%d",&n,&m)!=EOF&&n)
	{
		int tara=0,hanako=0;
		for(int i=0;i<n;i++)
			scanf("%d",&a[i]),tara+=a[i];
		for(int i=0;i<m;i++)
			scanf("%d",&b[i]),hanako+=b[i];
		sort(a,a+n,cmp);
		sort(b,b+m);
		if(tara==hanako)
			printf("-1\n");
		else if(tara>hanako)
		{
			bool flag=true;
			for(int i=0;i<n&&flag;i++)
				for(int j=0;j<m&&flag;j++)
					if(tara-a[i]+b[j]==hanako-b[j]+a[i])
						printf("%d %d\n",a[i],b[j]),flag=false;
			if(flag)
				printf("-1\n");
		}
		else
		{
			bool flag=true;
			for(int i=0;i<n&&flag;i++)
				for(int j=0;j<m&&flag;j++)
					if(tara-a[i]+b[j]==hanako-b[j]+a[i])
						printf("%d %d\n",a[i],b[j]),flag=false;
			if(flag)
				printf("-1\n");
		}
	}
	return 0;
}
