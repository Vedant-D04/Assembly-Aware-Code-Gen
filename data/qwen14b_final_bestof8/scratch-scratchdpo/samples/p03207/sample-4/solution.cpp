#include <cstdio>
int n,p[10],i;
int main()
{
	scanf("%d",&n);
	for(i=0;i<n;i++)
	{
		scanf("%d",&p[i]);
	}
	int maxp=-1,maxpi=-1;
	for(i=0;i<n;i++)
	{
		if(p[i]>maxp)
		{
			maxp=p[i];
			maxpi=i;
		}
	}
	p[maxpi]/=2;
	int sum=0;
	for(i=0;i<n;i++)
	{
		sum+=p[i];
	}
	printf("%d",sum);
	return 0;
}
