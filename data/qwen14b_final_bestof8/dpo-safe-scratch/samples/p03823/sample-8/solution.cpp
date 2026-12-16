#include <iostream>
#include <vector>

using namespace std;

const int MOD = 1e9 + 7;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    long long N, A, B;
    cin >> N >> A >> B;
    vector<long long> S(N);
    for(auto &s: S) cin >> s;

    // dp[i][j] means the number of ways to divide the first i elements into two sets
    // where the largest element in X is j (or no element if j == -1)
    // and the largest element in Y is i-j (or no element if i-j == -1)
    vector<vector<long long>> dp(N+1, vector<long long>(N+1, 0));
    dp[0][0] = 1;

    for(int i = 1; i <= N; ++i){
        for(int j = 0; j <= i; ++j){
            // Case 1: put S[i-1] into X
            if(j == 0 || S[i-1] - S[j-1] >= A){
                dp[i][j] = (dp[i][j] + dp[i-1][j]) % MOD;
            }
            // Case 2: put S[i-1] into Y
            if(i-j == 0 || S[i-1] - S[j] >= B){
                dp[i][j] = (dp[i][j] + dp[i-1][j-1]) % MOD;
            }
        }
    }

    long long ans = 0;
    for(int j = 0; j <= N; ++j){
        ans = (ans + dp[N][j]) % MOD;
    }

    cout << ans;
}
