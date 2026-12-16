#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int H, W;
    cin >> H >> W;

    vector<vector<int>> cost(H, vector<int>(W));
    for (int i = 0; i < H; ++i) {
        for (int j = 0; j < W; ++j) {
            cin >> cost[i][j];
        }
    }

    vector<vector<int>> dp(H, vector<int>(W, INT_MAX));

    // Initialize the DP table
    for (int i = 0; i < H; ++i) {
        for (int j = 0; j < W; ++j) {
            if (cost[i][j] == -1) continue;
            dp[i][j] = 0;
        }
    }

    // Fill the DP table
    for (int i = 0; i < H; ++i) {
        for (int j = 0; j < W; ++j) {
            if (cost[i][j] == -1) continue;
            for (int k = 0; k <= 9; ++k) {
                if (k == cost[i][j]) continue;
                if (dp[i][j] + cost[i][j] * abs(k - 1) < dp[i][k]) {
                    dp[i][k] = dp[i][j] + cost[i][j] * abs(k - 1);
                }
            }
        }
    }

    // Find the minimum cost to turn all digits into 1
    int minCost = INT_MAX;
    for (int i = 0; i <= 9; ++i) {
        if (dp[H - 1][i] < minCost) {
            minCost = dp[H - 1][i];
        }
    }

    cout << minCost << endl;

    return 0;
}
