#include <bits/stdc++.h>
#define range(i, a, b) for(int i = (a); i < (b); i++)
#define rep(i, a) range(i, 0, a)
using namespace std;

int main() {
    string s;
    while(cin >> s, s != "#") {
        const int INF = 1000000000;
        vector <vector <int>> dp(s.size() + 1, vector <int> (2, INF));
        dp[0][0] = dp[0][1] = 0;

        rep (i, s.size()) {
            int pre = (s[i - 1] - '0') % 3, now = (s[i] - '0') % 3;
            if (i == 0) {
                dp[i + 1][0] = dp[i][0];
                dp[i + 1][1] = dp[i][1];
            } else {
                // natural step
                if ((pre == 1 || (pre == 2 && (now == 2 || now == 0)) || (pre == 0 && now == 0))) {
                    dp[i + 1][1] = min(dp[i + 1][1], dp[i][0]);
                }
                if ((pre == 0 || (pre == 1 && now == 1) || (pre == 2 && (now == 2 || now == 1)))) {
                    dp[i + 1][0] = min(dp[i + 1][0], dp[i][1]);
                }

                // force
                dp[i + 1][0] = min(dp[i + 1][0], dp[i][0] + 1);
                dp[i + 1][1] = min(dp[i + 1][1], dp[i][1] + 1);
            }
        }

        cout << min(dp[s.size()][0], dp[s.size()][1]) << '\n';
    }
    return 0;
}
