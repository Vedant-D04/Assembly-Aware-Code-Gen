#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    while(cin >> s, s != "#") {
        const int INF = 1000000000;
        int n = s.size();
        vector<vector<int>> dp(n + 1, vector<int>(2, INF));
        dp[0][0] = dp[0][1] = 0;

        vector<int> pre_mod_3(n), now_mod_3(n);
        for (int i = 0; i < n; ++i) {
            pre_mod_3[i] = (i > 0 ? (s[i - 1] - '0') % 3 : 0);
            now_mod_3[i] = (s[i] - '0') % 3;
        }

        for (int i = 0; i < n; ++i) {
            int pre = pre_mod_3[i];
            int now = now_mod_3[i];
            if (dp[i][0] != INF) {
                if (i == 0) {
                    dp[i + 1][0] = dp[i][0];
                    dp[i + 1][1] = dp[i][0];
                } else {
                    if ((pre == 1) || (pre == 2 && (now == 2 || now == 0)) || (pre == 0 && now == 0)) {
                        dp[i + 1][1] = min(dp[i + 1][1], dp[i][0]);
                    }
                    dp[i + 1][0] = min(dp[i + 1][0], dp[i][0] + 1);
                }
            }
            if (dp[i][1] != INF) {
                if (i == 0) {
                    dp[i + 1][0] = dp[i][1];
                    dp[i + 1][1] = dp[i][1];
                } else {
                    if ((pre == 0) || (pre == 1 && now == 1) || (pre == 2 && (now == 2 || now == 1))) {
                        dp[i + 1][0] = min(dp[i + 1][0], dp[i][1]);
                    }
                    dp[i + 1][1] = min(dp[i + 1][1], dp[i][1] + 1);
                }
            }
        }

        cout << min(dp[n][0], dp[n][1]) << '\n';
    }
    return 0;
}
