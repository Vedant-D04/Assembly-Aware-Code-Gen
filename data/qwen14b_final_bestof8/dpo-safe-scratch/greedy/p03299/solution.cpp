#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int MOD = 1e9 + 7;

ll power(ll x, ll y) {
    if (y == 0)
        return 1;
    ll p = power(x, y / 2) % MOD;
    p = (p * p) % MOD;
    return y % 2 ? (p * x) % MOD : p;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    vector<int> h(n);
    for(auto &x:h) cin >> x;
    vector<ll> dp(n+1,0);
    dp[0] = 1;
    for(int i=0;i<n;i++){
        for(int j=i;j>=0;j--){
            if(h[j]>=h[i]){
                dp[i+1] = (dp[i+1] + dp[j]) % MOD;
            }
            else{
                break;
            }
        }
    }
    ll ans = 1;
    for(int i=1;i<=n;i++){
        ans = (ans * dp[i]) % MOD;
    }
    cout << ans << "\n";
}
