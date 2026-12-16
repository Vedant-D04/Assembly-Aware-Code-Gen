#include <bits/stdc++.h>
#define range(i, a, b) for(int i = (a); i < (b); i++)
#define rep(i, a) range(i, 0, a)
using namespace std;

// Precompute the possible transitions
const int TRANSITIONS[8][2][2] = {
    {{1, 2}, {2, 3}},
    {{0, 2}, {2, 1}},
    {{1, 3}, {3, 2}},
    {{2, 4}, {4, 3}},
    {{3, 5}, {5, 4}},
    {{4, 6}, {6, 5}},
    {{5, 7}, {7, 6}},
    {{6, 0}, {0, 7}}
};

int main() {
    string s;
    while(cin >> s, s != "#") {
        const int INF = 1e9;
        vector<vector<int>> dp(s.size() + 1, vector<int>(2, INF));
        dp[0][0] = dp[0][1] = 0;

        rep(i, s.size()) rep(j, 2) if (dp[i][j] != INF) {
            int pre = (s[i - 1] - '0') % 8;
            int now = (s[i] - '0') % 8;
            
            // Natural step
            if (TRANSITIONS[pre][j][0] == now || TRANSITIONS[pre][j][1] == now) {
                dp[i + 1][!j] = min(dp[i + 1][!j], dp[i][j]);
            }
            
            // Forced step
            dp[i + 1][j] = min(dp[i + 1][j], dp[i][j] + 1);
        }

        cout << min(dp[s.size()][0], dp[s.size()][1]) << '\n';
    }
    return 0;
}
