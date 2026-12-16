#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll MOD = 1e9 + 7;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    ll n, a, b;
    cin >> n >> a >> b;
    vector<ll> s(n);
    for(auto &x: s) cin >> x;
    
    // dp[i][j] means the number of ways to divide the first i elements into X and Y
    // where the last element in X is j (0) or Y is j (1)
    vector<vector<ll>> dp(n+1, vector<ll>(2, 0));
    dp[0][0] = 1; // one way to have an empty set X
    dp[0][1] = 1; // one way to have an empty set Y
    
    for(int i = 1; i <= n; ++i){
        for(int j = 0; j < 2; ++j){
            dp[i][j] = (dp[i-1][0] + dp[i-1][1]) % MOD;
            
            // Check if s[i-1] can be added to X
            if(j == 0 || s[i-1] - s[i-2] >= a){
                dp[i][j] = (dp[i][j] + dp[i-1][j]) % MOD;
            }
            
            // Check if s[i-1] can be added to Y
            if(j == 1 || s[i-1] - s[i-2] >= b){
                dp[i][j] = (dp[i][j] + dp[i-1][j^1]) % MOD;
            }
        }
    }
    
    ll ans = (dp[n][0] + dp[n][1]) % MOD;
    cout << ans << '\n';
    
    return 0;
}
