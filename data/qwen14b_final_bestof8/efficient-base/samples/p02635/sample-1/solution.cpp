#include <bits/stdc++.h>
using namespace std;

const int MOD = 998244353;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string S;
    long long K;
    cin >> S >> K;

    int n = S.size();
    vector<vector<int>> dp(n + 1, vector<int>(n + 1, 0));
    dp[0][0] = 1;

    for(int i = 0; i < n; ++i){
        for(int j = 0; j <= i; ++j){
            if(S[i] == '0'){
                dp[i + 1][j + 1] = (dp[i + 1][j + 1] + dp[i][j]) % MOD;
            } else {
                dp[i + 1][j] = (dp[i + 1][j] + dp[i][j]) % MOD;
                dp[i + 1][j + 1] = (dp[i + 1][j + 1] + dp[i][j]) % MOD;
            }
        }
    }

    int result = 0;
    for(int j = 0; j <= n; ++j){
        result = (result + dp[n][j]) % MOD;
    }

    cout << result << "\n";
    return 0;
}
