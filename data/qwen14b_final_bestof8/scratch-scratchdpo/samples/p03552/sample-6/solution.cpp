#include <cstdio>
#include <algorithm>
using namespace std;

int n, x, y, a[2001], b[2001];

int main(){
	scanf("%d%d%d", &n, &x, &y);
	for(int i=1;i<=n;i++){
		scanf("%d", &a[i]);
	}
	sort(a+1, a+n+1);
	b[n]=a[n];
	for(int i=n-1;i>=1;i--){
		b[i]=max(b[i+1], a[i]);
	}
	int ans=0;
	for(int i=1;i<=n;i+=2){
		ans=max(ans, abs(b[i+1]-x));
		x=b[i];
	}
	for(int i=1;i<=n;i+=2){
		ans=min(ans, abs(b[i+1]-y));
		y=b[i];
	}
	printf("%d\n", ans);
	return 0;
}
