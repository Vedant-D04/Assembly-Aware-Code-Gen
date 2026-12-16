#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const ll MOD = 1e9 + 7;

ll dp[100005][2];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n;
    ll a,b;
    cin >> n >> a >> b;
    
    vector<ll> s(n);
    for(auto &x:s) cin >> x;
    
    dp[0][0] = dp[0][1] = 1;
    
    for(int i=1;i<n;i++){
        dp[i][0] = (dp[i-1][0] + dp[i-1][1]) % MOD;
        if(s[i] - s[0] >= a){
            dp[i][0] = (dp[i][0] + dp[i-1][0]) % MOD;
        }
        if(i > 1 && s[i] - s[1] >= b){
            dp[i][1] = (dp[i][1] + dp[i-1][1]) % MOD;
        }
        if(s[i] - s[0] >= b){
            dp[i][1] = (dp[i][1] + dp[i-1][0]) % MOD;
        }
    }
    
    cout << (dp[n-1][0] + dp[n-1][1]) % MOD << "\n";
}
