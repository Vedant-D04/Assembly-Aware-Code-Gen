#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int H, W;
    cin >> H >> W;
    vector<vector<int>> a(H, vector<int>(W));
    for (int i = 0; i < H; ++i) {
        for (int j = 0; j < W; ++j) {
            cin >> a[i][j];
        }
    }

    if (H == 1 || W == 1) {
        cout << accumulate(a[0].begin(), a[0].end(), 0);
        return 0;
    }

    vector<vector<int>> dp(H, vector<int>(W, 0));
    dp[0][0] = a[0][0];

    for (int k = 1; k < H + W - 1; ++k) {
        for (int i = max(0, k - W + 1); i <= min(H - 1, k); ++i) {
            int j = k - i;
            if (j < 0 || j >= W) continue;
            int mx = 0;
            if (i > 0) mx = max(mx, dp[i - 1][j]);
            if (j > 0) mx = max(mx, dp[i][j - 1]);
            dp[i][j] = mx + a[i][j];
        }
    }

    cout << dp[H - 1][W - 1];
    return 0;
}
