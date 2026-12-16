#include <iostream>
#include <algorithm>
#include <vector>
#include <cstring>
using namespace std;

const int N = 100010;
int n, a[N], b[N], c[N], sum[N], f[2][3 * N + 10];

inline void add(int rev, int x, int y) {
    if (x <= 0) return;
    for (; x <= 3 * n + 10; x += x & -x) f[rev][x] += y;
}

inline int getsum(int rev, int x) {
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
    memset(f, 0, sizeof(f));
    add(0, n, 1);
    for (int i = 1; i <= n; i++) {
        ret += (long long)getsum((i + 1) & 1, c[i] - 1);
        ret += (long long)getsum(i & 1, c[i]);
        add(i & 1, c[i], 1);
    }
    return ret;
}

int main() {
    int i, l, r, mid;
    long long k;
    scanf("%d", &n);
    long long sum = 1LL * n * (n + 1) / 2;
    if (sum % 2 == 0) {
        k = sum / 2;
    } else {
        k = sum / 2 + 1;
    }

    for (i = 1; i <= n; i++) scanf("%d", &a[i]), b[i] = a[i];
    sort(b + 1, b + n + 1);
    l = 1; r = n + 1; mid = (l + r) >> 1;
    while (l + 1 < r) {
        if (stat(b[mid]) >= k) {
            l = mid;
        } else {
            r = mid;
        }
        mid = (l + r) >> 1;
    }
    printf("%d\n", b[l]);
    return 0;
}
