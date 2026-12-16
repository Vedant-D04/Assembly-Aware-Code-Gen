#include <algorithm>
#include <cstdio>
using namespace std;

typedef long long ll;
const int MOD = 1e9 + 7, MAXN = 105;
int n, m, res, h[MAXN], v[MAXN], f[MAXN][MAXN];

inline void add(int &x, int y) {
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
    
    // Precompute powers of 2 modulo MOD
    const int P2[31] = {1};
    for (int i = 1; i < 31; ++i) {
        P2[i] = (ll)P2[i - 1] * 2 % MOD;
    }

    // Initialize base case
    for (int j = 1; j <= h[1]; ++j) {
        int exp = v[j] - v[j - 1] - (j == 1);
        int val = (P2[exp] - 1 + MOD) % MOD;
        f[1][j] = (ll)2 * val * P2[v[h[1]] - v[j]] % MOD;
    }
    f[1][h[1] + 1] = 2;

    // Fill DP table
    for (int i = 2; i <= n; ++i) {
        for (int j = 1; j <= h[i - 1]; ++j) {
            add(f[i][min(j, h[i] + 1)], f[i - 1][j]);
        }
        if (h[i] > h[i - 1]) {
            int t = P2[v[h[i]] - v[h[i - 1]]];
            for (int j = 1; j <= h[i - 1]; ++j) {
                f[i][j] = (ll)f[i][j] * t % MOD;
            }
            for (int j = h[i - 1] + 1; j <= h[i]; ++j) {
                int exp = v[j] - v[j - 1];
                int val = (P2[exp] - 1 + MOD) % MOD;
                f[i][j] = (ll)f[i - 1][h[i - 1] + 1] * 2 * val % MOD * P2[v[h[i]] - v[j]] % MOD;
            }
        } else {
            f[i][h[i] + 1] = (ll)f[i][h[i] + 1] * 2 % MOD;
        }
        add(f[i][h[i] + 1], f[i - 1][h[i - 1] + 1] * 2 % MOD);
    }

    // Sum up results
    for (int i = 1; i <= m + 1; ++i) {
        add(res, f[n][i]);
    }
    printf("%d\n", res);
    return 0;
}
