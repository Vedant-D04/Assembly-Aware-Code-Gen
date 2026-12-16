#include <bits/stdc++.h>
#define range(i, a, b) for(int i = (a); i < (b); i++)
#define rep(i, a) range(i, 0, a)
using namespace std;

inline int get_direction(int num) {
    return (num - 1) / 3;
}

inline bool is_natural_step(int prev, int curr, bool is_left_foot) {
    int p = get_direction(prev);
    int c = get_direction(curr);
    if (is_left_foot) {
        return (p == 0 && (c == 0 || c == 1)) ||
               (p == 1 && c == 1) ||
               (p == 2 && (c == 1 || c == 2));
    } else {
        return (p == 0 && (c == 0 || c == 2)) ||
               (p == 1 && c == 1) ||
               (p == 2 && (c == 2 || c == 1));
    }
}

int main() {
    string s;
    while(cin >> s, s != "#") {
        const int INF = 1000000000;
        vector<vector<int>> dp(s.size() + 1, vector<int>(2, INF));
        dp[0][0] = dp[0][1] = 0;

        rep(i, s.size()) {
            rep(j, 2) if (dp[i][j] != INF) {
                if (i == 0) {
                    dp[i + 1][0] = dp[i][j];
                    dp[i + 1][1] = dp[i][j];
                } else {
                    if (is_natural_step(s[i - 1] - '0', s[i] - '0', j == 0)) {
                        dp[i + 1][!j] = min(dp[i + 1][!j], dp[i][j]);
                    }
                    dp[i + 1][j] = min(dp[i + 1][j], dp[i][j] + 1);
                }
            }
        }
        cout << min(dp[s.size()][0], dp[s.size()][1]) << '\n';
    }
    return 0;
}
