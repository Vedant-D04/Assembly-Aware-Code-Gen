#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

int main(){
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for(int &x : a) cin >> x;

    // dp[i][j] will store the number of subsequences with XOR j using the first i elements of a
    vector<vector<int>> dp(n + 1, vector<int>(256, 0));
    dp[0][0] = 1; // There's one way to have an XOR of 0 with zero elements (the empty subsequence)

    for(int i = 1; i <= n; ++i){
        for(int j = 0; j < 256; ++j){
            dp[i][j] = dp[i-1][j]; // Don't include a[i-1]
            dp[i][j ^ a[i-1]] = (dp[i][j ^ a[i-1]] + dp[i-1][j]) % MOD; // Include a[i-1]
        }
    }

    cout << dp[n][k] << endl;
}
