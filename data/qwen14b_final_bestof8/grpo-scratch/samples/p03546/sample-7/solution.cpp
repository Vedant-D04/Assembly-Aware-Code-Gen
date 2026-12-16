#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MAXN = 200;
const int INF = 1e9;

int H, W;
int cost[10][10];
vector<vector<int>> grid;

int dp[MAXN * MAXN][10];

int main() {
    cin >> H >> W;
    for (int i = 0; i < 10; ++i) {
        for (int j = 0; j < 10; ++j) {
            cin >> cost[i][j];
        }
    }
    grid.resize(H, vector<int>(W));
    for (int i = 0; i < H; ++i) {
        for (int j = 0; j < W; ++j) {
            cin >> grid[i][j];
        }
    }

    const int N = H * W;
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < 10; ++j) {
            dp[i][j] = INF;
        }
    }

    int idx = 0;
    for (int i = 0; i < H; ++i) {
        for (int j = 0; j < W; ++j) {
            if (grid[i][j] != -1) {
                dp[idx][grid[i][j]] = 0;
            }
            ++idx;
        }
    }

    for (int k = 0; k < N; ++k) {
        for (int i = 0; i < N; ++i) {
            for (int j = 0; j < 10; ++j) {
                if (dp[i][j] != INF) {
                    for (int l = 0; l < 10; ++l) {
                        dp[k][1] = min(dp[k][1], dp[i][j] + cost[j][l]);
                    }
                }
            }
        }
    }

    int result = INF;
    for (int j = 0; j < 10; ++j) {
        result = min(result, dp[N - 1][j]);
    }

    cout << result << endl;

    return 0;
}
