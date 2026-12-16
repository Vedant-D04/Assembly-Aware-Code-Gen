#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int INF = 1e9 + 7;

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
    vector<vector<vector<int>>> dp(H, vector<vector<int>>(W, vector<int>(W * 2 + 1, -INF)));
    dp[0][0][0] = grid[0][0];
    
    for (int i = 0; i < H; ++i) {
        for (int j = 0; j < W; ++j) {
            for (int k = 0; k <= W * 2; ++k) {
                if (dp[i][j][k] == -INF) continue;
                
                // Move right
                if (j + 1 < W) {
                    dp[i][j + 1][k + 1] = max(dp[i][j + 1][k + 1], dp[i][j][k] + grid[i][j + 1]);
                }
                
                // Move down
                if (i + 1 < H) {
                    dp[i + 1][j][k + 1] = max(dp[i + 1][j][k + 1], dp[i][j][k] + grid[i + 1][j]);
                }
            }
        }
    }
    
    int maxSouvenirs = 0;
    for (int k = 0; k <= W * 2; ++k) {
        maxSouvenirs = max(maxSouvenirs, dp[H - 1][W - 1][k]);
    }
    
    cout << maxSouvenirs << endl;
    
    return 0;
}
