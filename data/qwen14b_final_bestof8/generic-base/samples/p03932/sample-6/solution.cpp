#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int H, W;
    cin >> H >> W;

    vector<vector<int>> grid(H, vector<int>(W));
    for (int i = 0; i < H; ++i) {
        for (int j = 0; j < W; ++j) {
            cin >> grid[i][j];
        }
    }

    vector<vector<int>> dp(H, vector<int>(W, 0));
    dp[0][0] = grid[0][0];

    for (int k = 1; k < H + W - 1; ++k) {
        for (int i = 0; i <= min(k, H - 1); ++i) {
            int j = k - i;
            if (j >= 0 && j < W) {
                if (i > 0) {
                    dp[i][j] = max(dp[i][j], dp[i - 1][j] + grid[i][j]);
                }
                if (j > 0) {
                    dp[i][j] = max(dp[i][j], dp[i][j - 1] + grid[i][j]);
                }
            }
        }
    }

    cout << dp[H - 1][W - 1] << '\n';

    return 0;
}
