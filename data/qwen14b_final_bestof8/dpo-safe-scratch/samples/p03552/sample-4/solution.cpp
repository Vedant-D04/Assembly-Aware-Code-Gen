#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    ll z, w;
    cin >> n >> z >> w;
    vector<ll> a(n);
    for(auto &x:a) cin >> x;
    vector<vector<ll>> dp(n+1, vector<ll>(n+1, -1e18));
    dp[0][0] = abs(z-w);
    for(int i=1;i<=n;i++){
        for(int j=0;j<=i;j++){
            if(j==0){
                dp[i][j] = max(dp[i][j], dp[i-1][j] + abs(a[i-1]-w));
            }
            else{
                dp[i][j] = max(dp[i][j], dp[i-1][j-1] + abs(a[i-1]-z));
                dp[i][j] = max(dp[i][j], dp[i-1][j] + abs(a[i-1]-w));
            }
        }
    }
    ll ans = -1e18;
    for(int i=0;i<=n;i++){
        ans = max(ans, dp[n][i]);
    }
    cout << ans;
}
