#include <bits/stdc++.h>
using namespace std;

#define INF 1000000000

inline int get_dir(char c) {
    return (c - '0') % 3;
}

inline bool can_step(int pre, int now) {
    return (pre == now) || (pre == 1 && now == 2) || (pre == 2 && now == 1);
}

int main() {
    string s;
    while(cin >> s, s != "#") {
        int n = s.size();
        vector<vector<int>> dp(n + 1, vector<int>(2, INF));
        dp[0][0] = dp[0][1] = 0;

        for(int i = 0; i < n; ++i) {
            int pre = get_dir(s[i - 1]), now = get_dir(s[i]);
            for(int j = 0; j < 2; ++j) {
                if(dp[i][j] != INF) {
                    if(!i || can_step(pre, now)) {
                        dp[i + 1][!j] = min(dp[i + 1][!j], dp[i][j]);
                    }
                    dp[i + 1][j] = min(dp[i + 1][j], dp[i][j] + 1);
                }
            }
        }

        cout << min(dp[n][0], dp[n][1]) << '\n';
    }
    return 0;
}
