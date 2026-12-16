#include <bits/stdc++.h>
#define range(i, a, b) for(int i = (a); i < (b); i++)
#define rep(i, a) range(i, 0, a)
using namespace std;

inline int get_direction(char c) {
    return (c - '0') % 3;
}

inline bool is_natural_step(int pre, int now, int foot) {
    if (foot == 0) {
        return (pre == 1) || (pre == 2 && (now == 2 || now == 0)) || (pre == 0 && now == 0);
    } else {
        return (pre == 0) || (pre == 1 && now == 1) || (pre == 2 && (now == 2 || now == 1));
    }
}

int main() {
    string s;
    while(cin >> s, s != "#") {
        const int INF = 1000000000;
        vector<vector<int>> dp(s.size() + 1, vector<int>(2, INF));
        dp[0][0] = dp[0][1] = 0;

        rep(i, s.size()) {
            int pre = get_direction(s[i - 1]);
            int now = get_direction(s[i]);
            if (i == 0) {
                dp[i + 1][0] = dp[i][0];
                dp[i + 1][1] = dp[i][1];
            } else {
                if (is_natural_step(pre, now, 0)) {
                    dp[i + 1][1] = min(dp[i + 1][1], dp[i][0]);
                }
                if (is_natural_step(pre, now, 1)) {
                    dp[i + 1][0] = min(dp[i + 1][0], dp[i][1]);
                }
                dp[i + 1][0] = min(dp[i + 1][0], dp[i][0] + 1);
                dp[i + 1][1] = min(dp[i + 1][1], dp[i][1] + 1);
            }
        }
        cout << min(dp[s.size()][0], dp[s.size()][1]) << '\n';
    }
    return 0;
}
