#include <bits/stdc++.h>
#define range(i, a, b) for(int i = (a); i < (b); i++)
#define rep(i, a) range(i, 0, a)
using namespace std;

inline int getFootStep(int prev, int curr) {
    prev = (prev - '0') % 3;
    curr = (curr - '0') % 3;
    if (prev == curr) return 1;
    if (prev == 0) return (curr == 1 || curr == 2) ? 1 : 0;
    if (prev == 1) return (curr == 0 || curr == 2) ? 1 : 0;
    if (prev == 2) return (curr == 0 || curr == 1) ? 1 : 0;
    return 1;
}

int main() {
    string s;
    while(cin >> s, s != "#") {
        const int INF = 1000000000;
        vector<int> dp(s.size() + 1, INF);
        dp[0] = 0;

        rep(i, s.size()) {
            int val = getFootStep(s[i - 1], s[i]);
            dp[i + 1] = min(dp[i + 1], dp[i] + val);
            dp[i + 1] = min(dp[i + 1], dp[max(0, i - 1)] + (val ^ 1));
        }

        cout << dp[s.size()] << '\n';
    }
    return 0;
}
