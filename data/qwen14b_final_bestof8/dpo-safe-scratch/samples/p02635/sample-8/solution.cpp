#include <bits/stdc++.h>
using namespace std;

const int MOD = 998244353;

int main() {
    string s;
    long long k;
    cin >> s >> k;
    
    int n = s.size();
    int z = 0, o = 0;
    for (char c : s) {
        if (c == '0') z++;
        else o++;
    }
    
    // If there are no '0's or '1's, the result is 1 (the string itself)
    if (z == 0 || o == 0) {
        cout << 1 << endl;
        return 0;
    }
    
    // Initialize DP table
    vector<vector<int>> dp(z + 1, vector<int>(o + 1, 0));
    dp[0][0] = 1;
    
    // Fill DP table
    for (int i = 0; i <= z; ++i) {
        for (int j = 0; j <= o; ++j) {
            if (i > 0) {
                dp[i][j] = (dp[i][j] + dp[i - 1][j]) % MOD;
            }
            if (j > 0) {
                dp[i][j] = (dp[i][j] + dp[i][j - 1]) % MOD;
            }
        }
    }
    
    // Calculate the result
    int result = 0;
    for (int i = 0; i <= z; ++i) {
        for (int j = 0; j <= o; ++j) {
            result = (result + dp[i][j]) % MOD;
        }
    }
    
    cout << result << endl;
    return 0;
}
