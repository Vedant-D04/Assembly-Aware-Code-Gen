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
    
    // Create a DP table to store the maximum souvenirs collected
    vector<vector<int>> dp(H, vector<int>(W, 0));
    
    // Initialize the starting point
    dp[0][0] = grid[0][0];
    
    // Fill the first row
    for (int j = 1; j < W; ++j) {
        dp[0][j] = dp[0][j - 1] + grid[0][j];
    }
    
    // Fill the first column
    for (int i = 1; i < H; ++i) {
        dp[i][0] = dp[i - 1][0] + grid[i][0];
    }
    
    // Fill the rest of the DP table
    for (int i = 1; i < H; ++i) {
        for (int j = 1; j < W; ++j) {
            dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]) + grid[i][j];
        }
    }
    
    // The answer is the maximum souvenirs collected at the bottom-right corner
    cout << dp[H - 1][W - 1] << '\n';
    
    return 0;
}
