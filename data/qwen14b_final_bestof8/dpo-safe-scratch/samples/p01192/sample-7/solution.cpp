#include <iostream>
#include <vector>
#include <algorithm>

bool can_pay_all(std::vector<int> coins) {
    int max_value = 1000;
    std::vector<bool> can_pay(max_value + 1, false);
    can_pay[0] = true;

    for (int amount = 1; amount <= max_value; ++amount) {
        for (int coin : coins) {
            if (amount >= coin && can_pay[amount - coin]) {
                can_pay[amount] = true;
                break;
            }
        }
    }

    return can_pay[max_value];
}

bool greedy_algorithm_optimal(std::vector<int> coins) {
    int max_value = 1000;
    for (int amount = 1; amount <= max_value; ++amount) {
        std::vector<int> used_coins;
        int remaining = amount;
        for (int i = coins.size() - 1; i >= 0 && remaining > 0; --i) {
            while (remaining >= coins[i]) {
                used_coins.push_back(coins[i]);
                remaining -= coins[i];
            }
        }

        if (remaining != 0) continue;

        std::vector<int> optimal_coins;
        for (int i = coins.size() - 1; i >= 0 && amount > 0; --i) {
            int count = amount / coins[i];
            optimal_coins.insert(optimal_coins.end(), count, coins[i]);
            amount %= coins[i];
        }

        if (used_coins.size() > optimal_coins.size()) {
            return false;
        }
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

        std::cout << "Case #" << test_case << ": ";
        if (!can_pay_all(coins)) {
            std::cout << "Cannot pay some amount" << std::endl;
        } else if (!greedy_algorithm_optimal(coins)) {
            std::cout << "Cannot use greedy algorithm" << std::endl;
        } else {
            std::cout << "OK" << std::endl;
        }

        ++test_case;
    }

    return 0;
}
