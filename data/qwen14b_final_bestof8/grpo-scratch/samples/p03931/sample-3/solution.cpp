#include <iostream>
#include <vector>
#include <numeric>

using namespace std;

const int MOD = 1000000007;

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
        inv_fact[i] = pow(fact[i], MOD - 2, MOD);
    }

    // Function to compute nCr % MOD
    auto nCr = [&](int n, int r) {
        return fact[n] * inv_fact[r] % MOD * inv_fact[n - r] % MOD;
    };

    // DP table to store the number of ways to form XOR k using first i elements
    vector<vector<long long>> dp(n + 1, vector<long long>(256, 0));
    dp[0][0] = 1;

    for (int i = 1; i <= n; ++i) {
        for (int j = 0; j < 256; ++j) {
            dp[i][j] = dp[i - 1][j];
            dp[i][j ^ a[i - 1]] = (dp[i][j ^ a[i - 1]] + dp[i - 1][j]) % MOD;
        }
    }

    // Sum up all ways to form XOR k using any subset of elements
    long long result = 0;
    for (int i = 1; i <= n; ++i) {
        if (dp[n][k]) {
            result = (result + dp[n][k] * nCr(n, i)) % MOD;
        }
    }

    cout << result << endl;

    return 0;
}
