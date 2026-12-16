#include <bits/stdc++.h>
#define rep(i, a, b) for(int i = (a); i < (b); i++)
using namespace std;

const int INF = 1000000000;

int main() {
    string s;
    while(cin >> s, s != "#") {
        const int n = s.size();
        int dp[n + 1][2];
        memset(dp, 0x3f, sizeof(dp)); // Initialize with INF
        dp[0][0] = dp[0][1] = 0;

        // Precompute modulo results
        int mod3[n];
        for (int i = 0; i < n; ++i) {
            mod3[i] = (s[i] - '0') % 3;
        }

        for (int i = 0; i < n; i += 2) { // Unrolled loop
            int j0 = i & 1; // Foot index (0 for left, 1 for right)
            int j1 = 1 - j0;

            if (dp[i][j0] != INF) {
                int pre = mod3[i - 1];
                int now = mod3[i];

                // Natural step
                if ((j0 == 0 && ((pre == 1) || (pre == 2 && (now == 2 || now == 0)) || (pre == 0 && now == 0)))
                    || (j0 == 1 && ((pre == 0) || (pre == 1 && now == 1) || (pre == 2 && (now == 2 || now == 1))))) {
                    dp[i + 1][j1] = min(dp[i + 1][j1], dp[i][j0]);
                }

                // Force step
                dp[i + 1][j0] = min(dp[i + 1][j0], dp[i][j0] + 1);
            }

            if (i + 1 < n && dp[i + 1][j1] != INF) {
                int pre = mod3[i];
                int now = mod3[i + 1];

                // Natural step
                if ((j1 == 0 && ((pre == 1) || (pre == 2 && (now == 2 || now == 0)) || (pre == 0 && now == 0)))
                    || (j1 == 1 && ((pre == 0) || (pre == 1 && now == 1) || (pre == 2 && (now == 2 || now == 1))))) {
                    dp[i + 2][j0] = min(dp[i + 2][j0], dp[i + 1][j1]);
                }

                // Force step
                dp[i + 2][j1] = min(dp[i + 2][j1], dp[i + 1][j1] + 1);
            }
        }

        cout << min(dp[n][0], dp[n][1]) << '\n';
    }
    return 0;
}
