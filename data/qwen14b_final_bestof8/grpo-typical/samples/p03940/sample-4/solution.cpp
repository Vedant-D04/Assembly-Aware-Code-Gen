#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false); cin.tie(0);

    int n; ll e, t;
    cin >> n >> e >> t;
    vector<ll> x(n + 1);
    for (int i = 1; i <= n; ++i) cin >> x[i];

    vector<ll> dp(n + 1, LLONG_MAX);
    dp[0] = 0;

    vector<pair<ll, int>> near, far;

    for (int i = 1; i <= n; ++i) {
        while (!near.empty()) {
            auto [val, j] = near.front();
            if (2 * (x[i] - x[j + 1]) >= t) {
                near.erase(near.begin());
                far.push_back({dp[j] - x[j] - 2 * x[j + 1], j});
            } else {
                dp[i] = min(dp[i], dp[j] - x[j] + x[i] + t);
                break;
            }
        }
        if (!far.empty()) {
            auto [val, j] = far.front();
            dp[i] = min(dp[i], val + 3 * x[i]);
        }
        near.push_back({dp[i] - x[i], i});
        sort(near.begin(), near.end());
    }

    cout << dp[n] + e - x[n] << '\n';
}
