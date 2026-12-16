#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    long long N, A, B;
    cin >> N >> A >> B;
    vector<long long> S(N);
    for(auto &s : S) cin >> s;

    // dp[i][j] means the number of ways to split first i elements with last element in set j (0 for X, 1 for Y)
    vector<vector<int>> dp(N+1, vector<int>(2, 0));
    dp[0][0] = dp[0][1] = 1;

    for(int i=1; i<=N; ++i){
        long long s = S[i-1];
        if(i == 1){
            dp[1][0] = 1;
            dp[1][1] = 1;
        } else {
            dp[i][0] = (dp[i-1][0] + (s - S[i-2] >= A ? dp[i-1][1] : 0)) % MOD;
            dp[i][1] = (dp[i-1][1] + (s - S[i-2] >= B ? dp[i-1][0] : 0)) % MOD;
        }
    }

    cout << (dp[N][0] + dp[N][1]) % MOD;
}
