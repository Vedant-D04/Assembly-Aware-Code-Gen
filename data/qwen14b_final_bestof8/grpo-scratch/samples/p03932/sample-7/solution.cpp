#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int H, W;
    cin >> H >> W;
    
    vector<vector<int>> grid(H, vector<int>(W));
    for (int i = 0; i < H; ++i) {
        for (int j = 0; j < W; ++j) {
            cin >> grid[i][j];
        }
    }
    
    // Initialize DP table
    vector<vector<vector<int>>> dp(H, vector<vector<int>>(W, vector<int>(H + W - 1, 0)));
    
    // Base case: starting point
    dp[0][0][0] = grid[0][0];
    
    // Fill the DP table
    for (int k = 1; k < H + W - 1; ++k) {
        for (int i = 0; i <= min(k, H - 1); ++i) {
            for (int j = 0; j <= min(k, W - 1); ++j) {
                if (i + j != k) continue;
                
                // From left
                if (j > 0) dp[i][j][k] = max(dp[i][j][k], dp[i][j - 1][k - 1] + grid[i][j]);
                // From up
                if (i > 0) dp[i][j][k] = max(dp[i][j][k], dp[i - 1][j][k - 1] + grid[i][j]);
            }
        }
    }
    
    // The answer is the maximum value in the last step
    int maxSouvenirs = 0;
    for (int i = 0; i < H; ++i) {
        for (int j = 0; j < W; ++j) {
            if (i + j == H + W - 2) {
                maxSouvenirs = max(maxSouvenirs, dp[i][j][H + W - 2]);
            }
        }
    }
    
    cout << maxSouvenirs << endl;
    
    return 0;
}
