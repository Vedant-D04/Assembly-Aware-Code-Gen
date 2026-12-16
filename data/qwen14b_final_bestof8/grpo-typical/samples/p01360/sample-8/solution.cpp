#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    while (cin >> s, s != "#") {
        const int INF = 1000000000;
        vector<vector<int>> dp(s.size() + 1, vector<int>(2, INF));
        dp[0][0] = dp[0][1] = 0;

        for (size_t i = 0; i < s.size(); ++i) {
            for (int j = 0; j < 2; ++j) {
                if (dp[i][j] != INF) {
                    if (i == 0) {
                        dp[i + 1][0] = dp[i][j];
                        dp[i + 1][1] = dp[i][j];
                    } else {
                        int pre = (s[i - 1] - '0') % 3;
                        int now = (s[i] - '0') % 3;

                        if ((j == 0 && ((pre == 1) || (pre == 2 && (now == 2 || now == 0)) || (pre == 0 && now == 0)))
                         || (j == 1 && ((pre == 0) || (pre == 1 && now == 1) || (pre == 2 && (now == 2 || now == 1))))) {
                            dp[i + 1][!j] = min(dp[i + 1][!j], dp[i][j]);
                        }

                        dp[i + 1][j] = min(dp[i + 1][j], dp[i][j] + 1);
                    }
                }
            }
        }

        cout << min(dp[s.size()][0], dp[s.size()][1]) << '\n';
    }
    return 0;
}
