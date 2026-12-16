#include <cstdio>
#include <algorithm>
using namespace std;

typedef long long ll;
const int P = 1e9 + 7, N = 105;
int n, m, res, h[N], v[N], f[N][N], pow2[2 * N];

inline int add(int x, int y) {
    return (x + y >= P) ? (x + y - P) : (x + y);
}

inline int mul(int x, int y) {
    return (ll)x * y % P;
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
    for (int i = 1; i < 2 * N; ++i) {
        pow2[i] = mul(pow2[i - 1], 2);
    }
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= h[i]; ++j) {
            if (j == 1) {
                f[i][j] = mul(2, pow2[v[j] - 1] - 1);
            } else {
                f[i][j] = mul(2, mul(pow2[v[j] - v[j - 1] - 1] - 1, pow2[v[h[i]] - v[j]]));
            }
        }
        f[i][h[i] + 1] = 2;
        for (int j = 1; j <= h[i - 1]; ++j) {
            f[i][min(j, h[i] + 1)] = add(f[i][min(j, h[i] + 1)], f[i - 1][j]);
        }
        if (h[i] > h[i - 1]) {
            int t = pow2[v[h[i]] - v[h[i - 1]]];
            for (int j = 1; j <= h[i - 1]; ++j) {
                f[i][j] = mul(f[i][j], t);
            }
            for (int j = h[i - 1] + 1; j <= h[i]; ++j) {
                f[i][j] = mul(mul(f[i - 1][h[i - 1] + 1], 2), mul(pow2[v[j] - v[j - 1] - 1] - 1, pow2[v[h[i]] - v[j]]));
            }
        } else {
            f[i][h[i] + 1] = mul(f[i][h[i] + 1], 2);
        }
        f[i][h[i] + 1] = add(f[i][h[i] + 1], mul(f[i - 1][h[i - 1] + 1], 2));
    }
    for (int i = 1; i <= m + 1; ++i) {
        res = add(res, f[n][i]);
    }
    printf("%d\n", res);
    return 0;
}
