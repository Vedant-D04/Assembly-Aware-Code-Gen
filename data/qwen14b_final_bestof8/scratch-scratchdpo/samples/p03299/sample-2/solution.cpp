#include <cstdio>
using namespace std;
int n, a[105];
long long f[105], mod = 1e9+7;
int main(){
	scanf("%d", &n);
	for (int i=1;i<=n;i++) scanf("%d", &a[i]);
	f[0] = 1;
	for (int i=1;i<=n;i++){
		f[i] = f[i-1] * 2 % mod;
		if (a[i] > a[i-1]) f[i] = f[i] * (a[i]-a[i-1]+1) % mod;
		else if (a[i] < a[i-1]) f[i] = f[i] * (a[i-1]-a[i]+1) % mod;
	}
	printf("%lld\n", f[n]);
	return 0;
}
