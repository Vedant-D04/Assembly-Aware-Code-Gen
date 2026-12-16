#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const int MOD = 1e9 + 7;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    vector<ll> h(n);
    for(int i = 0;i < n;++i){
        cin >> h[i];
    }
    vector<vector<ll>> dp(n + 1,vector<ll>(n + 1));
    dp[0][0] = 1;
    for(int i = 0;i < n;++i){
        for(int j = 0;j <= i;++j){
            if(j < h[i]){
                dp[i + 1][j + 1] += dp[i][j];
                dp[i + 1][j + 1] %= MOD;
            }
            if(j > 0 && j - 1 < h[i - 1]){
                dp[i + 1][j] += dp[i][j];
                dp[i + 1][j] %= MOD;
            }
        }
    }
    ll ans = 0;
    for(int j = 0;j <= n;++j){
        ans += dp[n][j];
        ans %= MOD;
    }
    cout << ans << endl;
}
