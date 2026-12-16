#include<cstdio>
#include<algorithm>
using namespace std;
const int MAXN=100010;
int n,a[MAXN],b[MAXN*MAXN];
int main()
{
	scanf("%d",&n);
	for(int i=1;i<=n;i++) scanf("%d",&a[i]);
	int tot=0;
	for(int i=1;i<=n;i++)
	{
		for(int j=i;j<=n;j++)
		{
			b[++tot]=a[j];
		}
		sort(b+1,b+tot+1);
		a[i]=b[(tot+1)/2];
		tot=0;
	}
	sort(a+1,a+n+1);
	printf("%d\n",a[(n+1)/2]);
	return 0;
}
