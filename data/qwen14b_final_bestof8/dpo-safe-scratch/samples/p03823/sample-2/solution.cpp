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

ll modInverse(ll x) {
    return power(x, MOD - 2);
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    ll a, b;
    cin >> n >> a >> b;
    vector<ll> s(n);
    for(auto &x : s){
        cin >> x;
    }
    vector<ll> dp(n + 1, 0);
    dp[0] = 1;
    for(int i = 0; i < n; ++i){
        ll x = 0;
        if(i >= 1 && s[i] - s[i - 1] >= a){
            x = (x + dp[i - 1]) % MOD;
        }
        if(i >= 2 && s[i] - s[i - 2] >= b){
            x = (x + dp[i - 2]) % MOD;
        }
        dp[i + 1] = (dp[i] + x) % MOD;
    }
    ll ans = dp[n];
    if(a > b){
        swap(a, b);
    }
    dp.assign(n + 1, 0);
    dp[0] = 1;
    for(int i = 0; i < n; ++i){
        ll x = 0;
        if(i >= 1 && s[i] - s[i - 1] >= b){
            x = (x + dp[i - 1]) % MOD;
        }
        if(i >= 2 && s[i] - s[i - 2] >= a){
            x = (x + dp[i - 2]) % MOD;
        }
        dp[i + 1] = (dp[i] + x) % MOD;
    }
    ans = (ans + dp[n]) % MOD;
    cout << ans;
}
