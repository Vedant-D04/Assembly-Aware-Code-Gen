#include <iostream>
#include <vector>

const int MOD = 1e9 + 7;

int main() {
    int N;
    std::cin >> N;
    std::vector<int> h(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> h[i];
    }

    std::vector<std::vector<int>> dp(101, std::vector<int>(101, 0));
    dp[0][0] = 1;

    for (int i = 0; i < N; ++i) {
        std::vector<std::vector<int>> new_dp(101, std::vector<int>(101, 0));
        for (int j = 0; j <= 100; ++j) {
            for (int k = 0; k <= 100; ++k) {
                if (dp[j][k] == 0) continue;
                for (int x = 0; x <= h[i]; ++x) {
                    if (x > j || h[i] - x > k) continue;
                    int y = h[i] - x;
                    new_dp[x][y] = (new_dp[x][y] + dp[j][k]) % MOD;
                }
            }
        }
        dp = std::move(new_dp);
    }

    int result = 0;
    for (int i = 0; i <= 100; ++i) {
        for (int j = 0; j <= 100; ++j) {
            result = (result + dp[i][j]) % MOD;
        }
    }

    std::cout << result << std::endl;
    return 0;
}
