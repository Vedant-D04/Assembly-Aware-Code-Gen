#include<stdio.h>
int main()
{
	int n,m,q;
	scanf("%d%d%d",&n,&m,&q);
	int *a=(int *)malloc(q*sizeof(int));
	for(int i=0;i<q;i++)
	{
		scanf("%d",&a[i]);
	}
	int flag=1;
	int *count=(int *)malloc(m*sizeof(int));
	for(int i=0;i<m;i++)
	{
		count[i]=0;
	}
	for(int i=0;i<q;i++)
	{
		count[a[i]-1]++;
		if(count[a[i]-1]>n)
		{
			flag=0;
			break;
		}
	}
	if(flag==1)
	{
		printf("Yes");
	}
	else
	{
		printf("No");
	}
	free(a);
	free(count);
	return 0;
}
