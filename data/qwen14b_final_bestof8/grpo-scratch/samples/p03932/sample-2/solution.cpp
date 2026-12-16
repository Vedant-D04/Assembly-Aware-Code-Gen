#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MAXN = 200;
int H, W;
vector<vector<int>> a(MAXN + 1, vector<int>(MAXN + 1));
vector<vector<int>> dp(MAXN + 1, vector<int>(MAXN + 1));

int main() {
    cin >> H >> W;
    for (int i = 1; i <= H; ++i) {
        for (int j = 1; j <= W; ++j) {
            cin >> a[i][j];
        }
    }

    // Initialize dp array
    dp[1][1] = a[1][1];

    // Fill the dp array
    for (int i = 1; i <= H; ++i) {
        for (int j = 1; j <= W; ++j) {
            if (i > 1) {
                dp[i][j] = max(dp[i][j], dp[i - 1][j] + a[i][j]);
            }
            if (j > 1) {
                dp[i][j] = max(dp[i][j], dp[i][j - 1] + a[i][j]);
            }
        }
    }

    // The answer is the maximum value in the dp array
    cout << dp[H][W] << endl;

    return 0;
}
