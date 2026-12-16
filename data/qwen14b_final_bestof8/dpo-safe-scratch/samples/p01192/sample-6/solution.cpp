#include <iostream>
#include <vector>
#include <algorithm>

bool canPayAllAmounts(const std::vector<int>& coins) {
    // Check if all amounts from 1 to the sum of all coins can be paid
    int maxAmount = 0;
    for (int c : coins) {
        maxAmount += c;
    }

    std::vector<bool> canPay(maxAmount + 1, false);
    canPay[0] = true;

    for (int amount = 1; amount <= maxAmount; ++amount) {
        for (int c : coins) {
            if (amount >= c && canPay[amount - c]) {
                canPay[amount] = true;
                break;
            }
        }
    }

    return canPay[maxAmount];
}

bool greedyAlgorithmWorks(const std::vector<int>& coins) {
    // Check if the greedy algorithm works for all amounts
    for (int amount = 1; amount <= 1000; ++amount) {
        int numCoins = 0;
        int tempAmount = amount;
        for (int i = coins.size() - 1; i >= 0; --i) {
            while (tempAmount >= coins[i]) {
                tempAmount -= coins[i];
                ++numCoins;
            }
        }

        if (tempAmount != 0) {
            return false;
        }

        int minCoins = 0;
        std::vector<int> usedCoins;
        for (int i = coins.size() - 1; i >= 0; --i) {
            while (amount >= coins[i] && (usedCoins.empty() || usedCoins.back() == coins[i])) {
                amount -= coins[i];
                ++minCoins;
                usedCoins.push_back(coins[i]);
            }
        }

        if (minCoins != numCoins) {
            return false;
        }
    }

    return true;
}

int main() {
    int testCaseNumber = 1;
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

        std::cout << "Case #" << testCaseNumber << ": ";
        if (!canPayAllAmounts(coins)) {
            std::cout << "Cannot pay some amount" << std::endl;
        } else if (!greedyAlgorithmWorks(coins)) {
            std::cout << "Cannot use greedy algorithm" << std::endl;
        } else {
            std::cout << "OK" << std::endl;
        }

        ++testCaseNumber;
    }

    return 0;
}
