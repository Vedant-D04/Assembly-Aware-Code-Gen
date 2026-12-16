#include<cstdio>
#include<algorithm>
using namespace std;
int n,a[100010],f[200010];
int main()
{
	scanf("%d",&n);
	for(int i=1;i<=n;i++)
		scanf("%d",&a[i]);
	sort(a+1,a+n+1);
	int mid=a[n/2+1];
	for(int i=1;i<=n;i++)
		f[a[i]+100000]++;
	printf("%d\n",*max_element(f,f+200010));
	return 0;
}
