#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for(auto &x : a) cin >> x;

    // Precompute factorials and their modular inverses
    vector<long long> fact(n+1, 1), inv_fact(n+1, 1);
    for(int i=2; i<=n; ++i){
        fact[i] = fact[i-1] * i % MOD;
        inv_fact[i] = MOD - MOD / i * inv_fact[MOD % i] % MOD;
    }

    // Function to compute nCr % MOD
    auto nCr = [&](int n, int r){
        if(r > n) return 0LL;
        return fact[n] * inv_fact[r] % MOD * inv_fact[n-r] % MOD;
    };

    // DP to count subsets with XOR k
    vector<vector<long long>> dp(n+1, vector<long long>(256, 0));
    dp[0][0] = 1;
    for(int i=0; i<n; ++i){
        for(int j=0; j<256; ++j){
            dp[i+1][j] = (dp[i+1][j] + dp[i][j]) % MOD;
            dp[i+1][j ^ a[i]] = (dp[i+1][j ^ a[i]] + dp[i][j]) % MOD;
        }
    }

    long long ans = 0;
    for(int i=1; i<=n; ++i){
        if(dp[n][k]){
            ans = (ans + dp[n][k] * nCr(n, i) % MOD) % MOD;
        }
    }

    cout << ans << '\n';
}
