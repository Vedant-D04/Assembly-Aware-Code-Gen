#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N, W;
    cin >> N >> W;

    vector<int> v(N), w(N), m(N);
    for (int i = 0; i < N; ++i) {
        cin >> v[i] >> w[i] >> m[i];
    }

    // dp[i][j] will store the maximum value we can achieve with a knapsack of capacity j using the first i items
    vector<vector<int>> dp(N + 1, vector<int>(W + 1, 0));

    for (int i = 1; i <= N; ++i) {
        for (int j = 0; j <= W; ++j) {
            // We don't take the i-th item
            dp[i][j] = dp[i - 1][j];
            // Try taking k copies of the i-th item, where 1 <= k <= min(m[i], j / w[i])
            for (int k = 1; k <= min(m[i], j / w[i]); ++k) {
                dp[i][j] = max(dp[i][j], dp[i - 1][j - k * w[i]] + k * v[i]);
            }
        }
    }

    cout << dp[N][W] << endl;

    return 0;
}
