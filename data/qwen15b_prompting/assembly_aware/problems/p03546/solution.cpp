#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MAX_H = 200;
const int MAX_W = 200;
const int MAX_C = 1e3;

int main() {
    int H, W;
    cin >> H >> W;

    vector<vector<int>> c(MAX_H, vector<int>(MAX_W));
    for (int i = 0; i < H; ++i) {
        for (int j = 0; j < W; ++j) {
            cin >> c[i][j];
        }
    }

    vector<vector<int>> dp(H + 1, vector<int>(W + 1, INT_MAX));

    // Initialize the base case
    for (int i = 0; i <= H; ++i) {
        dp[i][0] = 0;
    }

    for (int j = 0; j <= W; ++j) {
        dp[0][j] = 0;
    }

    // Fill the DP table
    for (int i = 1; i <= H; ++i) {
        for (int j = 1; j <= W; ++j) {
            if (c[i - 1][j - 1] == -1) continue;
            for (int k = 0; k <= 9; ++k) {
                if (k != c[i - 1][j - 1]) {
                    dp[i][j] = min(dp[i][j], dp[i - 1][j] + c[i - 1][j - 1] * abs(k - 1));
                }
            }
        }
    }

    cout << dp[H][W] << endl;

    return 0;
}
