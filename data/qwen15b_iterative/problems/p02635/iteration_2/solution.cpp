#include <iostream>
#include <vector>

using namespace std;

const int MOD = 998244353;
int dp[301][1000001];

void init() {
    for (int i = 0; i <= 300; ++i) {
        for (int j = 0; j <= 1000000; ++j) {
            dp[i][j] = -1;
        }
    }
}

int solve(string s, int k) {
    if (k == 0) return 1;
    if (dp[s.size()][k] != -1) return dp[s.size()][k];
    
    int ans = 0;
    for (int i = 1; i < s.size(); ++i) {
        if (s[i-1] == '0' && s[i] == '1') {
            string new_s = s.substr(0, i-1) + s.substr(i+1);
            ans += solve(new_s, k-1);
            ans %= MOD;
        }
    }
    
    dp[s.size()][k] = ans;
    return ans;
}

int main() {
    init();
    string s;
    int k;
    cin >> s >> k;
    cout << solve(s, k) << endl;
    return 0;
}
