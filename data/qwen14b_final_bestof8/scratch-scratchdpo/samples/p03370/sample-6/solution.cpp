#include <stdio.h>
int main()
{
	int n,x;
	scanf("%d%d",&n,&x);
	int min=1001,a[100];
	for(int i=0;i<n;i++)
	{
		scanf("%d",&a[i]);
		if(min>a[i])
			min=a[i];
	}
	x-=min*n;
	printf("%d",n+x/min);
}
