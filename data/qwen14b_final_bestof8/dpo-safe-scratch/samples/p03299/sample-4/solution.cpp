#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int MOD = 1e9 + 7;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    vector<int> h(n);
    for(auto &x:h) cin >> x;
    vector<vector<ll>> dp(n+1,vector<ll>(1001,0));
    dp[0][0] = 1;
    for(int i = 0;i < n;++i){
        for(int j = 0;j <= 1000;++j){
            if(dp[i][j] == 0) continue;
            dp[i+1][j] += dp[i][j];
            dp[i+1][j] %= MOD;
            if(j > 0 && j <= h[i]){
                dp[i+1][j-1] += dp[i][j] * 3 % MOD;
                dp[i+1][j-1] %= MOD;
            }
        }
    }
    ll ans = 0;
    for(int i = 0;i <= 1000;++i){
        if(i <= h[n-1]) ans += dp[n][i];
        ans %= MOD;
    }
    cout << ans << "\n";
    return 0;
}
