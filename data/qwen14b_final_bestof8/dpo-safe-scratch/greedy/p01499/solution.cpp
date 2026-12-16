#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n, t;
    cin >> n >> t;
    vector<int> d(n);
    for(auto &x : d) cin >> x;
    sort(d.begin(), d.end());
    vector<vector<int>> dp(n+1, vector<int>(t+1, 0));
    dp[0][0] = 1;
    for(int i = 1; i <= n; ++i){
        for(int j = 0; j <= t; ++j){
            dp[i][j] = dp[i-1][j];
            if(j > 0) dp[i][j] = (dp[i][j] + dp[i-1][j-1]) % MOD;
            if(i > 1 && d[i-1] - d[i-2] <= t) dp[i][j] = (dp[i][j] + dp[i-2][j]) % MOD;
        }
    }
    cout << dp[n][t] << '\n';
}
