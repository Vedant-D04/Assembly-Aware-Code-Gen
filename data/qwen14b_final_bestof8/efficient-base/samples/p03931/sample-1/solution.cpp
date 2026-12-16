#include <iostream>
#include <vector>
using namespace std;

const int MOD = 1e9 + 7;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int n, k;
    cin >> n >> k;
    
    vector<int> a(n);
    for(int &x : a) cin >> x;
    
    vector<vector<int>> dp(n+1, vector<int>(256, 0));
    dp[0][0] = 1;
    
    for(int i = 0; i < n; ++i){
        for(int j = 0; j <= 255; ++j){
            dp[i+1][j] = dp[i][j];
            dp[i+1][j ^ a[i]] = (dp[i+1][j ^ a[i]] + dp[i][j]) % MOD;
        }
    }
    
    cout << dp[n][k] << '\n';
}
