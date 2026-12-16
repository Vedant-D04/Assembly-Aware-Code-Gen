#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll MOD = 1e9 + 7;

ll power(ll x, ll y) {
    if (y == 0)
        return 1;
    ll p = power(x, y / 2);
    p = (p * p) % MOD;
    if (y % 2)
        p = (p * x) % MOD;
    return p;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    ll a, b;
    cin >> n >> a >> b;
    vector<ll> s(n);
    for(int i=0;i<n;i++) cin >> s[i];
    vector<ll> dp(n+1,0);
    dp[0] = 1;
    for(int i=0;i<n;i++){
        for(int j=n;j>=0;j--){
            if(j-1>=0 && s[i]-s[j-1]>=a){
                dp[j] = (dp[j] + dp[j-1]) % MOD;
            }
            if(j-1>=0 && s[i]-s[j-1]>=b){
                dp[j] = (dp[j] + dp[j-1]) % MOD;
            }
        }
    }
    ll ans = 0;
    for(int i=0;i<=n;i++){
        ans = (ans + dp[i]) % MOD;
    }
    cout << ans << "\n";
}
