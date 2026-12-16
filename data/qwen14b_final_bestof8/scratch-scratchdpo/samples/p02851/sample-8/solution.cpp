#include <cstdio>
#include <algorithm>

using namespace std;

typedef long long LL;
typedef long double LD;

const int MAXN = 2e5 + 10;

int n, k, ans;
LL a[MAXN];

int main(){
	scanf("%d%d", &n, &k);
	for(int i=1;i<=n;i++){
		scanf("%lld", &a[i]);
		a[i] += a[i-1];
	}
	for(int i=n;i>=1;i--){
		int tmp = (a[i] - 1) % k;
		ans += upper_bound(a+1, a+i, tmp) - lower_bound(a+1, a+i, tmp);
	}
	printf("%d\n", ans);
	return 0;
}
