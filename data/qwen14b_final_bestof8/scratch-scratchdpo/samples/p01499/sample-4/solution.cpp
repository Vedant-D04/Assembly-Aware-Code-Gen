#include <cstdio>
#include <algorithm>

using namespace std;

const int MAXN = 100000 + 10;
const int MOD = 1000000007;

int n, t, a[MAXN];
int f[MAXN];

int main()
{
	scanf("%d%d", &n, &t);
	for (int i = 1; i <= n; ++i)
		scanf("%d", &a[i]);
	sort(a+1, a+n+1);
	f[0] = 1;
	for (int i = 1; i <= n; ++i)
	{
		f[i] = 0;
		for (int j = i-1; j >= 0 && a[i]-a[j] <= t; --j)
			f[i] = (f[i] + f[j]) % MOD;
	}
	printf("%d\n", f[n]);
	return 0;
}
