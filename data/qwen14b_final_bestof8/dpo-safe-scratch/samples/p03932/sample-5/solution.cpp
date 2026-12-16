#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int H, W;
    cin >> H >> W;

    vector<vector<int>> a(H + 1, vector<int>(W + 1));
    for (int i = 1; i <= H; ++i) {
        for (int j = 1; j <= W; ++j) {
            cin >> a[i][j];
        }
    }

    const int INF = 1e9;
    vector<vector<vector<int>>> dp(H + 1, vector<vector<int>>(W + 1, vector<int>(H + W + 1, -INF)));
    dp[1][1][2] = a[1][1];

    for (int i = 1; i <= H; ++i) {
        for (int j = 1; j <= W; ++j) {
            for (int k = 2; k <= H + W - 2; ++k) {
                if (dp[i][j][k] == -INF) continue;

                // Possible moves for Sigma and Sugim
                int dx[] = {-1, 1, 0, 0};
                int dy[] = {0, 0, -1, 1};

                for (int dir = 0; dir < 4; ++dir) {
                    int ni = i + dx[dir];
                    int nj = j + dy[dir];
                    int nk = k + dx[dir] + dy[dir];

                    if (ni >= 1 && ni <= H && nj >= 1 && nj <= W && nk >= 2 && nk <= H + W - 2) {
                        dp[ni][nj][nk] = max(dp[ni][nj][nk], dp[i][j][k] + a[ni][nj]);
                    }
                }
            }
        }
    }

    cout << dp[H][W][H + W - 2] << '\n';

    return 0;
}
