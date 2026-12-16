#include <iostream>
#include <vector>
using namespace std;

typedef long long ll;
const ll MOD = 1e9+7;

ll power(ll x, ll y) {
    if (y == 0) return 1;
    ll p = power(x, y/2) % MOD;
    p = (p * p) % MOD;
    return y%2 ? (p * x) % MOD : p;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    cin >> n;
    vector<int> h(n);
    for(int &x : h) cin >> x;
    
    vector<vector<ll>> dp(n, vector<ll>(n));
    dp[0][0] = 1;
    for(int i=1; i<n; ++i){
        for(int j=0; j<n; ++j){
            if(j <= h[i]-1 && j <= h[i-1]-1){
                dp[i][j] = (dp[i][j] + dp[i-1][j]) % MOD;
                dp[i][j] = (dp[i][j] + dp[i-1][j-1]) % MOD;
            }
            else if(j <= h[i]-1){
                dp[i][j] = (dp[i][j] + dp[i-1][j]) % MOD;
            }
            else if(j <= h[i-1]-1){
                dp[i][j] = (dp[i][j] + dp[i-1][j-1]) % MOD;
            }
        }
    }
    
    ll ans = 0;
    for(int i=0; i<n; ++i){
        if(i <= h[n-1]-1) ans = (ans + dp[n-1][i]) % MOD;
    }
    
    cout << ans << "\n";
}
