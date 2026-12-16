#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll MOD = 998244353;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    ll k;
    cin >> s >> k;

    int n = s.size();
    vector<vector<ll>> dp(n+1, vector<ll>(k+1, 0));
    dp[0][0] = 1;

    for(int i=1; i<=n; ++i){
        for(int j=0; j<=k; ++j){
            dp[i][j] = dp[i-1][j];
            if(j > 0){
                dp[i][j] += dp[i-1][j-1];
                dp[i][j] %= MOD;
            }
        }
    }

    ll ans = 0;
    int zeros = 0, ones = 0;
    for(char c : s){
        if(c == '0') zeros++;
        else ones++;
    }

    for(int i=0; i<=min(zeros, ones); ++i){
        ans += dp[zeros][i] * dp[ones][i];
        ans %= MOD;
    }

    cout << ans << '\n';
}
