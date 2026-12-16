#include <iostream>
#include <vector>
#include <algorithm>

bool canPayAllAmounts(const std::vector<int>& coins) {
    // Check if we can form all amounts from 1 to the sum of all coins
    int maxAmount = 0;
    for (int coin : coins) {
        maxAmount += coin;
    }

    std::vector<bool> canForm(maxAmount + 1, false);
    canForm[0] = true;

    for (int coin : coins) {
        for (int j = maxAmount; j >= coin; --j) {
            canForm[j] = canForm[j] || canForm[j - coin];
        }
    }

    for (int i = 1; i <= maxAmount; ++i) {
        if (!canForm[i]) {
            return false;
        }
    }
    return true;
}

bool canUseGreedyAlgorithm(const std::vector<int>& coins) {
    // Check if the greedy algorithm works for all amounts
    for (int amount = 1; amount <= 1000; ++amount) {
        int remaining = amount;
        bool usedGreedy = true;
        for (int i = coins.size() - 1; i >= 0 && remaining > 0; --i) {
            int numCoins = remaining / coins[i];
            remaining %= coins[i];
            if (numCoins != 0) {
                usedGreedy = false;
                break;
            }
        }
        if (usedGreedy && remaining != 0) {
            return false;
        }
    }
    return true;
}

int main() {
    int testCase = 0;
    while (true) {
        int n;
        std::cin >> n;
        if (n == 0) {
            break;
        }
        std::vector<int> coins(n);
        for (int i = 0; i < n; ++i) {
            std::cin >> coins[i];
        }
        ++testCase;

        if (!canPayAllAmounts(coins)) {
            std::cout << "Case #" << testCase << ": Cannot pay some amount\n";
        } else if (!canUseGreedyAlgorithm(coins)) {
            std::cout << "Case #" << testCase << ": Cannot use greedy algorithm\n";
        } else {
            std::cout << "Case #" << testCase << ": OK\n";
        }
    }
    return 0;
}
