#include <iostream>
#include <vector>
#include <algorithm>

bool can_pay_all(const std::vector<int>& coins) {
    int max_value = *std::max_element(coins.begin(), coins.end());
    std::vector<bool> dp(max_value + 1, false);
    dp[0] = true;

    for (int coin : coins) {
        for (int i = max_value - coin; i >= 0; --i) {
            dp[i + coin] |= dp[i];
        }
    }

    for (int i = 1; i <= max_value; ++i) {
        if (!dp[i]) return false;
    }

    return true;
}

bool greedy_algorithm_works(const std::vector<int>& coins) {
    for (int i = 1; i <= 1000; ++i) {
        int target = i;
        int num_coins = 0;
        for (auto it = coins.rbegin(); it != coins.rend(); ++it) {
            while (target >= *it) {
                target -= *it;
                ++num_coins;
            }
        }
        if (target != 0) continue;

        int min_coins = 0;
        for (int coin : coins) {
            min_coins += target / coin;
            target %= coin;
        }

        if (num_coins > min_coins) return false;
    }
    return true;
}

int main() {
    int test_case = 1;
    while (true) {
        int n;
        std::cin >> n;
        if (n == 0) break;
        std::vector<int> coins(n);
        for (int i = 0; i < n; ++i) {
            std::cin >> coins[i];
        }

        if (!can_pay_all(coins)) {
            std::cout << "Case #" << test_case << ": Cannot pay some amount\n";
        } else if (!greedy_algorithm_works(coins)) {
            std::cout << "Case #" << test_case << ": Cannot use greedy algorithm\n";
        } else {
            std::cout << "Case #" << test_case << ": OK\n";
        }
        ++test_case;
    }
    return 0;
}
