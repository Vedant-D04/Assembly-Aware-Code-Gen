#include <bits/stdc++.h>
using namespace std;

const int MOD = 998244353;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    long long k;
    cin >> s >> k;

    int n = s.size();
    vector<vector<int>> dp(n + 1, vector<int>(n + 1, 0));
    dp[0][0] = 1;

    for(int i = 1; i <= n; ++i){
        for(int j = 0; j <= n; ++j){
            if(j > 0 && s[i - 1] == '0'){
                dp[i][j] = (dp[i][j] + dp[i - 1][j - 1]) % MOD;
            }
            if(j < n){
                dp[i][j] = (dp[i][j] + dp[i - 1][j]) % MOD;
            }
        }
    }

    long long ans = 0;
    for(int j = 0; j <= n; ++j){
        long long cnt = dp[n][j];
        long long comb = 1;
        for(int t = 0; t < min(k, j); ++t){
            comb = comb * (n - j + t) / (t + 1) % MOD;
        }
        ans = (ans + cnt * comb) % MOD;
    }

    cout << ans << '\n';
}
