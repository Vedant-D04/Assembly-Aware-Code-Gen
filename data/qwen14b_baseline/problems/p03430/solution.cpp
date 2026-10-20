#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    string S;
    int K;
    cin >> S >> K;

    int n = S.size();
    vector<vector<int>> dp(n + 1, vector<int>(n + 1, 0));

    // Calculate the longest common subsequence between S and its reverse
    string rev_S = S;
    reverse(rev_S.begin(), rev_S.end());
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            if (S[i - 1] == rev_S[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1] + 1;
            } else {
                dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
            }
        }
    }

    int max_value = dp[n][n];

    // Try to increase the value by changing up to K characters
    for (int k = 0; k <= K; ++k) {
        for (int i = 0; i <= n; ++i) {
            for (int j = 0; j <= n; ++j) {
                if (k == 0) {
                    dp[i][j] = dp[i][j];
                } else {
                    if (i > 0 && j > 0 && S[i - 1] != rev_S[j - 1]) {
                        dp[i][j] = max(dp[i][j], dp[i - 1][j - 1] + 1);
                    }
                    if (i > 0) {
                        dp[i][j] = max(dp[i][j], dp[i - 1][j]);
                    }
                    if (j > 0) {
                        dp[i][j] = max(dp[i][j], dp[i][j - 1]);
                    }
                }
            }
        }
        max_value = max(max_value, dp[n][n]);
    }

    cout << max_value << endl;

    return 0;
}
