#include <bits/stdc++.h>
#define rep(i, a) for(int i = 0; i < (a); i++)
using namespace std;

inline __attribute__((always_inline)) void update_min(int& a, int b) {
    a = min(a, b);
}

int main() {
    string s;
    while(cin >> s, s != "#") {
        const int INF = 1000000000;
        const int n = s.size();
        vector<int> dp(n + 1, INF);
        dp[0] = 0;
        
        rep(i, n) {
            int curr = s[i] - '0';
            int prev = i > 0 ? s[i - 1] - '0' : 0;
            int curr_mod = curr % 3;
            int prev_mod = prev % 3;
            
            if (i % 2 == 0) {
                if (((prev_mod == 1) || (prev_mod == 2 && (curr_mod == 2 || curr_mod == 0)) || (prev_mod == 0 && curr_mod == 0)))
                    update_min(dp[i + 1], dp[i]);
                else
                    update_min(dp[i + 1], dp[i] + 1);
            } else {
                if (((prev_mod == 0) || (prev_mod == 1 && curr_mod == 1) || (prev_mod == 2 && (curr_mod == 2 || curr_mod == 1))))
                    update_min(dp[i + 1], dp[i]);
                else
                    update_min(dp[i + 1], dp[i] + 1);
            }
        }
        cout << dp[n] << '\n';
    }
    return 0;
}
