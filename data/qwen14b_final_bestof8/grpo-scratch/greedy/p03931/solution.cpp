#include <iostream>
#include <vector>
#include <numeric>

using namespace std;

const int MOD = 1e9 + 7;

int main() {
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    // Precompute factorials and their modular inverses
    vector<long long> fact(n + 1, 1), inv_fact(n + 1, 1);
    for (int i = 2; i <= n; ++i) {
        fact[i] = fact[i - 1] * i % MOD;
        inv_fact[i] = MOD - MOD / i * inv_fact[MOD % i] % MOD;
    }

    // Function to compute nCr % MOD
    auto nCr = [&](int n, int r) -> long long {
        if (r > n) return 0;
        return fact[n] * inv_fact[r] % MOD * inv_fact[n - r] % MOD;
    };

    // Dynamic programming to count valid subsets
    vector<vector<long long>> dp(n + 1, vector<long long>(256, 0));
    dp[0][0] = 1;

    for (int i = 0; i < n; ++i) {
        for (int j = n; j >= 0; --j) {
            for (int x = 0; x < 256; ++x) {
                dp[j + 1][(x ^ a[i]) % 256] = (dp[j + 1][(x ^ a[i]) % 256] + dp[j][x]) % MOD;
            }
        }
    }

    long long result = 0;
    for (int i = 1; i <= n; ++i) {
        if (dp[i][k] > 0) {
            result = (result + dp[i][k] * nCr(n, i)) % MOD;
        }
    }

    cout << result << endl;
    return 0;
}
