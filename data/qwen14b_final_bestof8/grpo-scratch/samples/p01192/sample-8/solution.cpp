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

bool canUseGreedyAlgorithm(const std::vector<int>& coins) {
    for (int i = 1; i < coins.size(); ++i) {
        if (coins[i] % coins[i - 1] != 0) {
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
        for (int& coin : coins) {
            std::cin >> coin;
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
