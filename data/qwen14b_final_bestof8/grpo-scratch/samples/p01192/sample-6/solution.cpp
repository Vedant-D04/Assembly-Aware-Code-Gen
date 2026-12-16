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

    for (int c : coins) {
        for (int i = c; i <= maxAmount; ++i) {
            if (canPay[i - c]) {
                canPay[i] = true;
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
    // Check if greedy algorithm works for all amounts
    for (int i = 1; i <= 1000; ++i) {
        int amount = i;
        bool usedGreedy = true;
        for (auto it = coins.rbegin(); it != coins.rend(); ++it) {
            while (amount >= *it) {
                amount -= *it;
            }
        }
        if (amount != 0) {
            usedGreedy = false;
            break;
        }
    }

    // Now check if there's any amount that can be paid with fewer coins using a non-greedy approach
    for (int i = 1; i <= 1000; ++i) {
        int amount = i;
        int greedyCount = 0;
        for (auto it = coins.rbegin(); it != coins.rend(); ++it) {
            while (amount >= *it) {
                amount -= *it;
                ++greedyCount;
            }
        }

        if (amount != 0) continue;

        std::vector<int> count(coins.size(), 0);
        amount = i;
        for (size_t j = 0; j < coins.size(); ++j) {
            while (amount >= coins[j]) {
                amount -= coins[j];
                ++count[j];
            }
        }

        if (amount == 0 && std::accumulate(count.begin(), count.end(), 0) < greedyCount) {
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

        std::cout << "Case #" << testCase << ": ";
        if (!canPayAllAmounts(coins)) {
            std::cout << "Cannot pay some amount\n";
        } else if (!canUseGreedyAlgorithm(coins)) {
            std::cout << "Cannot use greedy algorithm\n";
        } else {
            std::cout << "OK\n";
        }

        ++testCase;
    }

    return 0;
}
