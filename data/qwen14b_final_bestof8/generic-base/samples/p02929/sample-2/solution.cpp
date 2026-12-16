#include <iostream>
#include <string>
#include <vector>

const int MOD = 1000000007;

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int N;
    std::cin >> N;
    std::string S;
    std::cin >> S;

    std::vector<int> dp(2 * N + 1, 0);
    dp[0] = 1;

    for (int i = 0; i < 2 * N; ++i) {
        if (S[i] == 'W') {
            for (int j = i + 1; j <= 2 * N; ++j) {
                dp[j] = (dp[j] + dp[j - 1]) % MOD;
            }
        } else {
            for (int j = 2 * N; j > i; --j) {
                dp[j] = (dp[j] + dp[j - 1]) % MOD;
            }
        }
    }

    std::cout << dp[2 * N] << std::endl;

    return 0;
}
