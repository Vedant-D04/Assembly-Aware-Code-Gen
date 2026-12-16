#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

#define int long long

int n;
vector<int> a, b;
vector<pair<int, int>> p;

signed main() {
    cin >> n;
    a.resize(n);
    b.resize(n);
    p.resize(n);
    
    for (int i = 0; i < n; ++i) {
        cin >> a[i] >> b[i];
        p[i] = {a[i] + b[i], i};
    }
    
    sort(p.begin(), p.end());
    
    const int INF = 1LL << 60;
    vector<vector<int>> dp(n + 1, vector<int>(n + 1, INF));
    dp[0][0] = 0;
    
    for (int i = 0; i < n; ++i) {
        int id = p[i].second;
        for (int j = 0; j <= n; ++j) {
            if (dp[i][j] != INF) {
                dp[i + 1][j] = min(dp[i + 1][j], dp[i][j]);
                if (dp[i][j] <= a[id]) {
                    dp[i + 1][j + 1] = min(dp[i + 1][j + 1], dp[i][j] + b[id]);
                }
            }
        }
    }
    
    int res = 0;
    for (int i = 0; i <= n; ++i) {
        if (dp[n][i] != INF) {
            res = i;
        }
    }
    
    cout << res << '\n';
}
