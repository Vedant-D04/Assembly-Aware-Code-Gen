#include <algorithm>
#include <cstdio>
using namespace std;
typedef long long ll;
const int P = 1e9 + 7, N = 105;
inline int fpow(int a, int t) {
    static int r;
    for (r = 1; t; t >>= 1, a = (ll)a * a % P)
        if (t & 1) r = (ll)r * a % P;
    return r;
}
int n, m, res, h[N], v[N], f[N][N];
inline void inc(int &x, int y) { x += y; if (x >= P) x -= P; }
int main() {
    scanf("%d", &n);
    for (int i = 1; i <= n; ++i) scanf("%d", h + i), v[i] = h[i];
    sort(v + 1, v + n + 1);
    m = unique(v + 1, v + n + 1) - v - 1;
    for (int i = 1; i <= n; ++i) h[i] = lower_bound(v + 1, v + m + 1, h[i]) - v;
    for (int i = 1; i <= n; ++i) {
        int lim = h[i];
        for (int j = 1; j <= lim; ++j) {
            int diff = v[j] - v[j - 1] - (j == 1);
            int exp = v[lim] - v[j];
            f[i][j] = (ll)2 * (fpow(2, diff) - 1) * fpow(2, exp) % P;
        }
        f[i][lim + 1] = 2;
    }
    for (int i = 2; i <= n; ++i) {
        int lim1 = h[i - 1], lim2 = h[i];
        for (int j = 1; j <= lim1; ++j) inc(f[i][min(j, lim2 + 1)], f[i - 1][j]);
        if (lim2 > lim1) {
            int t = fpow(2, v[lim2] - v[lim1]);
            for (int j = 1; j <= lim1; ++j) f[i][j] = (ll)f[i][j] * t % P;
            for (int j = lim1 + 1; j <= lim2; ++j) {
                int diff = v[j] - v[j - 1];
                int exp = v[lim2] - v[j];
                f[i][j] = (ll)f[i - 1][lim1 + 1] * 2 * (fpow(2, diff) - 1) % P * fpow(2, exp) % P;
            }
        } else (f[i][lim2 + 1] <<= 1) %= P;
        inc(f[i][lim2 + 1], f[i - 1][lim1 + 1] * 2 % P);
    }
    for (int i = 1; i <= m + 1; ++i) inc(res, f[n][i]);
    printf("%d\n", res);
}
