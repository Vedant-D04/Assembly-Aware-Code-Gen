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
    for(int i=1;i<=n;++i){
        zeros[i] = zeros[i-1] + (s[i-1] == '0');
        ones[i] = ones[i-1] + (s[i-1] == '1');
    }
    vector<vector<int>> dp(n+1, vector<int>(n+1, 0));
    dp[0][0] = 1;
    for(int i=1;i<=n;++i){
        for(int j=0;j<=i;++j){
            if(j > 0){
                dp[i][j] = (dp[i][j] + dp[i-1][j-1]) % MOD;
            }
            if(i-j > 0){
                dp[i][j] = (dp[i][j] + dp[i-1][j]) % MOD;
            }
        }
    }
    vector<int> pre(n+1, 0);
    for(int i=1;i<=n;++i){
        pre[i] = (pre[i-1] + dp[n][i]) % MOD;
    }
    int result = 0;
    for(int i=0;i<=n;++i){
        if(k >= i * (n-i)){
            result = (result + pre[i]) % MOD;
        }
    }
    cout << result << "\n";
}
