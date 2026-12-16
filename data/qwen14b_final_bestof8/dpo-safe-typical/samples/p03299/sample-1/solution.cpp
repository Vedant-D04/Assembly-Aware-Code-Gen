#include <algorithm>
#include <cstdio>
using namespace std;

typedef long long ll;
const int MOD = 1e9 + 7, MAXN = 105;
int n, m, res, h[MAXN], v[MAXN], f[MAXN][MAXN];
int pow2[MAXN * MAXN];

inline void inc(int &x, int y) {
    x += y;
    if (x >= MOD) x -= MOD;
}

int main() {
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

    pow2[0] = 1;
    for (int i = 1; i <= 2 * MAXN; ++i) {
        pow2[i] = (ll)pow2[i - 1] * 2 % MOD;
    }

    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= h[i]; ++j) {
            f[i][j] = (ll)2 * (pow2[v[j] - v[j - 1] - (j == 1)] - 1) * pow2[v[h[i]] - v[j]] % MOD;
        }
        f[i][h[i] + 1] = 2;
        for (int j = 1; j <= h[i - 1]; ++j) {
            inc(f[i][min(j, h[i] + 1)], f[i - 1][j]);
        }
        if (h[i] > h[i - 1]) {
            int t = pow2[v[h[i]] - v[h[i - 1]]];
            for (int j = 1; j <= h[i - 1]; ++j) {
                f[i][j] = (ll)f[i][j] * t % MOD;
            }
            for (int j = h[i - 1] + 1; j <= h[i]; ++j) {
                f[i][j] = (ll)f[i - 1][h[i - 1] + 1] * 2 * (pow2[v[j] - v[j - 1]] - 1) % MOD * pow2[v[h[i]] - v[j]] % MOD;
            }
        } else {
            f[i][h[i] + 1] = (ll)f[i][h[i] + 1] * 2 % MOD;
        }
        inc(f[i][h[i] + 1], f[i - 1][h[i - 1] + 1] * 2 % MOD);
    }

    for (int i = 1; i <= m + 1; ++i) {
        inc(res, f[n][i]);
    }
    printf("%d\n", res);
    return 0;
}
