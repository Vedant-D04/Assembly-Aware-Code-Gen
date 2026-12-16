#include <cstdio>
using namespace std;

int n, f[1 << 20], h[1 << 20];
char s[38];

int main() {
	scanf("%d", &n);
	scanf("%s", s + 1);
	for (int i = 1; i <= (1 << n); ++i) {
		int t = 0;
		for (int j = 1; j <= n; ++j)
			if (i & (1 << (j - 1)))
				t = t * 26 + s[j] - 'a';
			else
				t = t * 26 + s[n + j] - 'a';
		h[t]++;
	}
	long long ans = 0;
	for (int i = 0; i < (1 << n); ++i) {
		f[i] = 1;
		for (int j = 0; j < n; ++j)
			if (!(i & (1 << j))) {
				int t = 0;
				for (int k = 0; k <= j; ++k)
					t = t * 26 + s[n + k + 1] - 'a';
				for (int k = j + 1; k < n; ++k)
					if (i & (1 << k))
						t = t * 26 + s[k + 1] - 'a';
					else
						t = t * 26 + s[n + k + 1] - 'a';
				f[i] *= h[t];
			}
		ans += f[i];
	}
	printf("%lld\n", ans);
	return 0;
}
