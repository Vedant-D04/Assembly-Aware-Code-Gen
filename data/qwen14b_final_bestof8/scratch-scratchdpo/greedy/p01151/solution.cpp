#include<cstdio>
#include<algorithm>
using namespace std;
int n,a[55],b[55];
bool f(int x,int y)
{
	int i,j,k=0;
	for(i=1;i<=x;i++)
		if(b[i])k+=a[i];
	for(i=1;i<=x;i++)
		if(b[i]&&k%a[i]==0)return true;
	return false;
}
void g(int x)
{
	int i,j;
	if(x==n+1)
	{
		for(i=1;i<=n;i++)printf("%d ",a[i]);
		printf("\n");
		exit(0);
	}
	for(i=1;i<=n;i++)
		if(!b[i])
		{
			b[i]=1;
			g(x+1);
			b[i]=0;
		}
}
int main()
{
	int i,j;
	while(scanf("%d",&n),n)
	{
		for(i=1;i<=n;i++)scanf("%d",&a[i]);
		sort(a+1,a+n+1);
		for(i=1;i<=n;i++)b[i]=0;
		g(1);
		printf("No\n");
	}
	return 0;
}
