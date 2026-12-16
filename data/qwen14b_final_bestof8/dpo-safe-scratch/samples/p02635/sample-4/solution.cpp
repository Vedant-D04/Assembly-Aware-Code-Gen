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
    vector<vector<int>> dp(n+1, vector<int>(n+1, 0));
    dp[0][0] = 1;
    for(int i=1;i<=n;i++){
        for(int j=0;j<=i;j++){
            if(s[i-1] == '0'){
                dp[i][j] = dp[i-1][j];
                if(j > 0){
                    dp[i][j] += dp[i-1][j-1];
                    dp[i][j] %= MOD;
                }
            }else{
                dp[i][j] = dp[i-1][j];
                if(j < i){
                    dp[i][j] += dp[i-1][j+1];
                    dp[i][j] %= MOD;
                }
            }
        }
    }
    int ans = 0;
    for(int i=0;i<=n;i++){
        ans += dp[n][i];
        ans %= MOD;
    }
    cout << ans;
}
