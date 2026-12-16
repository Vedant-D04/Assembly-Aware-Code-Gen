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
    
    const int MAX_COST = 1000; // Since N <= 20 and C_i <= 50, the maximum possible cost sum is 20 * 50 = 1000
    std::vector<int> dp(MAX_COST + 1, INT_MIN);
    dp[0] = 0;
    
    for (int i = 0; i < N; ++i) {
        for (int j = MAX_COST; j >= costs[i]; --j) {
            dp[j] = std::max(dp[j], dp[j - costs[i]] + values[i]);
        }
    }
    
    int max_value = 0;
    for (int i = 0; i <= MAX_COST; ++i) {
        max_value = std::max(max_value, dp[i] - i);
    }
    
    std::cout << max_value << std::endl;
    
    return 0;
}
