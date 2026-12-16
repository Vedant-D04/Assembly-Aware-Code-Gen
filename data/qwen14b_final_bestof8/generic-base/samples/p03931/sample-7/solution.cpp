#include <bits/stdc++.h>
using namespace std;

const int MOD = 1000000007;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, k;
    cin >> n >> k;
    
    vector<int> a(n);
    for(auto &x : a) cin >> x;
    
    vector<vector<int>> dp(1 << n, vector<int>(256, 0));
    dp[0][0] = 1;
    
    for(int mask = 1; mask < (1 << n); ++mask){
        int sum = 0;
        for(int i = 0; i < n; ++i){
            if(mask & (1 << i)){
                sum ^= a[i];
                break;
            }
        }
        for(int i = 0; i < n; ++i){
            if(mask & (1 << i)){
                dp[mask][sum] = (dp[mask][sum] + dp[mask ^ (1 << i)][sum ^ a[i]]) % MOD;
            }
        }
    }
    
    int result = 0;
    for(int mask = 1; mask < (1 << n); ++mask){
        if(dp[mask][k]){
            int cnt = __builtin_popcount(mask);
            result = (result + dp[mask][k] * factorial[cnt]) % MOD;
        }
    }
    
    cout << result;
}
