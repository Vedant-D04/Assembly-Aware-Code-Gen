#include <iostream>
#include <string>
#include <vector>

using namespace std;

const int MOD = 1e9 + 7;

int main() {
    string s;
    cin >> s;
    
    int n = s.size();
    vector<int> dp(n + 1, 0);
    dp[0] = 1;
    
    for (int i = 0; i < n; ++i) {
        if (i >= 1 && s[i] == 'a' && s[i - 1] == 'a') {
            dp[i + 1] = (dp[i + 1] + dp[i - 1]) % MOD;
        }
        if (i >= 1 && s[i] == 'b' && s[i - 1] == 'b') {
            dp[i + 1] = (dp[i + 1] + dp[i - 1]) % MOD;
        }
        dp[i + 1] = (dp[i + 1] + dp[i]) % MOD;
    }
    
    cout << dp[n] << endl;
    
    return 0;
}
