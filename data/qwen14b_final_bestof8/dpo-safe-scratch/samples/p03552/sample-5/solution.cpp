#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n;
    long long z, w;
    cin >> n >> z >> w;
    
    vector<long long> a(n);
    for(auto &x: a) cin >> x;
    
    // dp[i][j] = max possible score if player i plays optimally from position j onwards
    // i = 0 for player X, i = 1 for player Y
    vector<vector<long long>> dp(2, vector<long long>(n+1, -1));
    
    // Base case: if there are no cards left, the score is 0
    for(int i=0; i<2; ++i){
        dp[i][n] = 0;
    }
    
    // Fill the DP table
    for(int j=n-1; j>=0; --j){
        for(int i=0; i<2; ++i){
            long long &res = dp[i][j];
            res = -1;
            long long sum = 0;
            for(int k=j; k<n; ++k){
                sum += a[k];
                long long next;
                if(i == 0){
                    // Player X wants to maximize the score
                    next = max(sum - dp[1][k+1], res);
                } else {
                    // Player Y wants to minimize the score
                    next = min(sum - dp[0][k+1], res);
                }
                res = next;
            }
        }
    }
    
    cout << abs(dp[0][0]) << '\n';
}
