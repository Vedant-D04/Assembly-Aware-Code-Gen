#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int H, W;
    cin >> H >> W;
    
    vector<vector<int>> grid(H + 1, vector<int>(W + 1));
    for (int i = 1; i <= H; ++i) {
        for (int j = 1; j <= W; ++j) {
            cin >> grid[i][j];
        }
    }
    
    const int INF = 1e9;
    vector<vector<vector<int>>> dp(H + 1, vector<vector<int>>(W + 1, vector<int>(H + W, -INF)));
    dp[1][1][0] = grid[1][1];
    
    for (int k = 0; k < H + W - 2; ++k) {
        for (int i = 1; i <= H; ++i) {
            for (int j = 1; j <= W; ++j) {
                if (dp[i][j][k] == -INF) continue;
                
                // Possible moves for Sigma
                if (i > 1 && dp[i - 1][j][k + 1] < dp[i][j][k] + grid[i - 1][j]) {
                    dp[i - 1][j][k + 1] = dp[i][j][k] + grid[i - 1][j];
                }
                if (i < H && dp[i + 1][j][k + 1] < dp[i][j][k] + grid[i + 1][j]) {
                    dp[i + 1][j][k + 1] = dp[i][j][k] + grid[i + 1][j];
                }
                if (j > 1 && dp[i][j - 1][k + 1] < dp[i][j][k] + grid[i][j - 1]) {
                    dp[i][j - 1][k + 1] = dp[i][j][k] + grid[i][j - 1];
                }
                if (j < W && dp[i][j + 1][k + 1] < dp[i][j][k] + grid[i][j + 1]) {
                    dp[i][j + 1][k + 1] = dp[i][j][k] + grid[i][j + 1];
                }
                
                // Possible moves for Sugim
                if (i > 1 && dp[i - 1][j][k + 1] < dp[i][j][k] + grid[i - 1][j]) {
                    dp[i - 1][j][k + 1] = dp[i][j][k] + grid[i - 1][j];
                }
                if (i < H && dp[i + 1][j][k + 1] < dp[i][j][k] + grid[i + 1][j]) {
                    dp[i + 1][j][k + 1] = dp[i][j][k] + grid[i + 1][j];
                }
                if (j > 1 && dp[i][j - 1][k + 1] < dp[i][j][k] + grid[i][j - 1]) {
                    dp[i][j - 1][k + 1] = dp[i][j][k] + grid[i][j - 1];
                }
                if (j < W && dp[i][j + 1][k + 1] < dp[i][j][k] + grid[i][j + 1]) {
                    dp[i][j + 1][k + 1] = dp[i][j][k] + grid[i][j + 1];
                }
            }
        }
    }
    
    int result = -INF;
    for (int k = 0; k < H + W; ++k) {
        result = max(result, dp[H][W][k]);
    }
    
    cout << result << endl;
    
    return 0;
}
