#include <iostream>
#include <vector>
#include <numeric>

bool canPayAll(const std::vector<int>& coins) {
    const int maxAmount = 1000;
    std::vector<bool> canPay(maxAmount + 1, false);
    canPay[0] = true;

    for (int i = 0; i <= maxAmount; ++i) {
        if (canPay[i]) {
            for (int c : coins) {
                if (i + c <= maxAmount) {
                    canPay[i + c] = true;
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

bool canUseGreedy(const std::vector<int>& coins) {
    for (int i = 0; i < coins.size() - 1; ++i) {
        if (coins[i + 1] < 2 * coins[i]) {
            continue;
        }
        int amount = coins[i] + 1;
        int count = 0;
        int j = coins.size() - 1;
        while (amount > 0) {
            if (amount >= coins[j]) {
                amount -= coins[j];
                ++count;
            } else {
                --j;
            }
        }
        if (count == 0 || (j >= 0 && coins[j] > amount)) {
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
        
        if (!canPayAll(coins)) {
            std::cout << "Case #" << testCase << ": Cannot pay some amount\n";
        } else if (!canUseGreedy(coins)) {
            std::cout << "Case #" << testCase << ": Cannot use greedy algorithm\n";
        } else {
            std::cout << "Case #" << testCase << ": OK\n";
        }
        ++testCase;
    }
    return 0;
}
