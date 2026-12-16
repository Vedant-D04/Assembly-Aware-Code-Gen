#include<cstdio>
#include<algorithm>
using namespace std;
int n,a[100005],b[100005],c[100005];
int main()
{
	scanf("%d",&n);
	for(int i=1;i<=n;++i)
	{
		scanf("%d",&a[i]);
		b[i]=a[i];
	}
	sort(b+1,b+n+1);
	int mid=(n+1)/2;
	int ans=b[mid];
	int cnt=0;
	for(int i=1;i<=n;++i)
	{
		if(a[i]<=ans)
			++cnt;
	}
	int sum=0;
	for(int i=1;i<=n;++i)
	{
		sum+=max(0,cnt-(i-1));
	}
	printf("%d\n",sum);
	return 0;
}
