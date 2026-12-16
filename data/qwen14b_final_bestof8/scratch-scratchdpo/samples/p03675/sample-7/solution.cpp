#include<cstdio>
int main()
{
	int n,x;
	scanf("%d",&n);
	for(int i=1;i<=n;i++)
	{
		scanf("%d",&x);
		if(i&1) printf("%d ",x);
		else printf("%d ",x);
	}
	return 0;
}
