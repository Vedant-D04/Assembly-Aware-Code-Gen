#include <cstdio>
#include <cstring>
using namespace std;
char s[100005], t[100005];
int main() {
	int n, m;
	scanf("%d%d%s%s", &n, &m, s, t);
	for (int i = 1; i <= 100000; ++i) {
		if (i % n == 0 && i % m == 0) {
			bool ok = true;
			for (int j = 0; j < n; ++j)
				if (s[j] != s[j * (i / n)])
					ok = false;
			for (int j = 0; j < m; ++j)
				if (t[j] != t[j * (i / m)])
					ok = false;
			if (ok) {
				printf("%d\n", i);
				return 0;
			}
		}
	}
	printf("-1\n");
	return 0;
}
