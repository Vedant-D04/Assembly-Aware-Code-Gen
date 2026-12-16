#include <cstdio>
#include <algorithm>

using namespace std;

typedef long long ll;
const int MOD = 1e9+7;

ll fast_pow(ll a, ll b) {
	ll res = 1;
	while (b) {
		if (b & 1)
			res = res * a % MOD;
		a = a * a % MOD;
		b >>= 1;
	}
	return res;
}

int main() {
	int n, k;
	scanf("%d%d", &n, &k);
	ll ans = 0;
	for (int mask = 0; mask < (1 << n); mask++) {
		int xor_sum = 0;
		int cnt = 0;
		for (int i = 0; i < n; i++) {
			int x;
			scanf("%d", &x);
			if (mask & (1 << i)) {
				xor_sum ^= x;
				cnt++;
			}
		}
		if (xor_sum == k)
			ans = (ans + fast_pow(2, cnt - 1)) % MOD;
	}
	printf("%lld\n", ans);
	return 0;
}
