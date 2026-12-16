#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    int n, e, t;
    cin >> n >> e >> t;
    vector<ll> x(n + 1);
    for (int i = 1; i <= n; ++i) cin >> x[i];

    vector<ll> dp(n + 1, LLONG_MAX);
    dp[0] = 0;

    for (int i = 1; i <= n; ++i) {
        ll min_time = LLONG_MAX;
        for (int j = 0; j < i; ++j) {
            ll dist = x[i] - x[j];
            if (2 * dist >= t) {
                min_time = min(min_time, dp[j] + dist + t);
            } else {
                min_time = min(min_time, dp[j] + 3 * dist + t);
            }
        }
        dp[i] = min_time;
    }

    cout << dp[n] + e - x[n] << '\n';
}
