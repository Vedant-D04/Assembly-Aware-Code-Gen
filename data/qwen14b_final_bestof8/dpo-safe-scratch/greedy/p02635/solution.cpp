#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int MOD = 998244353;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    string s;
    ll k;
    cin >> s >> k;
    int n = s.size();
    vector<vector<ll>> dp(n+1,vector<ll>(n+1,0));
    dp[0][0] = 1;
    for(int i=0;i<n;i++){
        for(int j=0;j<=i;j++){
            if(s[i]=='0'){
                dp[i+1][j+1] = (dp[i+1][j+1] + dp[i][j]) % MOD;
            }
            else{
                dp[i+1][j] = (dp[i+1][j] + dp[i][j]) % MOD;
                if(j>0){
                    dp[i+1][j-1] = (dp[i+1][j-1] + dp[i][j]) % MOD;
                }
            }
        }
    }
    ll ans = 0;
    for(int i=0;i<=n;i++){
        ans = (ans + dp[n][i]) % MOD;
    }
    cout << ans << "\n";
}
