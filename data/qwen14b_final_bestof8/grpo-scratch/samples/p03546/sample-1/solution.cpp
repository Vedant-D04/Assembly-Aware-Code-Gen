#include <bits/stdc++.h>
using namespace std;

int main() {
    int H, W;
    cin >> H >> W;

    vector<vector<int>> cost(10, vector<int>(10));
    for (int i = 0; i < 10; ++i) {
        for (int j = 0; j < 10; ++j) {
            cin >> cost[i][j];
        }
    }

    vector<vector<int>> A(H, vector<int>(W));
    for (int i = 0; i < H; ++i) {
        for (int j = 0; j < W; ++j) {
            cin >> A[i][j];
        }
    }

    const int INF = 1e9;
    vector<vector<int>> dp(10, vector<int>(1 << 10, INF));
    dp[1][1] = 0;

    for (int i = 0; i < 10; ++i) {
        for (int mask = 0; mask < (1 << 10); ++mask) {
            if ((mask & (1 << i)) == 0) continue;
            for (int j = 0; j < 10; ++j) {
                if (cost[j][i] != INF && (mask & (1 << j)) == 0) {
                    dp[j][mask | (1 << j)] = min(dp[j][mask | (1 << j)], dp[i][mask] + cost[j][i]);
                }
            }
        }
    }

    int result = INF;
    for (int i = 0; i < H; ++i) {
        for (int j = 0; j < W; ++j) {
            if (A[i][j] != -1) {
                result = min(result, dp[1][(1 << A[i][j])]);
            }
        }
    }

    cout << result << endl;

    return 0;
}
