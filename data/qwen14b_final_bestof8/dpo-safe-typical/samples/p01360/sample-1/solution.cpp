#include <bits/stdc++.h>
#define range(i, a, b) for(int i = (a); i < (b); i++)
#define rep(i, a) range(i, 0, a)
using namespace std;

int main() {
    string s;
    while(cin >> s, s != "#") {
        const int INF = 1000000000;
        vector<vector<int>> dp(s.size() + 1, vector<int>(2, INF));
        dp[0][0] = dp[0][1] = 0;

        // Precompute modulo 3 values
        vector<int> mod3(s.size());
        for(int i = 0; i < s.size(); ++i) {
            mod3[i] = (s[i] - '0') % 3;
        }

        //i := 0, 左足
        //     1, 右足
        rep(i, s.size()) {
            rep(j, 2) {
                if(dp[i][j] != INF) {
                    if(i == 0) {
                        dp[i + 1][0] = dp[i][j];
                        dp[i + 1][1] = dp[i][j];
                    } else {
                        int pre = mod3[i - 1];
                        int now = mod3[i];

                        // Natural step
                        if((j == 0 && ((pre == 1) || (pre == 2 && (now == 2 || now == 0)) || (pre == 0 && now == 0)))
                           || (j == 1 && ((pre == 0) || (pre == 1 && now == 1) || (pre == 2 && (now == 2 || now == 1))))) {
                            dp[i + 1][!j] = min(dp[i + 1][!j], dp[i][j]);
                        }

                        // Force step
                        dp[i + 1][j] = min(dp[i + 1][j], dp[i][j] + 1);
                    }
                }
            }
        }

        cout << min(dp[s.size()][0], dp[s.size()][1]) << '\n';
    }
    return 0;
}
