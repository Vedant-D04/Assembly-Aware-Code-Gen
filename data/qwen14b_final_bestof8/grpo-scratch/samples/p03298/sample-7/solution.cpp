#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <numeric>

using namespace std;

const int MOD = 1e9 + 7;

// Function to compute (a * b) % MOD
long long mul(long long a, long long b) {
    return (a * b) % MOD;
}

// Function to compute (a + b) % MOD
long long add(long long a, long long b) {
    return (a + b) % MOD;
}

// Function to compute a^b % MOD using binary exponentiation
long long power(long long a, int b) {
    long long result = 1;
    while (b > 0) {
        if (b & 1) {
            result = mul(result, a);
        }
        a = mul(a, a);
        b >>= 1;
    }
    return result;
}

int main() {
    int N;
    string S;
    cin >> N >> S;

    // Create a DP table to store the number of valid ways to color substrings
    vector<vector<long long>> dp(2 * N + 1, vector<long long>(2 * N + 1, 0));
    dp[0][0] = 1;

    for (int i = 1; i <= 2 * N; ++i) {
        for (int j = 0; j <= i; ++j) {
            // If we don't color the current character, carry forward the previous count
            dp[i][j] = add(dp[i][j], dp[i - 1][j]);
            // If we color the current character red, it must match the corresponding blue character
            if (j > 0 && S[i - 1] == S[2 * N - j]) {
                dp[i][j] = add(dp[i][j], dp[i - 1][j - 1]);
            }
        }
    }

    // The answer is the number of ways to color the entire string with half of them being red
    cout << dp[2 * N][N] << endl;

    return 0;
}
