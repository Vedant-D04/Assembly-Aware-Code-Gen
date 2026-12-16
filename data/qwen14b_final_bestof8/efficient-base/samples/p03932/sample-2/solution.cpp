#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MAXN = 200;
int H, W;
int grid[MAXN][MAXN];
long long dp[2 * MAXN + 1][2 * MAXN + 1];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> H >> W;
    for (int i = 0; i < H; ++i) {
        for (int j = 0; j < W; ++j) {
            cin >> grid[i][j];
        }
    }

    // Initialize dp array
    for (int i = 0; i <= 2 * MAXN; ++i) {
        for (int j = 0; j <= 2 * MAXN; ++j) {
            dp[i][j] = -1;
        }
    }
    dp[H][W] = 0;

    // Fill dp array
    for (int step = 1; step <= H + W - 2; ++step) {
        for (int i = 0; i <= step; ++i) {
            int j = step - i;
            if (i >= 1 && i <= H && j >= 1 && j <= W) {
                if (dp[i - 1][j] != -1) {
                    dp[i][j] = max(dp[i][j], dp[i - 1][j] + grid[i - 1][j - 1]);
                }
                if (dp[i][j - 1] != -1) {
                    dp[i][j] = max(dp[i][j], dp[i][j - 1] + grid[i - 1][j - 1]);
                }
            }
            if (i >= 0 && i < H && j > 0 && j <= W) {
                if (dp[i + 1][j] != -1) {
                    dp[i][j] = max(dp[i][j], dp[i + 1][j] + grid[i][j - 1]);
                }
                if (dp[i][j + 1] != -1) {
                    dp[i][j] = max(dp[i][j], dp[i][j + 1] + grid[i][j - 1]);
                }
            }
        }
    }

    cout << dp[H][W] << '\n';
    return 0;
}
