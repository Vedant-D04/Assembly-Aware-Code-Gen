#include <bits/stdc++.h>
#define range(i, a, b) for(int i = (a); i < (b); i++)
#define rep(i, a) range(i, 0, a)
using namespace std;

// Function to compute modulo 3 using bitwise operations
inline int mod3(int x) {
    return ((x & 3) + (x >> 2)) & 3;
}

int main() {
    string s;
    while(cin >> s, s != "#") {
        const int INF = 1000000000;
        vector<vector<int>> dp(s.size() + 1, vector<int>(2, INF));
        dp[0][0] = dp[0][1] = 0;

        // i := 0, 左足
        //      1, 右足
        rep(i, s.size()) rep(j, 2) if (dp[i][j] != INF) {
            if (i == 0) {
                dp[i + 1][0] = dp[i][j];
                dp[i + 1][1] = dp[i][j];
            } else {
                int pre = mod3(s[i - 1] - '0');
                int now = mod3(s[i] - '0');

                // natural step
                if ((j == 0 && ((pre == 1) || (pre == 2 && (now == 2 || now == 0)) || (pre == 0 && now == 0)))
                    || (j == 1 && ((pre == 0) || (pre == 1 && now == 1) || (pre == 2 && (now == 2 || now == 1))))) {
                    dp[i + 1][!j] = min(dp[i + 1][!j], dp[i][j]);
                }

                // force
                dp[i + 1][j] = min(dp[i + 1][j], dp[i][j] + 1);
            }
        }

        cout << min(dp[s.size()][0], dp[s.size()][1]) << '\n';
    }
    return 0;
}
