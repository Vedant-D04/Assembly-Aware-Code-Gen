#include <iostream>
#include <vector>
#include <algorithm>

bool canPayAllAmounts(const std::vector<int>& coins) {
    int maxAmount = 1000;
    std::vector<bool> canPay(maxAmount + 1, false);
    canPay[0] = true;

    for (int i = 1; i <= maxAmount; ++i) {
        for (int coin : coins) {
            if (i >= coin && canPay[i - coin]) {
                canPay[i] = true;
                break;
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

bool greedyWorks(const std::vector<int>& coins) {
    int maxAmount = 1000;
    for (int amount = 1; amount <= maxAmount; ++amount) {
        int count = 0;
        int remaining = amount;
        for (auto it = coins.rbegin(); it != coins.rend(); ++it) {
            count += remaining / *it;
            remaining %= *it;
        }
        if (remaining != 0) {
            continue;
        }

        for (int i = 0; i < coins.size(); ++i) {
            int greedyCount = 0;
            int greedyRemaining = amount;
            for (int j = i; j < coins.size(); ++j) {
                greedyCount += greedyRemaining / coins[j];
                greedyRemaining %= coins[j];
            }
            if (greedyRemaining != 0 || greedyCount > count) {
                return false;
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
        } else if (!greedyWorks(coins)) {
            std::cout << "Cannot use greedy algorithm\n";
        } else {
            std::cout << "OK\n";
        }
        ++testCase;
    }
    return 0;
}
