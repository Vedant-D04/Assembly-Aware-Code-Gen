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

    // Precompute factorials, their modular inverses, and powers of 2 modulo MOD
    vector<long long> fact(n + 1, 1), inv_fact(n + 1, 1), power2(n + 1, 1);
    for (int i = 2; i <= n; ++i) {
        fact[i] = fact[i - 1] * i % MOD;
        inv_fact[i] = pow(fact[i], MOD - 2, MOD); // Fermat's Little Theorem
    }
    for (int i = 2; i <= n; ++i) power2[i] = power2[i - 1] * 2 % MOD;

    // Dynamic programming to count subsets with XOR equal to k
    vector<long long> dp(256, 0);
    dp[0] = 1; // Base case: empty subset has XOR 0
    for (int i = 0; i < n; ++i) {
        vector<long long> new_dp(dp);
        for (int j = 0; j < 256; ++j) {
            new_dp[j ^ a[i]] = (new_dp[j ^ a[i]] + dp[j]) % MOD;
        }
        dp = move(new_dp);
    }

    // The result is the number of subsets with XOR k, multiplied by the number of permutations of each subset
    long long result = 0;
    for (int i = 0; i < n; ++i) {
        if (dp[k] == 0) break;
        result = (result + dp[k] * power2[i]) % MOD;
        dp[k] = (dp[k] * inv_fact[i + 1]) % MOD;
    }

    cout << result << "\n";
    return 0;
}
