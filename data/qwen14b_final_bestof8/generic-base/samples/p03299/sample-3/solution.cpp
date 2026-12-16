#include <iostream>
#include <vector>

const int MOD = 1000000007;

int main() {
    int N;
    std::cin >> N;
    std::vector<int> h(N);
    for (int &x : h) std::cin >> x;

    std::vector<std::vector<int>> dp(N + 1, std::vector<int>(2, 0));
    dp[0][0] = 1;

    for (int i = 1; i <= N; ++i) {
        std::vector<std::vector<int>> new_dp(N + 1, std::vector<int>(2, 0));
        for (int j = 0; j <= h[i - 1]; ++j) {
            if (j == 0) {
                new_dp[j][0] = dp[j][0];
                if (i > 1 && h[i - 2] > 0) {
                    new_dp[j][1] = (new_dp[j][1] + dp[j][0]) % MOD;
                }
            } else {
                new_dp[j][0] = (new_dp[j][0] + dp[j - 1][0]) % MOD;
                new_dp[j][1] = (new_dp[j][1] + dp[j - 1][1]) % MOD;
                if (i > 1 && h[i - 2] >= j) {
                    new_dp[j][1] = (new_dp[j][1] + dp[j][0]) % MOD;
                }
            }
        }
        dp = new_dp;
    }

    int result = 0;
    for (int j = 0; j <= h[N - 1]; ++j) {
        result = (result + dp[j][0] + dp[j][1]) % MOD;
    }

    std::cout << result << std::endl;
    return 0;
}
