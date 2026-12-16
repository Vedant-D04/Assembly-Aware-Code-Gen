#include <iostream>
#include <vector>
#include <array>

using namespace std;

const int MOD = 1e9 + 7;

// Function to compute (base^exp) % mod using binary exponentiation
int power(int base, int exp) {
    int result = 1;
    while (exp > 0) {
        if (exp & 1)
            result = (result * base) % MOD;
        base = (base * base) % MOD;
        exp >>= 1;
    }
    return result;
}

int main() {
    int N;
    cin >> N;
    vector<int> h(N);
    for (int i = 0; i < N; ++i) {
        cin >> h[i];
    }

    // dp[i][j] will store the number of ways to paint the first i columns
    // where the i-th column has height j
    vector<vector<int>> dp(N + 1, vector<int>(1001, 0));
    dp[0][0] = 1;

    for (int i = 0; i < N; ++i) {
        for (int j = 0; j <= h[i]; ++j) {
            if (dp[i][j] == 0) continue;
            for (int k = 0; k <= h[i + 1]; ++k) {
                int add = 0;
                if (j >= 1 && k >= 1) {
                    // There are 2 red and 2 blue squares in the 2x2 block
                    add = (add + dp[i][j - 1]) % MOD;
                } else if (j == 0 && k == 0) {
                    // Both columns are empty
                    add = (add + dp[i][j]) % MOD;
                } else {
                    // Only one of the columns is empty
                    add = (add + dp[i][j]) % MOD;
                }
                dp[i + 1][k] = (dp[i + 1][k] + add) % MOD;
            }
        }
    }

    int result = 0;
    for (int j = 1; j <= h[N - 1]; ++j) {
        result = (result + dp[N][j]) % MOD;
    }

    cout << result << endl;
    return 0;
}
