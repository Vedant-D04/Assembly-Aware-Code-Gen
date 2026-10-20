#include <bits/stdc++.h>
using namespace std;

const int MOD = 1000000007;

int dp[21][21][21];

int main(){
    int N, M, K;
    cin >> N >> M >> K;
    vector<tuple<int, int, int>> conditions(K);
    for(int i = 0; i < K; ++i){
        int A, B, C;
        cin >> A >> B >> C;
        conditions[i] = {A, B, C};
    }
    
    // Initialize dp array
    memset(dp, 0, sizeof(dp));
    dp[0][0][0] = 1;
    
    for(int k = 0; k <= K; ++k){
        for(int m = 0; m <= M; ++m){
            for(int n = 0; n <= N; ++n){
                if(k < K){
                    auto [A, B, C] = conditions[k];
                    if(A == m + 1 && B == n){
                        if(C == 0){
                            dp[k+1][m][n] = (dp[k+1][m][n] + dp[k][m][n]) % MOD;
                        } else {
                            dp[k+1][m][n] = (dp[k+1][m][n] + dp[k][m][n-1]) % MOD;
                        }
                    } else {
                        dp[k+1][m][n] = (dp[k+1][m][n] + dp[k][m][n]) % MOD;
                    }
                } else {
                    if(m == M){
                        dp[k+1][m][n] = (dp[k+1][m][n] + dp[k][m][n]) % MOD;
                    } else {
                        dp[k+1][m][n] = (dp[k+1][m][n] + dp[k][m][n]) % MOD;
                        if(n > 0){
                            dp[k+1][m][n] = (dp[k+1][m][n] + dp[k][m][n-1]) % MOD;
                        }
                    }
                }
            }
        }
    }
    
    cout << dp[K][M][N] << endl;
    return 0;
}
