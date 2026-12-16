#include<stdio.h>
#include<algorithm>
using namespace std;
int n,a[5005],b[5005];
bool cmp(int x,int y){return b[x]>b[y];}
int main()
{
	scanf("%d",&n);
	for(int i=1;i<=n;i++)scanf("%d%d",&a[i],&b[i]);
	for(int i=1;i<=n;i++)a[i]++;
	for(int i=1;i<=n;i++)b[i]++;
	sort(a+1,a+n+1);sort(b+1,b+n+1);
	int ans=0,tmp=0;
	for(int i=n;i>=1;i--)
	{
		if(a[i]<=tmp)break;
		tmp+=b[i];ans++;
	}
	printf("%d",ans);
	return 0;
}
