#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s, t;
    cin >> s >> t;

    ll n = s.size(), m = t.size();
    vector<vector<ll>> dp(m + 1, vector<ll>(n + 1, 0));

    for(ll i = 1; i <= m; ++i){
        for(ll j = 1; j <= n; ++j){
            if(s[j - 1] == t[i - 1]){
                dp[i][j] = dp[i - 1][j - 1] + 1;
            } else {
                dp[i][j] = max(dp[i][j - 1], dp[i - 1][j]);
            }
        }
    }

    if(dp[m][n] != m){
        cout << "-1\n";
        return 0;
    }

    ll ans = 0;
    ll ti = m, si = n;
    while(ti > 0){
        if(s[si - 1] == t[ti - 1]){
            --ti;
            --si;
            ++ans;
        } else {
            --si;
            ++ans;
        }
    }

    cout << ans << "\n";
    return 0;
}
