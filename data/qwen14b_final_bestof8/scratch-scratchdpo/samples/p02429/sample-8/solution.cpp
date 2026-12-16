#include<cstdio>
int n,m,a[20],x,y;
char s[1<<28];
int main()
{
	scanf("%d%d",&n,&m);
	for(int i=0;i<m;i++)scanf("%d",&a[i]);
	for(x=0;x<(1<<m);x++)
	{
		y=0;
		for(int i=0;i<m;i++)
			if(x&(1<<i))y|=(1<<a[i]);
		s[y]++;
	}
	for(x=0;x<(1<<n);x++)
	{
		if(s[x])
		{
			printf("%d:",x);
			for(int i=0;i<n;i++)
				if(x&(1<<i))printf(" %d",i);
			printf("\n");
		}
	}
}
