#include<cstdio>
#include<algorithm>
using namespace std;
int n,a[1005],ans;
int main(){
	scanf("%d",&n);
	for(int i=0;i<n;++i)
		scanf("%d",&a[i]);
	sort(a,a+n);
	for(int i=0;i<n;++i)
		ans+=a[i]*(n-i-1);
	printf("%d",ans);
	return 0;
}
