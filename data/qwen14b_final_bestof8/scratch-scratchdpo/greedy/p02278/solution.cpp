#include <cstdio>
#include <algorithm>
using namespace std;
int n,a[1005];
int main(){
	scanf("%d",&n);
	for(int i=0;i<n;i++)scanf("%d",&a[i]);
	sort(a,a+n);
	int ans=0;
	for(int i=0;i<n/2;i++){
		ans+=a[i]+a[n-i-1];
	}
	printf("%d\n",ans);
	return 0;
}
