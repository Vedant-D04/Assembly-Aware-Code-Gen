#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int N;
    std::cin >> N;

    std::vector<int> values(N);
    std::vector<int> costs(N);

    for (int i = 0; i < N; ++i) {
        std::cin >> values[i];
    }

    for (int i = 0; i < N; ++i) {
        std::cin >> costs[i];
    }

    const int MAX_VALUE = 1000; // A large enough value to cover all possible sums
    std::vector<int> dp(MAX_VALUE + 1, -1);
    dp[0] = 0;

    for (int i = 0; i < N; ++i) {
        std::vector<int> new_dp(dp);
        for (int j = 0; j <= MAX_VALUE; ++j) {
            if (dp[j] != -1) {
                int new_value = j + values[i];
                if (new_value <= MAX_VALUE) {
                    new_dp[new_value] = std::max(new_dp[new_value], dp[j] + values[i] - costs[i]);
                }
            }
        }
        dp = std::move(new_dp);
    }

    int max_diff = 0;
    for (int i = 0; i <= MAX_VALUE; ++i) {
        if (dp[i] != -1) {
            max_diff = std::max(max_diff, dp[i]);
        }
    }

    std::cout << max_diff << std::endl;

    return 0;
}
