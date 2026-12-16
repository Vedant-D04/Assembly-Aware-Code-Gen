#include <cstdio>
#include <algorithm>
using namespace std;

int main(){
	int n;
	scanf("%d",&n);
	int a[n],b[n],c[n];
	for(int i=0;i<n;i++){
		scanf("%d",&a[i]);
	}
	for(int i=0;i<n;i++){
		scanf("%d",&b[i]);
	}
	for(int i=0;i<n;i++){
		scanf("%d",&c[i]);
	}
	sort(a,a+n);
	sort(b,b+n);
	sort(c,c+n);
	long long ans = 0;
	for(int i=0;i<n;i++){
		int t = 0;
		int x = b[i];
		int y = c[n-1];
		while(x<y){
			int mid = (x+y)/2;
			int p = lower_bound(a,a+n,mid) - a;
			int q = lower_bound(c,c+n,mid+1) - c;
			if(q-p>0){
				y = mid;
			}else{
				x = mid + 1;
			}
		}
		int k = lower_bound(c,c+n,x+1) - c;
		ans += k * (n-i-1);
	}
	printf("%lld\n",ans);
	return 0;
}
