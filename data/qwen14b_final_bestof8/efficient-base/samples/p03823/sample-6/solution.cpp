#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const ll MOD = 1e9 + 7;

ll dp[100001][2];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll n, a, b;
    cin >> n >> a >> b;
    vector<ll> s(n);
    for(auto &x : s) cin >> x;
    
    dp[0][0] = dp[0][1] = 1;
    for(int i = 1; i <= n; ++i){
        dp[i][0] = (dp[i-1][0] + dp[i-1][1]) % MOD;
        if(i >= 2 && s[i-1] - s[i-2] >= a){
            dp[i][0] = (dp[i][0] + dp[i-2][0]) % MOD;
            if(s[i-1] - s[i-2] >= b)
                dp[i][0] = (dp[i][0] + dp[i-2][1]) % MOD;
        }
        if(i >= 2 && s[i-1] - s[i-2] >= b){
            dp[i][1] = (dp[i-1][0] + dp[i-1][1]) % MOD;
            if(s[i-1] - s[i-2] >= a)
                dp[i][1] = (dp[i][1] + dp[i-2][0]) % MOD;
        }
    }
    cout << (dp[n][0] + dp[n][1]) % MOD;
}
