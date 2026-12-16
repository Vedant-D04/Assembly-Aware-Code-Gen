#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int MOD = 998244353;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    ll k;
    cin >> s >> k;

    int n = s.size();
    vector<int> zeros(n+1, 0);
    vector<int> ones(n+1, 0);

    for(int i=0; i<n; ++i){
        zeros[i+1] = zeros[i] + (s[i] == '0');
        ones[i+1] = ones[i] + (s[i] == '1');
    }

    vector<vector<ll>> dp(n+1, vector<ll>(k+1, 0));
    dp[0][0] = 1;

    for(int i=1; i<=n; ++i){
        for(int j=0; j<=k; ++j){
            dp[i][j] = dp[i-1][j];
            if(j > 0 && zeros[i] > 0 && ones[i] > 0){
                dp[i][j] = (dp[i][j] + dp[i-1][j-1] * zeros[i] * ones[i]) % MOD;
            }
        }
    }

    ll ans = 0;
    for(int i=0; i<=k; ++i){
        ans = (ans + dp[n][i]) % MOD;
    }

    cout << ans << '\n';
}
