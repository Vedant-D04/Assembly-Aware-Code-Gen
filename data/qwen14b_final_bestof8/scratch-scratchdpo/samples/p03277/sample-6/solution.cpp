#include<cstdio>
int n,a[100005],b[100005];
void add(int x)
{
	int p=0;
	while(x!=b[p])
		if(b[p]<x)
			p=p*2+2;
		else
			p=p*2+1;
	b[p]++;
}
int main()
{
	scanf("%d",&n);
	for(int i=1;i<=n;i++)
		scanf("%d",&a[i]);
	int mid=a[1],cnt=1;
	for(int i=2;i<=n;i++)
	{
		add(a[i]);
		if(b[mid*2+1]>b[mid*2+2])
			mid++;
		else if(b[mid*2+1]<b[mid*2+2])
			mid--;
		cnt++;
	}
	printf("%d",mid);
	return 0;
}
