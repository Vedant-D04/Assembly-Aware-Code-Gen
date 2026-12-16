#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int H, W;
    cin >> H >> W;

    vector<vector<int>> grid(H, vector<int>(W));
    for (int i = 0; i < H; ++i) {
        for (int j = 0; j < W; ++j) {
            cin >> grid[i][j];
        }
    }

    // Create a DP table where dp[i][j] represents the maximum souvenirs collected
    // when Sigma is at (i, j) and Sugim is at (i, j).
    vector<vector<int>> dp(H, vector<int>(W, 0));

    // Initialize the starting point.
    dp[0][0] = grid[0][0];

    // Fill the DP table.
    for (int i = 0; i < H; ++i) {
        for (int j = 0; j < W; ++j) {
            if (i > 0) {
                dp[i][j] = max(dp[i][j], dp[i - 1][j] + grid[i][j]);
            }
            if (j > 0) {
                dp[i][j] = max(dp[i][j], dp[i][j - 1] + grid[i][j]);
            }
        }
    }

    // The answer is the maximum souvenirs collected when both reach the bottom-right corner.
    cout << dp[H - 1][W - 1] << '\n';

    return 0;
}
