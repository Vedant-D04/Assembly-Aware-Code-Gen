#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int MAXN = 2005;
ll dp[MAXN][MAXN];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    ll Z, W;
    cin >> N >> Z >> W;

    vector<ll> a(N + 1);
    for (int i = 1; i <= N; ++i) {
        cin >> a[i];
    }

    // Initialize DP table
    for (int i = 0; i <= N; ++i) {
        for (int j = 0; j <= N; ++j) {
            dp[i][j] = LLONG_MIN;
        }
    }
    dp[0][0] = 0;

    // Fill DP table
    for (int i = 1; i <= N; ++i) {
        for (int j = 0; j <= i; ++j) {
            if (j > 0) {
                dp[i][j] = max(dp[i][j], dp[i - 1][j - 1] + abs(a[i] - a[i - j]));
            }
            if (j < i) {
                dp[i][j] = max(dp[i][j], dp[i - 1][j] + abs(a[i] - a[i - j - 1]));
            }
        }
    }

    // Calculate the result
    ll result = LLONG_MIN;
    for (int i = 0; i <= N; ++i) {
        result = max(result, dp[N][i]);
    }

    cout << result << '\n';

    return 0;
}
