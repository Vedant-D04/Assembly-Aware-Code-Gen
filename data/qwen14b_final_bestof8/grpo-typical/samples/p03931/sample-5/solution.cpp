#include<iostream>
using namespace std;

const int MOD = 1000000007;

inline void add(long long &a, const long long &b) {
    a = (a + b) % MOD;
}

inline void mul(long long &a, const long long &b) {
    a = (a * b) % MOD;
}

int main() {
    int n, k;
    cin >> n >> k;
    long long ans = 0;
    
    // Precompute factorials and their modular inverses
    long long fact[101] = {1};
    long long inv_fact[101] = {1};
    for (int i = 1; i <= n; ++i) {
        fact[i] = fact[i - 1] * i % MOD;
        inv_fact[i] = fact[i];
    }
    for (int i = 2; i <= n; ++i) {
        inv_fact[i] = (MOD - MOD / i) * inv_fact[MOD % i] % MOD;
    }
    for (int i = 1; i <= n; ++i) {
        inv_fact[i] = inv_fact[i] * inv_fact[i - 1] % MOD;
    }

    // DP table
    long long dp[2][256][101] = {};
    dp[0][0][0] = 1;

    for (int i = 0; i < n; ++i) {
        int x;
        cin >> x;
        for (int j = 0; j < 256; ++j) {
            for (int r = 0; r <= i; ++r) {
                long long val = dp[i % 2][j][r];
                if (val == 0) continue;
                dp[(i + 1) % 2][j][r] = (dp[(i + 1) % 2][j][r] + val) % MOD;
                dp[(i + 1) % 2][j ^ x][r + 1] = (dp[(i + 1) % 2][j ^ x][r + 1] + val) % MOD;
                dp[i % 2][j][r] = 0;
            }
        }
    }

    for (int r = 1; r <= n; ++r) {
        long long comb = fact[n] * inv_fact[r] % MOD;
        comb = comb * inv_fact[n - r] % MOD;
        add(ans, dp[n % 2][k][r] * comb % MOD);
    }

    cout << ans << '\n';
    return 0;
}
