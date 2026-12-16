#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N;
    cin >> N;
    vector<int> h(N);
    for(int &x : h) cin >> x;
    
    // dp[i][j] will store the number of ways to paint the grid up to column i
    // such that the last j squares in column i are painted.
    vector<vector<int>> dp(N, vector<int>(1001, 0));
    
    // Base case: There's one way to paint the first column.
    for(int j = 1; j <= h[0]; ++j){
        dp[0][j] = 1;
    }
    
    // Fill the dp table
    for(int i = 1; i < N; ++i){
        for(int j = 1; j <= h[i]; ++j){
            for(int k = 1; k <= min(j, h[i-1]); ++k){
                // Calculate the number of ways to paint the current state
                int ways = dp[i-1][k];
                if(k > 1 && j > 1){
                    ways = (ways + dp[i-1][k-1]) % MOD;
                }
                dp[i][j] = (dp[i][j] + ways) % MOD;
            }
        }
    }
    
    // Sum up all the ways to paint the last column
    int result = 0;
    for(int j = 1; j <= h[N-1]; ++j){
        result = (result + dp[N-1][j]) % MOD;
    }
    
    cout << result << "\n";
}
