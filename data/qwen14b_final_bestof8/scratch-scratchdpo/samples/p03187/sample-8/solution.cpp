#include<cstdio>
#include<algorithm>
using namespace std;
int x[200005];
int main(){
	int n,l;
	scanf("%d%d",&l,&n);
	for(int i=0;i<n;i++)scanf("%d",x+i);
	x[n]=l;
	sort(x,x+n);
	long long ans=0;
	for(int i=0;i<n;i++)
		ans+=max(x[i]-x[i-1],l-x[i]+x[i-1]);
	printf("%lld\n",ans);
	return 0;
}
