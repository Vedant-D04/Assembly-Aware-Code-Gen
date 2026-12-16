#include <cstdio>
#include <algorithm>
using namespace std;
int f[1 << 18];
int main() {
    int n, i, j, k, s;
    char c[36];
    scanf("%d%s", &n, c);
    for (i = 0; i < (1 << n); ++i) {
        k = 0; s = i;
        for (j = 0; j < n; ++j) {
            if (s & 1) {
                k = k * 2 + c[j] - 'a' + 1;
                k = k * 2 + c[n * 2 - 1 - j] - 'a' + 1;
            } else {
                k = k * 2 + c[n * 2 - 1 - j] - 'a' + 1;
                k = k * 2 + c[j] - 'a' + 1;
            }
            s >>= 1;
        }
        f[k]++;
    }
    int ans = 0;
    for (i = 0; i < (1 << (n * 2)); ++i) ans += f[i] * f[i];
    printf("%d\n", ans);
    return 0;
}
