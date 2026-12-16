#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int MOD = 1e9 + 7;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for(auto &x : a) cin >> x;
    
    // Precompute powers of 2 modulo MOD
    vector<int> pow2(n + 1, 1);
    for(int i = 1; i <= n; ++i){
        pow2[i] = (pow2[i - 1] * 2) % MOD;
    }
    
    // dp[i][xor_sum]: number of ways to choose a subset of the first i elements
    // that has xor_sum as its xor value
    vector<vector<int>> dp(n + 1, vector<int>(256, 0));
    dp[0][0] = 1;
    
    for(int i = 1; i <= n; ++i){
        for(int xor_sum = 0; xor_sum < 256; ++xor_sum){
            dp[i][xor_sum] = dp[i - 1][xor_sum];
            dp[i][xor_sum ^ a[i - 1]] = (dp[i][xor_sum ^ a[i - 1]] + dp[i - 1][xor_sum]) % MOD;
        }
    }
    
    int result = 0;
    for(int r = 1; r <= n; ++r){
        result = (result + dp[n][k] * pow2[r - 1] % MOD) % MOD;
        // Subtract the cases where the subset size is less than r
        if(r < n){
            result = (result - dp[n][k] * pow2[r] % MOD + MOD) % MOD;
        }
    }
    
    cout << result << '\n';
}
