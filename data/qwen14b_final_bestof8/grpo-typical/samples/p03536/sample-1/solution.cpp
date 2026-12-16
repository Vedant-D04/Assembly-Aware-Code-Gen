#include <iostream>
#include <vector>
#include <algorithm>

#define int long long

using namespace std;

int n, a[5050], b[5050], dp[5050][5050];
pair<int, int> p[5050];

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
        for (int j = 0; j <= n; ++j) {
            if (dp[i][j] != 1LL << 60) {
                int id = p[i].second;
                dp[i + 1][j] = min(dp[i + 1][j], dp[i][j]);
                if (dp[i][j] <= a[id]) {
                    dp[i + 1][j + 1] = min(dp[i + 1][j + 1], dp[i][j] + b[id]);
                }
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
