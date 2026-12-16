#include<cstdio>
int main()
{
	int n,x,i;
	scanf("%d%d",&n,&x);
	int a[n];
	for(i=0;i<n;i++)
		scanf("%d",&a[i]);
	for(i=0;i<n;i++)
		x-=a[i];
	int min=a[0];
	for(i=1;i<n;i++)
		if(a[i]<min)
			min=a[i];
	printf("%d\n",n+x/min);
}
