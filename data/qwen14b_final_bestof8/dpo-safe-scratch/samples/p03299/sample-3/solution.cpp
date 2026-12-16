#include <bits/stdc++.h>
using namespace std;
const int MOD = 1e9 + 7;

int main(){
    int n;
    cin >> n;
    vector<int> h(n);
    for(auto &x : h) cin >> x;

    // dp[i][j] = number of ways to paint the first i columns such that the last column has j red squares
    vector<vector<long long>> dp(n, vector<long long>(101, 0));
    
    // Base case
    dp[0][0] = 1; // No red squares in the first column

    for(int i = 1; i < n; ++i){
        for(int j = 0; j <= h[i]; ++j){
            for(int k = 0; k <= h[i - 1]; ++k){
                if(j + k <= h[i] && j + k >= 2){
                    dp[i][j] += dp[i - 1][k];
                    dp[i][j] %= MOD;
                }
            }
        }
    }

    long long ans = 0;
    for(int i = 0; i <= h[n - 1]; ++i){
        ans += dp[n - 1][i];
        ans %= MOD;
    }

    cout << ans << "\n";
    return 0;
}
