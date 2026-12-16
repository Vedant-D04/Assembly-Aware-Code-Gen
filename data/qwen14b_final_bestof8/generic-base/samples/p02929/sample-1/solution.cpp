#include <iostream>
#include <vector>

const int MOD = 1e9 + 7;

int main() {
    int N;
    std::string S;
    std::cin >> N >> S;

    std::vector<std::vector<int>> dp(2 * N + 1, std::vector<int>(N + 1, 0));
    dp[0][0] = 1;

    for (int i = 1; i <= 2 * N; ++i) {
        for (int j = 1; j <= N; ++j) {
            dp[i][j] = dp[i - 1][j - 1];
            if (i > 1 && S[i - 1] == S[i - 2]) {
                dp[i][j] = (dp[i][j] + dp[i - 2][j - 1]) % MOD;
            }
        }
    }

    std::cout << dp[2 * N][N] << std::endl;
    return 0;
}
