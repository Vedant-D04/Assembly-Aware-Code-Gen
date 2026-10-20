#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<int> coins(m);
    for (int i = 0; i < m; ++i) {
        std::cin >> coins[i];
    }

    std::vector<int> dp(n + 1, n + 1);
    dp[0] = 0;

    for (int coin : coins) {
        for (int i = coin; i <= n; ++i) {
            dp[i] = std::min(dp[i], dp[i - coin] + 1);
        }
    }

    std::cout << dp[n] << std::endl;
    return 0;
}
