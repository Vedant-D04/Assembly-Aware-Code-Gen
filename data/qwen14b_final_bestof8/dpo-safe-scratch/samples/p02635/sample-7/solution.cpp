#include <bits/stdc++.h>
using namespace std;

const int MOD = 998244353;

int main(){
    string s;
    long long k;
    cin >> s >> k;
    int n = s.size();
    vector<vector<int>> dp(n+1, vector<int>(n+1,0));
    dp[0][0] = 1;
    for(int i=0;i<n;i++){
        for(int j=0;j<=i;j++){
            if(s[i]=='0'){
                dp[i+1][j] = (dp[i+1][j]+dp[i][j])%MOD;
                dp[i+1][j+1] = (dp[i+1][j+1]+dp[i][j])%MOD;
            }
            else{
                dp[i+1][j] = (dp[i+1][j]+dp[i][j])%MOD;
            }
        }
    }
    long long ans = 0;
    for(int i=0;i<=n;i++){
        long long v = dp[n][i];
        if(i==0){
            ans = (ans + v) % MOD;
            continue;
        }
        long long t = (k/(n-i))%MOD;
        long long r = k%(n-i);
        long long w = 1;
        for(int j=0;j<r;j++){
            w = (w * (n-i-j)) % MOD;
        }
        for(int j=0;j<r;j++){
            w = (w * mod_inverse(j+1, MOD)) % MOD;
        }
        long long x = (v * w) % MOD;
        x = (x * binpow(n-i, t, MOD)) % MOD;
        ans = (ans + x) % MOD;
    }
    cout << ans << endl;
    return 0;
}
