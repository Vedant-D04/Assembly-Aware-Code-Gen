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
    
    // dp[mask] will store the number of ways to form a subsequence with XOR equal to mask
    vector<int> dp(1 << 8, 0);
    dp[0] = 1; // There's one way to have an empty subsequence with XOR 0
    
    for (int num : a) {
        // Update dp array in reverse order to avoid overwriting results from the current iteration
        for (int mask = (1 << 8) - 1; mask >= 0; --mask) {
            dp[mask ^ num] = (dp[mask ^ num] + dp[mask]) % MOD;
        }
    }
    
    cout << dp[k] << "\n";
    
    return 0;
}
