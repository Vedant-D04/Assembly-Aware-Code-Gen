#include<cstdio>
#include<algorithm>
#define N 5005
using namespace std;
int n,h[N],p[N],a,b,tot;
int main()
{
	scanf("%d",&n);
	for (int i=1;i<=n;i++)
		scanf("%d%d",h+i,p+i);
	sort(h+1,h+n+1); sort(p+1,p+n+1);
	for (int i=n;i;i--)
		if (tot<=h[i])
			a++,tot+=p[a];
	for (int i=1;i<=n;i++)
		if (tot<=h[i])
			b++,tot+=p[b];
	printf("%d\n",max(a,b));
	return 0;
}
