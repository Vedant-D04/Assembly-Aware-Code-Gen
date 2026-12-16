#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll MOD = 1e9 + 7;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll n, a, b;
    cin >> n >> a >> b;

    vector<ll> s(n);
    for (ll &x : s) cin >> x;

    // dp[i][j] means the number of ways to partition the first i elements
    // where the last element in X is s[j]
    vector<vector<ll>> dp(n + 1, vector<ll>(n, 0));
    dp[0][0] = 1;

    for (ll i = 1; i <= n; ++i) {
        for (ll j = 0; j < n; ++j) {
            if (dp[i - 1][j] == 0) continue;
            // Add s[i-1] to X
            dp[i][j] = (dp[i][j] + dp[i - 1][j]) % MOD;
            // Add s[i-1] to Y
            if (s[i - 1] - s[j] >= b) {
                dp[i][j] = (dp[i][j] + dp[i - 1][j]) % MOD;
            }
            // Add s[i-1] to X and update the last element in X
            if (j == n - 1 || s[j + 1] - s[j] >= a) {
                dp[i][j + 1] = (dp[i][j + 1] + dp[i - 1][j]) % MOD;
            }
        }
    }

    ll result = 0;
    for (ll i = 0; i < n; ++i) {
        result = (result + dp[n][i]) % MOD;
    }

    cout << result << '\n';

    return 0;
}
