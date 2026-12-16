#include <iostream>
#include <string>
#include <vector>

using namespace std;

const int MOD = 998244353;

int main() {
    string S;
    long long K;
    cin >> S >> K;

    int n = S.size();
    vector<vector<int>> dp(n + 1, vector<int>(n + 1, 0));
    dp[0][0] = 1;

    // Precompute powers of 2 up to n
    vector<long long> power_of_2(n + 1, 1);
    for (int i = 1; i <= n; ++i) {
        power_of_2[i] = (power_of_2[i - 1] * 2) % MOD;
    }

    for (int k = 0; k <= K; ++k) {
        for (int i = 0; i <= n; ++i) {
            for (int j = 0; j <= n; ++j) {
                if (dp[i][j] == 0) continue;
                if (i < n && S[i] == '0') {
                    dp[i + 1][j] = (dp[i + 1][j] + dp[i][j]) % MOD;
                }
                if (j < n && S[j] == '1') {
                    dp[i][j + 1] = (dp[i][j + 1] + dp[i][j]) % MOD;
                }
            }
        }
    }

    int result = 0;
    for (int i = 0; i <= n; ++i) {
        for (int j = 0; j <= n; ++j) {
            result = (result + dp[i][j]) % MOD;
        }
    }

    cout << result << endl;
    return 0;
}
