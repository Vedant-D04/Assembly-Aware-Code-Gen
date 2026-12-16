#include <iostream>
#include <vector>
#include <algorithm>

bool canPayAllAmounts(const std::vector<int>& coins) {
    int maxAmount = 1000;
    std::vector<bool> canPay(maxAmount + 1, false);
    canPay[0] = true;

    for (int amount = 1; amount <= maxAmount; ++amount) {
        for (int coin : coins) {
            if (amount >= coin && canPay[amount - coin]) {
                canPay[amount] = true;
                break;
            }
        }
    }

    for (int amount = 1; amount <= maxAmount; ++amount) {
        if (!canPay[amount]) {
            return false;
        }
    }

    return true;
}

bool greedyAlgorithmWorks(const std::vector<int>& coins) {
    int maxAmount = 1000;
    std::vector<int> minCoins(maxAmount + 1, 1001);
    minCoins[0] = 0;

    for (int amount = 1; amount <= maxAmount; ++amount) {
        for (int coin : coins) {
            if (amount >= coin && minCoins[amount - coin] + 1 < minCoins[amount]) {
                minCoins[amount] = minCoins[amount - coin] + 1;
            }
        }
    }

    for (int amount = 1; amount <= maxAmount; ++amount) {
        int greedyCoins = 0;
        int remaining = amount;
        for (auto it = coins.rbegin(); it != coins.rend() && remaining > 0; ++it) {
            greedyCoins += remaining / *it;
            remaining %= *it;
        }
        if (greedyCoins != minCoins[amount]) {
            return false;
        }
    }

    return true;
}

int main() {
    int testCase = 1;
    while (true) {
        int n;
        std::cin >> n;
        if (n == 0) break;
        std::vector<int> coins(n);
        for (int i = 0; i < n; ++i) {
            std::cin >> coins[i];
        }

        if (!canPayAllAmounts(coins)) {
            std::cout << "Case #" << testCase << ": Cannot pay some amount\n";
        } else if (!greedyAlgorithmWorks(coins)) {
            std::cout << "Case #" << testCase << ": Cannot use greedy algorithm\n";
        } else {
            std::cout << "Case #" << testCase << ": OK\n";
        }

        ++testCase;
    }

    return 0;
}
