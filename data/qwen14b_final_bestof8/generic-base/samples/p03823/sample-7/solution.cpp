#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int MOD = 1e9 + 7;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    ll n, a, b;
    cin >> n >> a >> b;
    vector<ll> s(n);
    for(auto &x: s) cin >> x;

    ll dp[2] = {1, 2};
    for(int i=1;i<n;++i){
        int now = i&1, prev = !now;
        dp[now] = (dp[prev]*2)%MOD;
        if(s[i]-s[i-1]>=a){
            dp[now] = (dp[now] + dp[prev])%MOD;
        }
        if(i>=2 && s[i]-s[i-2]>=b){
            dp[now] = (dp[now] + dp[prev])%MOD;
        }
    }

    cout << dp[(n-1)&1];
}
