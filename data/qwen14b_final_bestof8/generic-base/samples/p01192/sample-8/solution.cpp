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

    return std::all_of(canPay.begin() + 1, canPay.end(), [](bool x) { return x; });
}

bool greedyAlgorithmIsOptimal(const std::vector<int>& coins) {
    for (int amount = 1; amount <= 1000; ++amount) {
        std::vector<int> usedCoins;
        int remaining = amount;

        for (int i = coins.size() - 1; i >= 0 && remaining > 0; --i) {
            while (remaining >= coins[i]) {
                usedCoins.push_back(coins[i]);
                remaining -= coins[i];
            }
        }

        if (remaining != 0) {
            continue;
        }

        std::vector<int> optimalCoins;
        remaining = amount;

        for (int i = 0; i < coins.size() && remaining > 0; ++i) {
            while (remaining >= coins[i]) {
                optimalCoins.push_back(coins[i]);
                remaining -= coins[i];
            }
        }

        if (usedCoins.size() < optimalCoins.size()) {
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
        for (int& coin : coins) {
            std::cin >> coin;
        }

        ++testCase;
        std::cout << "Case #" << testCase << ": ";

        if (!canPayAllAmounts(coins)) {
            std::cout << "Cannot pay some amount\n";
        } else if (!greedyAlgorithmIsOptimal(coins)) {
            std::cout << "Cannot use greedy algorithm\n";
        } else {
            std::cout << "OK\n";
        }
    }

    return 0;
}
