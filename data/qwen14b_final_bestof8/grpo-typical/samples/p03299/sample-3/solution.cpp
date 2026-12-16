#include <algorithm>
#include <cstdio>
using namespace std;

typedef long long ll;
const int P = 1e9 + 7, N = 105;
int pow2[2 * N];

inline int fpow(int a, int t) {
    int r = 1;
    while (t) {
        if (t & 1) r = (ll)r * a % P;
        a = (ll)a * a % P;
        t >>= 1;
    }
    return r;
}

inline void init_pow2() {
    pow2[0] = 1;
    for (int i = 1; i < 2 * N; ++i) {
        pow2[i] = (ll)pow2[i - 1] * 2 % P;
    }
}

inline void inc(int& x, int y) {
    x += y;
    if (x >= P) x -= P;
}

int n, m, res, h[N], v[N], f[N][N];

int main() {
    init_pow2();
    scanf("%d", &n);
    for (int i = 1; i <= n; ++i) {
        scanf("%d", h + i);
        v[i] = h[i];
    }
    sort(v + 1, v + n + 1);
    m = unique(v + 1, v + n + 1) - v - 1;
    for (int i = 1; i <= n; ++i) {
        h[i] = lower_bound(v + 1, v + m + 1, h[i]) - v;
    }
    for (int i = 1, j = 1; j <= h[i]; ++j) {
        f[i][j] = (ll)2 * (pow2[v[j] - v[j - 1] - (j == 1)] - 1) * pow2[v[h[i]] - v[j]] % P;
    }
    f[i][h[i] + 1] = 2;
    for (int i = 2; i <= n; ++i) {
        for (int j = 1; j <= h[i - 1]; ++j) {
            inc(f[i][min(j, h[i] + 1)], f[i - 1][j]);
        }
        if (h[i] > h[i - 1]) {
            int t = pow2[v[h[i]] - v[h[i - 1]]];
            for (int j = 1; j <= h[i - 1]; ++j) {
                f[i][j] = (ll)f[i][j] * t % P;
            }
            for (int j = h[i - 1] + 1; j <= h[i]; ++j) {
                f[i][j] = (ll)f[i - 1][h[i - 1] + 1] * 2 * (pow2[v[j] - v[j - 1]] - 1) % P * pow2[v[h[i]] - v[j]] % P;
            }
        } else {
            f[i][h[i] + 1] = (ll)f[i][h[i] + 1] << 1 % P;
        }
        inc(f[i][h[i] + 1], f[i - 1][h[i - 1] + 1] * 2 % P);
    }
    for (int i = 1; i <= m + 1; ++i) {
        inc(res, f[n][i]);
    }
    printf("%d\n", res);
    return 0;
}
