#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int MAXN = 200 + 5;
int H, W;
ll a[MAXN][MAXN];
ll dp[2*MAXN][MAXN];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> H >> W;
    for (int i = 1; i <= H; ++i) {
        for (int j = 1; j <= W; ++j) {
            cin >> a[i][j];
        }
    }

    // Initialize the dp array
    memset(dp, 0, sizeof(dp));

    // Base case
    dp[H + W - 2][1] = a[1][1];

    // Fill the dp table
    for (int step = H + W - 3; step >= 0; --step) {
        for (int i = 1; i <= H; ++i) {
            int j = step - i + 1;
            if (j < 1 || j > W) continue;
            dp[step][i] = max(dp[step][i], dp[step + 1][i] + a[i][j]);
            dp[step][i] = max(dp[step][i], dp[step + 1][i - 1] + a[i][j]);
            dp[step][i] = max(dp[step][i], dp[step + 1][i + 1] + a[i][j]);
        }
    }

    // Find the maximum value in the last row
    ll ans = 0;
    for (int i = 1; i <= H; ++i) {
        ans = max(ans, dp[0][i]);
    }

    cout << ans << '\n';

    return 0;
}
