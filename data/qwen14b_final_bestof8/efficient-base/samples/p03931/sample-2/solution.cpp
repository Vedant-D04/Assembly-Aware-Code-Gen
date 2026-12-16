#include <iostream>
#include <vector>
#include <numeric>
using namespace std;

const int MOD = 1000000007;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for(auto &x : a) cin >> x;

    // Precompute factorials and their modular inverses
    vector<long long> fact(n+1, 1), inv_fact(n+1, 1);
    for(int i = 2; i <= n; ++i){
        fact[i] = fact[i-1] * i % MOD;
        inv_fact[i] = MOD - MOD / i * inv_fact[MOD % i] % MOD;
    }

    // Calculate the number of subsets with XOR equal to k
    vector<long long> dp(1 << n);
    dp[0] = 1;
    for(int i = 0; i < n; ++i){
        for(int mask = (1 << n) - 1; mask >= 0; --mask){
            dp[mask | (1 << i)] = (dp[mask | (1 << i)] + dp[mask]) % MOD;
        }
    }

    long long result = 0;
    for(int mask = 0; mask < (1 << n); ++mask){
        if(__builtin_popcount(mask) > 0 && (a[0] ^ accumulate(begin(a) + 1, end(a), 0, [&](int a, int b){ return mask & (1 << (b - 1)) ? a : a ^ b; })) == k){
            int cnt = __builtin_popcount(mask);
            result = (result + dp[mask] * fact[cnt] % MOD * inv_fact[2] % MOD) % MOD;
        }
    }

    cout << result << '\n';
}
