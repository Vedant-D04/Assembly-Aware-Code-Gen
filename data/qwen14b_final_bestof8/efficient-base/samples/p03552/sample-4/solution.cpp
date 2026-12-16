#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    ll Z, W;
    cin >> N >> Z >> W;

    vector<ll> a(N);
    for (int i = 0; i < N; ++i) {
        cin >> a[i];
    }

    // Dynamic programming table
    // dp[i][j] = maximum score X can achieve if there are i cards left and it's player j's turn
    // dp[0][0] = |Z - W|
    // dp[0][1] = |Z - W|
    // dp[i][0] = max(dp[i-1][1], dp[i-2][1], ..., dp[0][1]) + |a[N-i] - W|
    // dp[i][1] = min(dp[i-1][0], dp[i-2][0], ..., dp[0][0]) + |a[N-i] - Z|

    vector<vector<ll>> dp(N+1, vector<ll>(2));
    dp[0][0] = abs(Z - W);
    dp[0][1] = abs(Z - W);

    for (int i = 1; i <= N; ++i) {
        ll max_X = LLONG_MIN;
        ll min_Y = LLONG_MAX;

        for (int j = 0; j < i; ++j) {
            max_X = max(max_X, dp[j][1] + abs(a[N-i] - W));
            min_Y = min(min_Y, dp[j][0] + abs(a[N-i] - Z));
        }

        dp[i][0] = max_X;
        dp[i][1] = min_Y;
    }

    cout << dp[N][0] << '\n';

    return 0;
}
