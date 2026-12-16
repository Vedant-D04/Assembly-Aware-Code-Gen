#include <iostream>
#include <vector>
#include <algorithm>

const int MOD = 1000000007;

int main() {
    int N;
    std::cin >> N;
    std::vector<int> h(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> h[i];
    }

    std::vector<int> dp(N + 1, 0);
    dp[0] = 1;

    for (int i = 0; i < N; ++i) {
        std::vector<int> new_dp(N + 1, 0);
        for (int j = 0; j <= N; ++j) {
            if (j > 0 && j <= h[i]) {
                new_dp[j] = (new_dp[j] + dp[j - 1]) % MOD;
            }
            if (j < N && j <= h[i]) {
                new_dp[j] = (new_dp[j] + dp[j + 1]) % MOD;
            }
            if (j > 0 && j < N && j <= h[i] && j <= h[i + 1]) {
                new_dp[j] = (new_dp[j] + dp[j]) % MOD;
            }
        }
        dp = new_dp;
    }

    int result = 0;
    for (int j = 0; j <= N; ++j) {
        if (j <= h[N - 1]) {
            result = (result + dp[j]) % MOD;
        }
    }

    std::cout << result << std::endl;
    return 0;
}
