#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll MOD = 1e9 + 7;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N;
    string S;
    cin >> N >> S;
    
    // dp[i][j] = number of ways to make the first i squares white using j operations
    vector<vector<ll>> dp(2*N+1, vector<ll>(N+1, 0));
    
    // Base case: 1 way to have 0 squares white with 0 operations
    dp[0][0] = 1;
    
    for(int i=1; i<=2*N; ++i){
        for(int j=0; j<=N; ++j){
            // Option 1: Do not use the i-th square in the current operation
            if(j > 0){
                dp[i][j] = (dp[i][j] + dp[i-1][j-1]) % MOD;
            }
            
            // Option 2: Use the i-th square in the current operation
            for(int k=1; k<i; ++k){
                // Check if the interval [k, i] contains an odd number of black squares
                int black_count = 0;
                for(int l=k; l<=i; ++l){
                    if(S[l-1] == 'B'){
                        black_count++;
                    }
                }
                if(black_count % 2 == 1){
                    dp[i][j] = (dp[i][j] + dp[k-1][j-1]) % MOD;
                }
            }
        }
    }
    
    cout << dp[2*N][N] << "\n";
    return 0;
}
