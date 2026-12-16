#include <bits/stdc++.h>
#define range(i, a, b) for(int i = (a); i < (b); i++)
#define rep(i, a) range(i, 0, a)
using namespace std;

int main() {
    string s;
    while(cin >> s, s != "#") {
        const int INF = 1000000000;
        vector<int> dp(s.size() + 1, INF);
        dp[0] = 0;

        rep (i, s.size()) {
            int pre = (s[i - 1] - '0') % 3, now = (s[i] - '0') % 3;
            int cost = 1;

            // Check natural step conditions
            if ((pre == 1 && (now == 1 || now == 2)) ||
                (pre == 2 && (now == 2 || now == 1)) ||
                (pre == 0 && now == 0)) {
                cost = 0;
            }

            // Update dp values
            dp[i + 1] = min(dp[i + 1], dp[i] + cost);
        }

        cout << dp[s.size()] << '\n';
    }
    return 0;
}
