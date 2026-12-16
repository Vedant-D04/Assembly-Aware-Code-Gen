#include <cstdio>
#include <vector>
#include <algorithm>
#include <numeric>
#include <immintrin.h>

const int MAXN = 100010;

int n, a[MAXN], b[MAXN], c[MAXN];
long long sum[MAXN], f[2][MAXN * 3 + 10];

inline void add(int rev, int x, int y) {
    if (x <= 0) return;
    for (; x <= MAXN * 3 + 10; x += x & -x) f[rev][x] += y;
}

inline int getsum(int rev, int x) {
    if (x <= 0) return 0;
    int ret = 0;
    for (; x; x -= x & -x) ret += f[rev][x];
    return ret;
}

long long stat(int x) {
    long long ret = 0;
    for (int i = 1; i <= n; ++i) {
        sum[i] = sum[i - 1] + (a[i] >= x);
        c[i] = 2 * sum[i] - i + n;
    }
    std::fill_n(f[0], MAXN * 3 + 10, 0);
    add(0, n, 1);
    for (int i = 1; i <= n; ++i) {
        ret += getsum((i + 1) & 1, c[i] - 1);
        ret += getsum(i & 1, c[i]);
        add(i & 1, c[i], 1);
    }
    return ret;
}

int main() {
    scanf("%d", &n);
    long long k = (n * (n + 1)) / 2 + (n * (n + 1)) % 2;
    for (int i = 1; i <= n; ++i) {
        scanf("%d", &a[i]);
        b[i] = a[i];
    }
    std::sort(b + 1, b + n + 1);
    int l = 1, r = n + 1, mid;
    while (l + 1 < r) {
        mid = (l + r) >> 1;
        if (stat(b[mid]) >= k) {
            l = mid;
        } else {
            r = mid;
        }
    }
    printf("%d\n", b[l]);
    return 0;
}
