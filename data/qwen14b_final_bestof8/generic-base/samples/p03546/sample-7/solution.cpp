#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MAXN = 200;
const int MAXD = 10;

int H, W;
int cost[MAXN][MAXD];
int grid[MAXN][MAXN];

int dp[MAXN][MAXN][MAXD];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> H >> W;
    for (int i = 0; i < MAXD; ++i) {
        for (int j = 0; j < MAXD; ++j) {
            cin >> cost[i][j];
        }
    }

    for (int i = 0; i < H; ++i) {
        for (int j = 0; j < W; ++j) {
            cin >> grid[i][j];
        }
    }

    for (int i = 0; i < H; ++i) {
        for (int j = 0; j < W; ++j) {
            for (int d = 0; d < MAXD; ++d) {
                if (grid[i][j] == -1) {
                    dp[i][j][d] = 0;
                } else {
                    dp[i][j][d] = cost[grid[i][j]][d];
                }
            }
        }
    }

    for (int k = 0; k < H * W; ++k) {
        for (int i = 0; i < H; ++i) {
            for (int j = 0; j < W; ++j) {
                for (int d = 0; d < MAXD; ++d) {
                    if (grid[i][j] == -1) continue;
                    int ni = i + (k % W == W - 1);
                    int nj = (j + 1) % W;
                    for (int nd = 0; nd < MAXD; ++nd) {
                        dp[ni][nj][d] = min(dp[ni][nj][d], dp[i][j][nd] + cost[nd][d]);
                    }
                }
            }
        }
    }

    int result = INT_MAX;
    for (int d = 0; d < MAXD; ++d) {
        result = min(result, dp[H-1][W-1][d]);
    }

    cout << result << '\n';

    return 0;
}
