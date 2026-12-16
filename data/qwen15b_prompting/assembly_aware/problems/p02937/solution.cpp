#include <iostream>
#include <string>

using namespace std;

int main() {
    string s, t;
    cin >> s >> t;

    int n = s.size(), m = t.size();
    int dp[m + 1][n + 1];

    // Initialize the DP table
    for (int i = 0; i <= m; ++i) {
        for (int j = 0; j <= n; ++j) {
            if (i == 0 || j == 0) {
                dp[i][j] = 0;
            } else if (s[j - 1] == t[i - 1]) {
                dp[i][j] = dp[i - 1][j - 1] + 1;
            } else {
                dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
            }
        }
    }

    // Check if t is a subsequence of s'
    int i = 0, j = 0;
    while (i < m && j < n) {
        if (s[j] == t[i]) {
            ++i;
        }
        ++j;
    }

    if (i == m) {
        cout << dp[m][n] << endl;
    } else {
        cout << -1 << endl;
    }

    return 0;
}
