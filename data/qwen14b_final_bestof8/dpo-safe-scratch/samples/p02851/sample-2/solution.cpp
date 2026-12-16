#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n;
    ll k;
    cin >> n >> k;
    
    vector<ll> a(n);
    for(auto &x:a){
        cin >> x;
        x %= k;
    }
    
    // dp[i][j] := first i elements, with a remainder j
    // dp[0][0] = 1; dp[0][other] = 0;
    // dp[i][j] = dp[i-1][j] + dp[i-1][(j-a[i]+k)%k]
    vector<vector<ll>> dp(n+1,vector<ll>(k,0));
    dp[0][0] = 1;
    
    ll ans = 0;
    for(int i=1;i<=n;i++){
        for(int j=0;j<k;j++){
            dp[i][j] = dp[i-1][j];
            if(dp[i-1][(j-a[i-1]+k)%k]){
                ans += dp[i-1][(j-a[i-1]+k)%k];
            }
        }
    }
    
    cout << ans;
}
