#include <vector>
#include <algorithm>
#include <cstdio>

const int N = 100010;
int n, a[N], b[N], c[N], sum[N], f[2][3 * N + 10];

void add(int rev, int x, int y) {
    if (x <= 0) return;
    for (; x <= 3 * n + 10; x += x & -x) f[rev][x] += y;
}

int getsum(int rev, int x) {
    if (x <= 0) return 0;
    int ret = 0;
    for (; x; x -= x & -x) ret += f[rev][x];
    return ret;
}

long long stat(int x) {
    long long ret = 0;
    for (int i = 1; i <= n; i++) {
        sum[i] = sum[i - 1] + (a[i] >= x);
        c[i] = 2 * sum[i] - i + n;
    }
    std::fill(f[0], f[0] + (3 * n + 10), 0);
    std::fill(f[1], f[1] + (3 * n + 10), 0);
    add(0, n, 1);
    for (int i = 1; i <= n; i++) {
        ret += getsum((i + 1) & 1, c[i] - 1);
        ret += getsum(i & 1, c[i]);
        add(i & 1, c[i], 1);
    }
    return ret;
}

int main() {
    int i, l, r, mid;
    long long k;
    scanf("%d", &n);
    long long total_subsequences = 1LL * n * (n + 1) / 2;
    k = (total_subsequences + 1) / 2;

    for (i = 1; i <= n; i++) scanf("%d", &a[i]), b[i] = a[i];
    std::sort(b + 1, b + n + 1);
    l = 1; r = n + 1; mid = (l + r) >> 1;
    while (l + 1 < r) {
        if (stat(b[mid]) >= k) { l = mid; mid = (l + r) >> 1; }
        else { r = mid; mid = (l + r) >> 1; }
    }
    printf("%d\n", b[l]);
    return 0;
}
