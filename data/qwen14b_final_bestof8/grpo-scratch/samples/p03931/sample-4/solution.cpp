#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n, k;
    cin >> n >> k;
    
    vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }
    
    // dp[i][j] will store the number of ways to achieve XOR j using the first i elements
    vector<vector<int>> dp(n + 1, vector<int>(256, 0));
    
    // Base case: There's one way to achieve XOR 0 with zero elements (the empty subsequence)
    dp[0][0] = 1;
    
    for (int i = 1; i <= n; ++i) {
        for (int j = 0; j < 256; ++j) {
            // If we don't include the i-th element
            dp[i][j] = dp[i - 1][j];
            // If we include the i-th element
            dp[i][j] = (dp[i][j] + dp[i - 1][j ^ a[i - 1]]) % MOD;
        }
    }
    
    // The answer is the number of ways to achieve XOR k using all n elements
    cout << dp[n][k] << '\n';
    
    return 0;
}
