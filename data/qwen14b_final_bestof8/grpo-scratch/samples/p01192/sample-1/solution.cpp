#include <iostream>
#include <vector>
#include <algorithm>

bool canPayAllAmounts(const std::vector<int>& coins) {
    int maxAmount = 1000; // Since coin values are less than 1000, we can check up to 1000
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

bool canUseGreedyAlgorithm(const std::vector<int>& coins) {
    for (int i = 0; i < coins.size() - 1; ++i) {
        if (coins[i] * 2 > coins[i + 1]) {
            return false;
        }
    }
    return true;
}

int main() {
    int testCase = 1;
    int n;
    while (std::cin >> n && n != 0) {
        std::vector<int> coins(n);
        for (int i = 0; i < n; ++i) {
            std::cin >> coins[i];
        }

        if (!canPayAllAmounts(coins)) {
            std::cout << "Case #" << testCase << ": Cannot pay some amount\n";
        } else if (!canUseGreedyAlgorithm(coins)) {
            std::cout << "Case #" << testCase << ": Cannot use greedy algorithm\n";
        } else {
            std::cout << "Case #" << testCase << ": OK\n";
        }

        ++testCase;
    }

    return 0;
}
