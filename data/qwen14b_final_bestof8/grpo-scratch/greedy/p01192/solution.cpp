#include <iostream>
#include <vector>
#include <algorithm>

bool canPayAllAmounts(const std::vector<int>& coins) {
    int maxAmount = 1000; // We assume we need to check up to 1000
    std::vector<bool> canPay(maxAmount + 1, false);
    canPay[0] = true;

    for (int i = 0; i <= maxAmount; ++i) {
        if (canPay[i]) {
            for (int coin : coins) {
                if (i + coin <= maxAmount) {
                    canPay[i + coin] = true;
                }
            }
        }
    }

    for (int i = 1; i <= maxAmount; ++i) {
        if (!canPay[i]) {
            return false;
        }
    }
    return true;
}

bool greedyAlgorithmWorks(const std::vector<int>& coins) {
    int maxAmount = 1000; // We assume we need to check up to 1000
    for (int amount = 1; amount <= maxAmount; ++amount) {
        int numCoins = 0;
        int remaining = amount;
        for (int i = coins.size() - 1; i >= 0; --i) {
            while (remaining >= coins[i]) {
                remaining -= coins[i];
                ++numCoins;
            }
        }
        if (remaining != 0) {
            continue;
        }

        // Check if there's a better way to make the same amount
        for (int i = 0; i < coins.size(); ++i) {
            for (int j = i + 1; j < coins.size(); ++j) {
                if (coins[i] + coins[j] == amount) {
                    return false;
                }
            }
        }
    }
    return true;
}

int main() {
    int testCase = 1;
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

        std::cout << "Case #" << testCase << ": ";
        if (!canPayAllAmounts(coins)) {
            std::cout << "Cannot pay some amount\n";
        } else if (!greedyAlgorithmWorks(coins)) {
            std::cout << "Cannot use greedy algorithm\n";
        } else {
            std::cout << "OK\n";
        }
        ++testCase;
    }
    return 0;
}
