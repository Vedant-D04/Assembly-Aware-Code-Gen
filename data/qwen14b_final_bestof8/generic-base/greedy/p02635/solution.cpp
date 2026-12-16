#include <bits/stdc++.h>
using namespace std;

const int MOD = 998244353;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    string s;
    long long k;
    cin >> s >> k;
    int n = s.size();
    vector<int> zeros(n+1), ones(n+1);
    for(int i=0;i<n;i++){
        zeros[i+1] = zeros[i] + (s[i]=='0');
        ones[i+1] = ones[i] + (s[i]=='1');
    }
    vector<vector<int>> dp(n+1, vector<int>(n+1, 0));
    dp[0][0] = 1;
    for(int i=0;i<n;i++){
        for(int j=0;j<=i;j++){
            if(s[i]=='0'){
                dp[i+1][j] = (dp[i+1][j] + dp[i][j]) % MOD;
                if(j>0){
                    dp[i+1][j-1] = (dp[i+1][j-1] + dp[i][j]) % MOD;
                }
            }else{
                dp[i+1][j] = (dp[i+1][j] + dp[i][j]) % MOD;
                if(j<zeros[i]){
                    dp[i+1][j+1] = (dp[i+1][j+1] + dp[i][j]) % MOD;
                }
            }
        }
    }
    int ans = 0;
    for(int i=0;i<=n;i++){
        ans = (ans + dp[n][i]) % MOD;
    }
    cout << ans << '\n';
}
