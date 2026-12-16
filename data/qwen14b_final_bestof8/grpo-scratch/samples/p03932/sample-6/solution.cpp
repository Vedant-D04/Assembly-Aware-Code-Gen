#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int MAXN = 200 + 5;
const ll INF = 1e18;

int H, W;
ll dp[MAXN][MAXN][MAXN][MAXN];
ll grid[MAXN][MAXN];

int main() {
    cin >> H >> W;
    for (int i = 1; i <= H; ++i) {
        for (int j = 1; j <= W; ++j) {
            cin >> grid[i][j];
        }
    }

    // Initialize dp array with -INF
    for (int i = 0; i <= H; ++i) {
        for (int j = 0; j <= W; ++j) {
            for (int k = 0; k <= H; ++k) {
                for (int l = 0; l <= W; ++l) {
                    dp[i][j][k][l] = -INF;
                }
            }
        }
    }

    // Base case
    dp[1][1][1][1] = grid[1][1];

    // Fill the dp table
    for (int i = 1; i <= H; ++i) {
        for (int j = 1; j <= W; ++j) {
            for (int k = 1; k <= H; ++k) {
                for (int l = 1; l <= W; ++l) {
                    if (i == 1 && j == 1 && k == 1 && l == 1) continue;

                    // Case 1: Sigma moves right, Sugim moves down
                    if (i == k && j + 1 == l) {
                        dp[i][j + 1][k][l] = max(dp[i][j + 1][k][l], dp[i][j][k][l] + grid[i][j + 1]);
                    }

                    // Case 2: Sigma moves down, Sugim moves right
                    if (i + 1 == k && j == l) {
                        dp[i + 1][j][k][l] = max(dp[i + 1][j][k][l], dp[i][j][k][l] + grid[i + 1][j]);
                    }

                    // Case 3: Sigma moves right, Sugim moves right
                    if (i == k && j + 1 == l) {
                        dp[i][j + 1][k][l] = max(dp[i][j + 1][k][l], dp[i][j][k][l] + grid[i][j + 1]);
                    }

                    // Case 4: Sigma moves down, Sugim moves down
                    if (i + 1 == k && j == l) {
                        dp[i + 1][j][k][l] = max(dp[i + 1][j][k][l], dp[i][j][k][l] + grid[i + 1][j]);
                    }

                    // Case 5: Sigma stays, Sugim moves right
                    if (i == k && j == l + 1) {
                        dp[i][j][k][l + 1] = max(dp[i][j][k][l + 1], dp[i][j][k][l] + grid[k][l + 1]);
                    }

                    // Case 6: Sigma stays, Sugim moves down
                    if (i == k + 1 && j == l) {
                        dp[i][j][k + 1][l] = max(dp[i][j][k + 1][l], dp[i][j][k][l] + grid[k + 1][l]);
                    }

                    // Case 7: Sigma moves right, Sugim stays
                    if (i == k && j + 1 == l) {
                        dp[i][j + 1][k][l] = max(dp[i][j + 1][k][l], dp[i][j][k][l] + grid[i][j + 1]);
                    }

                    // Case 8: Sigma moves down, Sugim stays
                    if (i + 1 == k && j == l) {
                        dp[i + 1][j][k][l] = max(dp[i + 1][j][k][l], dp[i][j][k][l] + grid[i + 1][j]);
                    }
                }
            }
        }
    }

    // Find the maximum value in the dp table
    ll ans = -INF;
    for (int i = 1; i <= H; ++i) {
        for (int j = 1; j <= W; ++j) {
            for (int k = 1; k <= H; ++k) {
                for (int l = 1; l <= W; ++l) {
                    ans = max(ans, dp[i][j][k][l]);
                }
            }
        }
    }

    cout << ans << endl;

    return 0;
}
