#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N;
    std::cin >> N;

    std::vector<std::vector<int>> A(2, std::vector<int>(N));
    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < N; ++j) {
            std::cin >> A[i][j];
        }
    }

    // Initialize the dp table
    std::vector<std::vector<int>> dp(2, std::vector<int>(N, 0));

    // Starting point
    dp[0][0] = A[0][0];
    dp[1][0] = A[1][0];

    // Fill the first column
    for (int i = 1; i < N; ++i) {
        dp[0][i] = dp[0][i - 1] + A[0][i];
        dp[1][i] = dp[1][i - 1] + A[1][i];
    }

    // Fill the rest of the dp table
    for (int i = 1; i < 2; ++i) {
        for (int j = 1; j < N; ++j) {
            dp[i][j] = std::max(dp[i - 1][j], dp[i][j - 1]) + A[i][j];
        }
    }

    // The answer is the value in the bottom-right corner
    std::cout << dp[1][N - 1] << std::endl;

    return 0;
}
