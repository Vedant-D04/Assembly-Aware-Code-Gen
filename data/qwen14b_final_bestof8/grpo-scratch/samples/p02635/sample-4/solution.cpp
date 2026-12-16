#include <iostream>
#include <vector>
#include <string>
using namespace std;

const int MOD = 998244353;

// Function to calculate (a * b) % MOD
long long mul(long long a, long long b) {
    return (a * b) % MOD;
}

// Function to calculate (a + b) % MOD
long long add(long long a, long long b) {
    return (a + b) % MOD;
}

// Function to calculate (a - b) % MOD
long long sub(long long a, long long b) {
    return (a - b + MOD) % MOD;
}

// Function to calculate (a ^ b) % MOD using binary exponentiation
long long powMod(long long a, long long b) {
    long long res = 1;
    while (b > 0) {
        if (b & 1) res = mul(res, a);
        a = mul(a, a);
        b >>= 1;
    }
    return res;
}

int main() {
    string S;
    long long K;
    cin >> S >> K;

    int n = S.size();
    vector<vector<long long>> dp(n, vector<long long>(n + 1, 0));
    vector<vector<long long>> sum(n + 1, vector<long long>(n + 1, 0));

    // Base case: If there's only one '0' and one '1', there's only one way to arrange them.
    for (int i = 0; i < n; ++i) {
        if (S[i] == '0') {
            dp[i][1] = 1;
        }
    }

    // Fill the DP table
    for (int len = 2; len <= n; ++len) {
        for (int i = 0; i <= n - len; ++i) {
            int j = i + len - 1;
            if (S[i] == '0' && S[j] == '1') {
                for (int k = 0; k <= len; ++k) {
                    dp[i][len] = add(dp[i][len], mul(dp[i + 1][k], dp[i + k + 2][len - k - 2]));
                }
            } else if (S[i] == '1' && S[j] == '0') {
                for (int k = 0; k <= len; ++k) {
                    dp[i][len] = add(dp[i][len], mul(dp[i + 1][k], dp[i + k + 2][len - k - 2]));
                }
            }
        }
    }

    // Calculate the prefix sums
    for (int i = 0; i < n; ++i) {
        for (int j = 1; j <= n; ++j) {
            sum[i][j] = add(sum[i][j - 1], dp[i][j]);
        }
    }

    // Calculate the result
    long long result = 1;
    for (int i = 0; i < n; ++i) {
        if (S[i] == '0') {
            result = mul(result, add(1, sum[i + 1][n - i - 1]));
        }
    }

    cout << result << endl;
    return 0;
}
