#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MOD = 1e9 + 7;

int main(){
    int n, t;
    cin >> n >> t;
    vector<int> difficulties(n);
    for(auto &d : difficulties) cin >> d;
    
    // Sort difficulties to facilitate counting valid sequences
    sort(difficulties.begin(), difficulties.end());
    
    // dp[i][j] = number of ways to end at stage i with j consecutive easier stages
    vector<vector<int>> dp(n, vector<int>(t + 1, 0));
    
    // Base case: one way to start at the first stage with 0 consecutive easier stages
    dp[0][0] = 1;
    
    for(int i = 1; i < n; ++i){
        dp[i][0] = 1; // Always one way to reach stage i with 0 consecutive easier stages
        for(int j = 1; j <= t; ++j){
            if(difficulties[i] > difficulties[i - 1]){
                dp[i][j] = dp[i - 1][j - 1];
            }
            dp[i][j] = (dp[i][j] + dp[i - 1][j]) % MOD;
        }
    }
    
    // Sum up all ways to end at the last stage with any number of consecutive easier stages
    int result = 0;
    for(int j = 0; j <= t; ++j){
        result = (result + dp[n - 1][j]) % MOD;
    }
    
    cout << result;
}
