#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MOD = 1e9 + 7;

int main() {
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (int &x : a) cin >> x;

    // Precompute factorials and their modular inverses
    vector<long long> fact(n + 1, 1), inv_fact(n + 1, 1);
    for (int i = 2; i <= n; ++i) {
        fact[i] = fact[i - 1] * i % MOD;
        inv_fact[i] = MOD - MOD / i * inv_fact[MOD % i] % MOD;
    }

    auto binom = [&](int n, int k) -> long long {
        if (k > n) return 0;
        return fact[n] * inv_fact[k] % MOD * inv_fact[n - k] % MOD;
    };

    // Count the number of subsets whose XOR is k
    vector<int> dp(1 << n, 0);
    dp[0] = 1;
    for (int mask = 0; mask < (1 << n); ++mask) {
        int xor_sum = 0;
        for (int i = 0; i < n; ++i) {
            if (mask & (1 << i)) {
                xor_sum ^= a[i];
            }
        }
        if (xor_sum == k) {
            for (int i = 0; i < n; ++i) {
                if (mask & (1 << i)) {
                    dp[mask] = (dp[mask] + dp[mask ^ (1 << i)]) % MOD;
                }
            }
        }
    }

    // Subtract the case where no elements are chosen
    long long result = (dp[(1 << n) - 1] - 1 + MOD) % MOD;

    cout << result << endl;
    return 0;
}
