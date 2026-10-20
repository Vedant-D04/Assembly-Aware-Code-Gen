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
    
    // dp[i][j] means the number of ways to divide the first i elements into X and Y
    // where the last element in X is j (0 if no element in X)
    vector<vector<long long>> dp(N + 1, vector<long long>(2, 0));
    dp[0][0] = 1; // Base case: one way to divide zero elements
    
    for(int i = 1; i <= N; ++i){
        long long s = S[i-1];
        
        // If we add s to X
        if(dp[i-1][0] > 0 && (dp[i-1][0] == 1 || s - S[dp[i-1][0]-1] >= A)){
            dp[i][1] = (dp[i][1] + dp[i-1][0]) % MOD;
        }
        
        // If we add s to Y
        if(dp[i-1][0] > 0 && (dp[i-1][0] == 1 || s - S[dp[i-1][0]-1] >= B)){
            dp[i][0] = (dp[i][0] + dp[i-1][0]) % MOD;
        }
        
        // If we add s to both X and Y
        if(dp[i-1][1] > 0 && (dp[i-1][1] == 1 || s - S[dp[i-1][1]-1] >= A)){
            dp[i][1] = (dp[i][1] + dp[i-1][1]) % MOD;
        }
        
        // If we add s to both X and Y
        if(dp[i-1][1] > 0 && (dp[i-1][1] == 1 || s - S[dp[i-1][1]-1] >= B)){
            dp[i][0] = (dp[i][0] + dp[i-1][1]) % MOD;
        }
    }
    
    long long result = (dp[N][0] + dp[N][1]) % MOD;
    cout << result << "\n";
    
    return 0;
}
