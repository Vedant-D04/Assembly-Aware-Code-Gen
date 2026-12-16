#include <bits/stdc++.h>
using namespace std;

int main() {
    int H, W;
    cin >> H >> W;
    vector<vector<int>> a(H, vector<int>(W));
    for (int i = 0; i < H; ++i) {
        for (int j = 0; j < W; ++j) {
            cin >> a[i][j];
        }
    }

    // DP table to store the maximum souvenirs collected
    vector<vector<int>> dp(H, vector<int>(W, 0));

    // Initialize the starting point
    dp[0][0] = a[0][0];

    // Fill the DP table
    for (int i = 0; i < H; ++i) {
        for (int j = 0; j < W; ++j) {
            if (i > 0) dp[i][j] = max(dp[i][j], dp[i-1][j] + a[i][j]);
            if (j > 0) dp[i][j] = max(dp[i][j], dp[i][j-1] + a[i][j]);
        }
    }

    cout << dp[H-1][W-1] << endl;
    return 0;
}
