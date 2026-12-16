#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;

#define int long long

const int MAXN = 5050;
int n, a[MAXN], b[MAXN], dp[MAXN][MAXN];
pair<int, int> p[MAXN];

signed main() {
    cin >> n;
    for (int i = 0; i < n; ++i) {
        cin >> a[i] >> b[i];
        p[i] = {a[i] + b[i], i};
    }
    sort(p, p + n);

    for (int i = 0; i <= n; ++i) {
        for (int j = 0; j <= n; ++j) {
            dp[i][j] = 1LL << 60;
        }
    }
    dp[0][0] = 0;

    for (int i = 0; i < n; ++i) {
        int id = p[i].second;
        for (int j = 0; j <= n; ++j) {
            if (dp[i][j] == 1LL << 60) continue;
            dp[i + 1][j] = min(dp[i + 1][j], dp[i][j]);
            if (dp[i][j] <= a[id]) {
                dp[i + 1][j + 1] = min(dp[i + 1][j + 1], dp[i][j] + b[id]);
            }
        }
    }

    int res = 0;
    for (int i = 0; i <= n; ++i) {
        if (dp[n][i] != 1LL << 60) {
            res = i;
        }
    }

    cout << res << '\n';
}
