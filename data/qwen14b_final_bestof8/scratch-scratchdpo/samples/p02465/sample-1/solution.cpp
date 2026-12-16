#include<cstdio>
int a[200001],b[200001];
int main()
{
	int i,j,n,m;
	scanf("%d",&n);
	for(i=0;i<n;i++)
		scanf("%d",&a[i]);
	scanf("%d",&m);
	for(i=0;i<m;i++)
		scanf("%d",&b[i]);
	i=j=0;
	while(i<n&&j<m)
	{
		if(a[i]==b[j])
			i++,j++;
		else if(a[i]<b[j])
			printf("%d\n",a[i++]);
		else
			j++;
	}
	while(i<n)
		printf("%d\n",a[i++]);
	return 0;
}
