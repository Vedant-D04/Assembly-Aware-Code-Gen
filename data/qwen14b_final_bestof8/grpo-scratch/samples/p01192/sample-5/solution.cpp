#include <iostream>
#include <vector>
#include <algorithm>

bool canPayAllAmounts(const std::vector<int>& coins) {
    int maxAmount = 1000; // We assume we need to check up to 1000 units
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

bool canUseGreedyAlgorithm(const std::vector<int>& coins) {
    int maxAmount = 1000; // We assume we need to check up to 1000 units
    std::vector<bool> canUseGreedy(maxAmount + 1, true);

    for (int i = 1; i <= maxAmount; ++i) {
        int minCoins = std::numeric_limits<int>::max();
        for (int coin : coins) {
            if (i >= coin && canUseGreedy[i - coin]) {
                minCoins = std::min(minCoins, 1 + (i - coin == 0 ? 0 : canUseGreedy[i - coin]));
            }
        }
        canUseGreedy[i] = (minCoins == std::count_if(coins.begin(), coins.end(), [i](int coin) { return i % coin == 0; }));
    }

    for (int i = 1; i <= maxAmount; ++i) {
        if (!canUseGreedy[i]) {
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
