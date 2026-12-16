#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (int &x : a) cin >> x;

    // Precompute factorials and their modular inverses
    vector<long long> fact(n + 1, 1), inv_fact(n + 1, 1);
    for (int i = 2; i <= n; ++i) {
        fact[i] = fact[i - 1] * i % MOD;
        inv_fact[i] = pow(fact[i], MOD - 2, MOD);
    }

    // Function to compute nCr % MOD
    auto nCr = [&](int n, int r) -> long long {
        if (r > n) return 0;
        return fact[n] * inv_fact[r] % MOD * inv_fact[n - r] % MOD;
    };

    // Count the number of subsets with XOR equal to k
    vector<int> dp(1 << n, 0);
    dp[0] = 1;
    for (int mask = 0; mask < (1 << n); ++mask) {
        for (int i = 0; i < n; ++i) {
            if (mask & (1 << i)) {
                dp[mask] = (dp[mask] + dp[mask ^ (1 << i)]) % MOD;
            }
        }
    }

    // Calculate the number of valid permutations
    long long result = 0;
    for (int mask = 0; mask < (1 << n); ++mask) {
        if (dp[mask] == 0) continue;
        int cnt = __builtin_popcount(mask);
        if ((mask ^ ((1 << cnt) - 1)) == 0 && (cnt & 1) == 0) {
            result = (result + dp[mask] * nCr(n, cnt) % MOD) % MOD;
        }
    }

    cout << result << '\n';
    return 0;
}
