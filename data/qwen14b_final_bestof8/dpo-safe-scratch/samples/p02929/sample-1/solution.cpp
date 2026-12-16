#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    long long N;
    cin >> N;
    string S;
    cin >> S;
    
    long long len = S.length();
    vector<vector<long long>> dp(len + 1, vector<long long>(len + 1, 0));
    dp[0][0] = 1;
    
    for(long long i = 1; i <= len; ++i){
        for(long long j = 0; j <= len; ++j){
            if(j > 0){
                dp[i][j] = (dp[i][j] + dp[i-1][j-1]) % MOD;
            }
            if(j < i){
                dp[i][j] = (dp[i][j] + dp[i-1][j]) % MOD;
            }
        }
    }
    
    long long ans = 0;
    for(long long j = 0; j <= len; ++j){
        if((j % 2 == 0) && (j >= len / 2)){
            ans = (ans + dp[len][j]) % MOD;
        }
    }
    
    cout << ans << "\n";
    
    return 0;
}
