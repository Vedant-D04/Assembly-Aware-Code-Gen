#include <iostream>
#include <vector>

const int MOD = 1000000007;

int main() {
    int N;
    std::cin >> N;
    std::vector<int> heights(N);
    for (int &h : heights) {
        std::cin >> h;
    }

    // Initialize the dp table
    std::vector<std::vector<long long>> dp(N + 1, std::vector<long long>(10, 0));
    dp[0][0] = 1;

    // Fill the dp table
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j <= 9; ++j) {
            if (dp[i][j] == 0) continue;
            int h = heights[i];
            for (int k = 0; k <= std::min(9, h - 1); ++k) {
                dp[i + 1][k] = (dp[i + 1][k] + dp[i][j]) % MOD;
            }
        }
    }

    // Compute the final result
    long long result = 0;
    for (int i = 0; i <= 9; ++i) {
        result = (result + dp[N][i]) % MOD;
    }

    // Output the result
    std::cout << result << std::endl;

    return 0;
}
